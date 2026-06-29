import json
import asyncio
from typing import Any, Dict, List, Optional

from loguru import logger
from openai import AsyncOpenAI

from app.config.settings import (
    DEFAULT_CHUNK_OVERLAP,
    DEFAULT_CHUNK_SIZE,
    MAX_SEARCH_RESULTS,
    OPENAI_API_BASE,
    OPENAI_API_KEY,
    OPENAI_EXTRA_BODY,
    OPENAI_MODEL,
)
from app.models.models import FAQContent, KnowledgeContent
from app.services.milvus_service import MilvusService
from app.prompts import (
    decompose_question_system_prompt,
    decompose_question_user_prompt,
    experience_extract_system_prompt,
    experience_extract_user_prompt,
    faq_extract_system_prompt,
    faq_extract_user_prompt,
    rag_answer_system_prompt,
    rag_answer_user_prompt,
)


def _normalize_env_value(value: Optional[str]) -> str:
    if value is None:
        return ""
    cleaned = value.strip()
    if len(cleaned) >= 2 and cleaned[0] in ("`", '"', "'") and cleaned[-1] == cleaned[0]:
        cleaned = cleaned[1:-1].strip()
    return cleaned


class LLMClient:
    def __init__(self):
        self._client: Optional[AsyncOpenAI] = None

    def _ensure_client(self) -> AsyncOpenAI:
        model = _normalize_env_value(OPENAI_MODEL)
        if not model:
            raise ValueError("Missing OPENAI_MODEL in environment")
        api_key = _normalize_env_value(OPENAI_API_KEY)
        if not api_key:
            raise ValueError("Missing OPENAI_API_KEY in environment")
        if self._client is None:
            base_url = _normalize_env_value(OPENAI_API_BASE) or None
            self._client = AsyncOpenAI(api_key=api_key, base_url=base_url)
        return self._client

    async def complete_text(
        self,
        *,
        system_prompt: Optional[str],
        user_prompt: str,
        temperature: float,
    ) -> str:
        client = self._ensure_client()
        messages: list[dict[str, str]] = []
        if system_prompt:
            messages.append({"role": "system", "content": system_prompt})
        messages.append({"role": "user", "content": user_prompt})

        extra_body: Dict[str, Any] = {}
        extra_body_raw = _normalize_env_value(OPENAI_EXTRA_BODY)
        if extra_body_raw:
            try:
                parsed = json.loads(extra_body_raw)
                if isinstance(parsed, dict):
                    extra_body = parsed
            except json.JSONDecodeError:
                extra_body = {}

        retries = 3
        delay = 0.5
        for i in range(retries):
            try:
                coro = client.chat.completions.create(
                    model=_normalize_env_value(OPENAI_MODEL),
                    messages=messages,
                    temperature=temperature,
                    extra_body=extra_body or None,
                )
                response = await asyncio.wait_for(coro, timeout=30.0)
                content = response.choices[0].message.content
                return content or ""
            except Exception as e:
                if i == retries - 1:
                    raise
                await asyncio.sleep(delay)
                delay = min(delay * 2, 4.0)


class KnowledgeBuilder:
    def __init__(
        self,
        *,
        milvus_service: MilvusService,
        llm_client: LLMClient,
        chunk_size: int = DEFAULT_CHUNK_SIZE,
        chunk_overlap: int = DEFAULT_CHUNK_OVERLAP,
    ):
        self.milvus_service = milvus_service
        self.llm_client = llm_client
        self.chunk_size = chunk_size
        self.chunk_overlap = chunk_overlap

    def chunk_text(self, text: str) -> List[str]:
        if not text or not text.strip():
            return []

        chunk_size = int(self.chunk_size) if self.chunk_size is not None else DEFAULT_CHUNK_SIZE
        chunk_overlap = int(self.chunk_overlap) if self.chunk_overlap is not None else DEFAULT_CHUNK_OVERLAP
        if chunk_size <= 0:
            chunk_size = DEFAULT_CHUNK_SIZE
        if chunk_overlap < 0:
            chunk_overlap = 0
        if chunk_overlap >= chunk_size:
            chunk_overlap = max(chunk_size - 1, 0)
        max_reasonable_overlap = chunk_size // 2
        if chunk_overlap > max_reasonable_overlap:
            chunk_overlap = max_reasonable_overlap

        if len(text) <= chunk_size:
            return [text]

        chunks: List[str] = []
        start = 0
        text_len = len(text)
        while start < text_len:
            end = min(start + chunk_size, text_len)
            if end < text_len:
                sentence_end = max(
                    text.rfind(". ", start, end),
                    text.rfind("? ", start, end),
                    text.rfind("! ", start, end),
                    text.rfind("。", start, end),
                    text.rfind("？", start, end),
                    text.rfind("！", start, end),
                )
                if sentence_end > start:
                    end = min(sentence_end + 1, text_len)

            chunk = text[start:end]
            if chunk:
                chunks.append(chunk)

            if end >= text_len:
                break

            next_start = end - chunk_overlap
            if next_start <= start:
                next_start = end
            start = next_start

        return chunks

    async def _extract_faqs_single(self, text: str, *, max_faqs: int) -> List[Dict[str, str]]:
        if not text or not text.strip():
            return []
        if max_faqs <= 0:
            return []

        system_prompt = faq_extract_system_prompt()
        user_prompt = faq_extract_user_prompt(text=text, max_faqs=max_faqs)

        response = await self.llm_client.complete_text(
            system_prompt=system_prompt,
            user_prompt=user_prompt,
            temperature=0.2,
        )
        start_idx = response.find("[")
        end_idx = response.rfind("]") + 1
        if start_idx < 0 or end_idx <= start_idx:
            return []
        try:
            data = json.loads(response[start_idx:end_idx])
        except json.JSONDecodeError:
            return []

        faqs: List[Dict[str, str]] = []
        if isinstance(data, list):
            for item in data:
                if isinstance(item, dict) and "question" in item and "answer" in item:
                    q = str(item["question"]).strip()
                    a = str(item["answer"]).strip()
                    if q and a:
                        faqs.append({"question": q, "answer": a})
        return faqs[:max_faqs]

    async def extract_faqs(self, text: str, *, max_faqs: int = 10) -> List[Dict[str, str]]:
        if not text or not text.strip():
            return []

        try:
            max_faqs_int = int(max_faqs)
        except Exception:
            max_faqs_int = 10
        if max_faqs_int <= 0:
            return []

        if len(text) <= 8000:
            return await self._extract_faqs_single(text, max_faqs=max_faqs_int)

        chunks = self.chunk_text(text)
        if not chunks:
            return []

        max_per_chunk = min(5, max_faqs_int)
        faqs: List[Dict[str, str]] = []
        seen_questions: set[str] = set()

        for chunk in chunks:
            remaining = max_faqs_int - len(faqs)
            if remaining <= 0:
                break
            chunk_budget = min(max_per_chunk, remaining)
            extracted = await self._extract_faqs_single(chunk, max_faqs=chunk_budget)
            for item in extracted:
                question = (item.get("question") or "").strip()
                answer = (item.get("answer") or "").strip()
                if not question or not answer:
                    continue
                key = question.lower()
                if key in seen_questions:
                    continue
                seen_questions.add(key)
                faqs.append({"question": question, "answer": answer})
                if len(faqs) >= max_faqs_int:
                    break

        return faqs

    async def build_from_text(
        self,
        *,
        text: str,
        metadata: Optional[Dict[str, Any]] = None,
        extract_faq: bool = True,
    ) -> Dict[str, Any]:
        if not text or not text.strip():
            return {"status": "error", "message": "text is required"}

        chunks = self.chunk_text(text)
        base_metadata = metadata or {}

        stored_chunks = 0
        errors: List[Dict[str, Any]] = []
        for i, chunk in enumerate(chunks):
            chunk_metadata = dict(base_metadata)
            chunk_metadata["chunk_index"] = i
            chunk_metadata["total_chunks"] = len(chunks)
            try:
                await asyncio.to_thread(self.milvus_service.store_knowledge, KnowledgeContent(content=chunk, meta_data=chunk_metadata))
                stored_chunks += 1
            except Exception as e:
                errors.append({"type": "knowledge", "chunk_index": i, "message": str(e)})

        faqs: List[Dict[str, str]] = []
        stored_faqs = 0
        if extract_faq:
            try:
                faqs = await self.extract_faqs(text, max_faqs=10)
            except Exception as e:
                logger.error(f"FAQ extraction failed: {e}")
                faqs = []

            for faq in faqs:
                try:
                    await asyncio.to_thread(self.milvus_service.store_faq, FAQContent(question=faq["question"], answer=faq["answer"]))
                    stored_faqs += 1
                except Exception as e:
                    errors.append({"type": "faq", "question": faq.get("question", ""), "message": str(e)})

        return {
            "status": "success",
            "stored_chunks": stored_chunks,
            "total_chunks": len(chunks),
            "extracted_faqs": len(faqs),
            "stored_faqs": stored_faqs,
            "errors": errors,
            "faqs": faqs,
        }

    async def build_experience(
        self,
        *,
        question: str,
        answer: str,
        metadata: Optional[Dict[str, Any]] = None,
        max_items: int = 3,
        store_faq: bool = True,
    ) -> Dict[str, Any]:
        if not question or not question.strip():
            return {"status": "error", "message": "question is required"}
        if not answer or not answer.strip():
            return {"status": "error", "message": "answer is required"}

        try:
            max_items_int = int(max_items)
        except Exception:
            max_items_int = 3
        if max_items_int <= 0:
            max_items_int = 1
        if max_items_int > 3:
            max_items_int = 3

        system_prompt = experience_extract_system_prompt()
        user_prompt = experience_extract_user_prompt(question=question, answer=answer, max_items=max_items_int)
        response = await self.llm_client.complete_text(
            system_prompt=system_prompt,
            user_prompt=user_prompt,
            temperature=0.2,
        )

        start_idx = response.find("{")
        end_idx = response.rfind("}") + 1
        data: Dict[str, Any] = {}
        if start_idx >= 0 and end_idx > start_idx:
            try:
                parsed = json.loads(response[start_idx:end_idx])
                if isinstance(parsed, dict):
                    data = parsed
            except json.JSONDecodeError:
                data = {}

        knowledge_items = data.get("knowledge") if isinstance(data, dict) else None
        faq_items = data.get("faqs") if isinstance(data, dict) else None

        normalized_knowledge: List[str] = []
        if isinstance(knowledge_items, list):
            for item in knowledge_items:
                if isinstance(item, dict):
                    content = str(item.get("content", "")).strip()
                    if content:
                        normalized_knowledge.append(content)
        if not normalized_knowledge:
            normalized_knowledge = [f"问题：{question}\n\n最终答案：{answer}"]

        base_metadata = dict(metadata or {})
        base_metadata["type"] = "experience"

        stored_knowledge = 0
        errors: List[Dict[str, Any]] = []
        for idx, content in enumerate(normalized_knowledge[:max_items_int], 1):
            item_metadata = dict(base_metadata)
            item_metadata["experience_index"] = idx
            item_metadata["question"] = question
            try:
                await asyncio.to_thread(self.milvus_service.store_knowledge, KnowledgeContent(content=content, meta_data=item_metadata))
                stored_knowledge += 1
            except Exception as e:
                errors.append({"type": "knowledge", "index": idx, "message": str(e)})

        stored_faqs = 0
        extracted_faqs = 0
        if store_faq and isinstance(faq_items, list):
            for item in faq_items[:3]:
                if not isinstance(item, dict):
                    continue
                q = str(item.get("question", "")).strip()
                a = str(item.get("answer", "")).strip()
                if not q or not a:
                    continue
                extracted_faqs += 1
                try:
                    await asyncio.to_thread(self.milvus_service.store_faq, FAQContent(question=q, answer=a))
                    stored_faqs += 1
                except Exception as e:
                    errors.append({"type": "faq", "question": q, "message": str(e)})

        return {
            "status": "success",
            "stored_knowledge": stored_knowledge,
            "extracted_faqs": extracted_faqs,
            "stored_faqs": stored_faqs,
            "errors": errors,
        }


class KnowledgeRetriever:
    def __init__(
        self,
        *,
        milvus_service: MilvusService,
        llm_client: LLMClient,
        max_search_results: int = MAX_SEARCH_RESULTS,
    ):
        self.milvus_service = milvus_service
        self.llm_client = llm_client
        self.max_search_results = max_search_results

    async def decompose_question(self, question: str, *, max_sub_questions: int = 4) -> List[str]:
        system_prompt = decompose_question_system_prompt(max_sub_questions=max_sub_questions)
        user_prompt = decompose_question_user_prompt(question=question)

        response = await self.llm_client.complete_text(
            system_prompt=system_prompt,
            user_prompt=user_prompt,
            temperature=0.3,
        )
        start_idx = response.find("[")
        end_idx = response.rfind("]") + 1
        if start_idx < 0 or end_idx <= start_idx:
            return [question]
        try:
            data = json.loads(response[start_idx:end_idx])
        except json.JSONDecodeError:
            return [question]
        if isinstance(data, list):
            cleaned = [str(x).strip() for x in data if str(x).strip()]
            if cleaned:
                return cleaned[:max_sub_questions]
        return [question]

    def _knowledge_to_dict(self, item: KnowledgeContent) -> Dict[str, Any]:
        return {"content": item.content, "metadata": item.meta_data, "meta_data": item.meta_data}

    def _faq_to_dict(self, item: FAQContent) -> Dict[str, Any]:
        return {"question": item.question, "answer": item.answer}

    def filter_context(self, context_items: List[Dict[str, Any]]) -> List[Dict[str, Any]]:
        seen = set()
        filtered: List[Dict[str, Any]] = []
        faq_items = [item for item in context_items if item.get("type") == "faq"]
        knowledge_items = [item for item in context_items if item.get("type") == "knowledge"]

        for item in faq_items:
            content = item.get("content") or {}
            key = f"faq:{content.get('question','')}"
            if key not in seen and content.get("question"):
                seen.add(key)
                filtered.append(item)

        for item in knowledge_items:
            content = item.get("content") or {}
            text = content.get("content") or ""
            key = f"knowledge:{text[:100]}"
            if key not in seen and text:
                seen.add(key)
                filtered.append(item)

        return filtered[:6]

    async def generate_answer(self, question: str, context_items: List[Dict[str, Any]]) -> str:
        context_text = ""
        knowledge_items = [item for item in context_items if item.get("type") == "knowledge"]
        if knowledge_items:
            context_text += "【知识内容】\n"
            for i, item in enumerate(knowledge_items, 1):
                content = (item.get("content") or {}).get("content") or ""
                if content:
                    context_text += f"{i}. {content}\n\n"

        faq_items = [item for item in context_items if item.get("type") == "faq"]
        if faq_items:
            context_text += "【FAQ】\n"
            for i, item in enumerate(faq_items, 1):
                c = item.get("content") or {}
                q = c.get("question") or ""
                a = c.get("answer") or ""
                if q and a:
                    context_text += f"{i}. 问: {q}\n   答: {a}\n\n"

        if not context_text:
            return "抱歉，我没有找到与您问题相关的信息。"

        system_prompt = rag_answer_system_prompt()
        user_prompt = rag_answer_user_prompt(context_text=context_text, question=question)
        return await self.llm_client.complete_text(
            system_prompt=system_prompt,
            user_prompt=user_prompt,
            temperature=0.5,
        )

    async def rag_query(self, question: str) -> Dict[str, Any]:
        sub_questions = await self.decompose_question(question, max_sub_questions=4)
        all_context: List[Dict[str, Any]] = []

        for sub_q in sub_questions:
            try:
                knowledge = await asyncio.to_thread(self.milvus_service.search_knowledge, sub_q, self.max_search_results)
                all_context.extend([{"type": "knowledge", "content": self._knowledge_to_dict(x)} for x in knowledge])
            except Exception as e:
                logger.error(f"Knowledge search error: {e}")

            try:
                faqs = await asyncio.to_thread(self.milvus_service.search_faq, sub_q, self.max_search_results)
                all_context.extend([{"type": "faq", "content": self._faq_to_dict(x)} for x in faqs])
            except Exception as e:
                logger.error(f"FAQ search error: {e}")

        filtered_context = self.filter_context(all_context)
        answer = await self.generate_answer(question, filtered_context)

        return {
            "status": "success",
            "answer": answer,
            "sub_questions": sub_questions,
            "context_items": filtered_context,
        }
