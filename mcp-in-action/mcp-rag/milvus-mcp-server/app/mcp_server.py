from mcp.server import FastMCP
from typing import Any, Dict, List, Optional
from loguru import logger
from app.services.milvus_service import MilvusService
from app.models.models import KnowledgeContent, FAQContent
from app.services.rag_pipeline import KnowledgeBuilder, KnowledgeRetriever, LLMClient as RagLLMClient
from app.dependencies import get_milvus_service_dependency
from app.config.settings import (
    DEFAULT_CHUNK_SIZE,
    DEFAULT_CHUNK_OVERLAP,
    MAX_SEARCH_RESULTS,
)
import asyncio
import os

class MilvusMCPServer(FastMCP):
    """MCP server implementation for Milvus vector database."""
    
    def __init__(self):
        super().__init__()
        self.milvus_service: Optional[MilvusService] = None
        self._rag_llm_client: Optional[RagLLMClient] = None
        self.is_ready = False
        self._request_lock = asyncio.Lock()
        
        # Register tools - Call directly in __init__ after service initialization
        tool_configs = [
            {
                "name": "storeKnowledge",
                "fn": self.store_knowledge,
                "description": "Store document into knowledge store for later retrieval.",
            },
            {
                "name": "searchKnowledge",
                "fn": self.search_knowledge,
                "description": "Search for similar documents on natural language descriptions from knowledge store.",
            },
            {
                "name": "storeFAQ",
                "fn": self.store_faq,
                "description": "Store document into FAQ store for later retrieval.",
            },
            {
                "name": "searchFAQ",
                "fn": self.search_faq,
                "description": "Search for similar documents on natural language descriptions from FAQ store.",
            }
            ,
            {
                "name": "buildFromText",
                "fn": self.build_from_text,
                "description": "Chunk text, optionally extract FAQs, and store into knowledge/FAQ stores.",
            },
            {
                "name": "buildFromFile",
                "fn": self.build_from_file,
                "description": "Read local file, chunk text, optionally extract FAQs, and store into knowledge/FAQ stores.",
            },
            {
                "name": "ragQuery",
                "fn": self.rag_query,
                "description": "Decompose question, retrieve from knowledge/FAQ stores, and generate an answer using LLM.",
            },
            {
                "name": "storeExperience",
                "fn": self.store_experience,
                "description": "Summarize a solved Q&A into reusable experience and store into knowledge store.",
            },
        ]
        
        # Register each tool directly with the server
        for config in tool_configs:
            self.add_tool(
                fn=config["fn"],
                name=config["name"],
                description=config["description"]
            )
            logger.info(f"Registered tool: {config['name']}")
            
        # Set server as ready after tools are registered
        self.is_ready = True
        
    def _ensure_milvus_service(self) -> MilvusService:
        if self.milvus_service is None:
            self.milvus_service = get_milvus_service_dependency()
        return self.milvus_service

    def _ensure_rag_llm_client(self) -> RagLLMClient:
        if self._rag_llm_client is None:
            self._rag_llm_client = RagLLMClient()
        return self._rag_llm_client

    def _knowledge_to_dict(self, item: KnowledgeContent) -> Dict[str, Any]:
        return {
            "content": item.content,
            "meta_data": item.meta_data,
            "metadata": item.meta_data,
        }

    def _faq_to_dict(self, item: FAQContent) -> Dict[str, Any]:
        return {
            "question": item.question,
            "answer": item.answer,
        }

    def run_stdio(self):
        """Run server in stdio mode"""
        # Log startup event
        logger.info("MCP Server starting in stdio mode")
        # Set server as ready
        self.is_ready = True
        
        # Call parent run method with stdio transport
        super().run(transport='stdio')

    def run_http(self, host='0.0.0.0', port=8080):
        """Run server in HTTP/SSE mode"""
        # Log startup event
        logger.info(f"MCP Server starting in HTTP mode on {host}:{port}")
        # Set server as ready
        self.is_ready = True
        
        # Call parent run method with sse transport
        # Note: FastMCP settings usually handled via constructor or settings object, 
        # but here we ensure settings are correct before run
        self.settings.host = host
        self.settings.port = port
        super().run(transport='sse')
        
    def run(self, transport='sse'):
        """Deprecated: Use run_stdio or run_http instead"""
        if transport == 'stdio':
            self.run_stdio()
        else:
            self.run_http()
        
    async def ready_for_connections(self):
        """Check if server is ready to accept connections"""
        try:
            self._ensure_milvus_service()
        except Exception as e:
            logger.error(f"Milvus service initialization failed: {e}")
            return False

        # If not ready, wait for a bit
        if not self.is_ready:
            logger.warning("Server not ready yet - waiting")
            for _ in range(5):  # Try 5 times with 1s intervals
                await asyncio.sleep(1)
                if self.is_ready:
                    break
        return self.is_ready
            
    async def store_knowledge(self, content: str, metadata: Dict[str, Any] = None) -> Dict[str, Any]:
        async with self._request_lock:
            if not await self.ready_for_connections():
                return {"status": "error", "message": "Server not ready"}
            try:
                knowledge_content = KnowledgeContent(
                    content=content,
                    meta_data=metadata or {}
                )
                await asyncio.to_thread(self._ensure_milvus_service().store_knowledge, knowledge_content)
                return {"status": "success", "message": "Knowledge stored successfully"}
            except Exception as e:
                logger.error(f"Error storing knowledge: {e}")
                return {"status": "error", "message": str(e)}
            
    async def search_knowledge(self, query: str, size: int = 5) -> Dict[str, Any]:
        async with self._request_lock:
            if not await self.ready_for_connections():
                return {"status": "error", "message": "Server not ready"}
            try:
                results = await asyncio.to_thread(self._ensure_milvus_service().search_knowledge, query, size)
                return {
                    "status": "success",
                    "results": [self._knowledge_to_dict(result) for result in results]
                }
            except Exception as e:
                logger.error(f"Error searching knowledge: {e}")
                return {"status": "error", "message": str(e)}
            
    async def store_faq(self, question: str, answer: str, metadata: Dict[str, Any] = None) -> Dict[str, Any]:
        async with self._request_lock:
            if not await self.ready_for_connections():
                return {"status": "error", "message": "Server not ready"}
            try:
                content = FAQContent(
                    question=question,
                    answer=answer,
                )
                await asyncio.to_thread(self._ensure_milvus_service().store_faq, content)
                return {"status": "success", "message": "FAQ stored successfully"}
            except Exception as e:
                logger.error(f"Error storing FAQ: {e}")
                return {"status": "error", "message": str(e)}
            
    async def search_faq(self, query: str, size: int = 5) -> Dict[str, Any]:
        async with self._request_lock:
            if not await self.ready_for_connections():
                return {"status": "error", "message": "Server not ready"}
            try:
                results = await asyncio.to_thread(self._ensure_milvus_service().search_faq, query, size)
                return {
                    "status": "success",
                    "results": [self._faq_to_dict(result) for result in results]
                }
            except Exception as e:
                logger.error(f"Error searching FAQ: {e}")
                return {"status": "error", "message": str(e)} 

    async def extract_faq(self, text: str, max_faqs: int = 10) -> Dict[str, Any]:
        try:
            builder = KnowledgeBuilder(
                milvus_service=self._ensure_milvus_service(),
                llm_client=self._ensure_rag_llm_client(),
                chunk_size=DEFAULT_CHUNK_SIZE,
                chunk_overlap=DEFAULT_CHUNK_OVERLAP,
            )
            faqs = await builder.extract_faqs(text, max_faqs=max_faqs)
            return {"status": "success", "faqs": faqs}
        except Exception as e:
            logger.error(f"Error extracting FAQs: {e}")
            return {"status": "error", "message": str(e)}

    async def decompose_question(self, question: str, max_sub_questions: int = 4) -> Dict[str, Any]:
        try:
            retriever = KnowledgeRetriever(
                milvus_service=self._ensure_milvus_service(),
                llm_client=self._ensure_rag_llm_client(),
                max_search_results=MAX_SEARCH_RESULTS,
            )
            sub_questions = await retriever.decompose_question(question, max_sub_questions=max_sub_questions)
            return {"status": "success", "sub_questions": sub_questions}
        except Exception as e:
            logger.error(f"Error decomposing question: {e}")
            return {"status": "error", "message": str(e)}

    async def build_from_text(
        self,
        text: str,
        metadata: Dict[str, Any] = None,
        extract_faq: bool = True,
        chunk_size: int = DEFAULT_CHUNK_SIZE,
        chunk_overlap: int = DEFAULT_CHUNK_OVERLAP,
    ) -> Dict[str, Any]:
        async with self._request_lock:
            if not await self.ready_for_connections():
                return {"status": "error", "message": "Server not ready"}
            try:
                builder = KnowledgeBuilder(
                    milvus_service=self._ensure_milvus_service(),
                    llm_client=self._ensure_rag_llm_client(),
                    chunk_size=chunk_size,
                    chunk_overlap=chunk_overlap,
                )
                return await builder.build_from_text(text=text, metadata=metadata, extract_faq=extract_faq)
            except Exception as e:
                logger.error(f"Error building from text: {e}")
                return {"status": "error", "message": str(e)}

    async def build_from_file(
        self,
        file_path: str,
        metadata: Dict[str, Any] = None,
        extract_faq: bool = True,
        encoding: str = "utf-8",
        chunk_size: int = DEFAULT_CHUNK_SIZE,
        chunk_overlap: int = DEFAULT_CHUNK_OVERLAP,
    ) -> Dict[str, Any]:
        async with self._request_lock:
            if not file_path:
                return {"status": "error", "message": "file_path is required"}
            if not os.path.exists(file_path):
                return {"status": "error", "message": f"File not found: {file_path}"}
            try:
                with open(file_path, "r", encoding=encoding) as f:
                    text = f.read()
            except Exception as e:
                return {"status": "error", "message": f"Failed to read file: {e}"}
            merged_metadata = dict(metadata or {})
            merged_metadata["file_name"] = os.path.basename(file_path)
            merged_metadata["file_path"] = file_path
            try:
                merged_metadata["file_size"] = os.path.getsize(file_path)
            except OSError:
                pass
            try:
                builder = KnowledgeBuilder(
                    milvus_service=self._ensure_milvus_service(),
                    llm_client=self._ensure_rag_llm_client(),
                    chunk_size=chunk_size,
                    chunk_overlap=chunk_overlap,
                )
                return await builder.build_from_text(
                    text=text,
                    metadata=merged_metadata,
                    extract_faq=extract_faq,
                )
            except Exception as e:
                logger.error(f"Error building from file: {e}")
                return {"status": "error", "message": str(e)}

    async def rag_query(self, question: str, max_results: int = MAX_SEARCH_RESULTS) -> Dict[str, Any]:
        async with self._request_lock:
            if not await self.ready_for_connections():
                return {"status": "error", "message": "Server not ready"}
            try:
                retriever = KnowledgeRetriever(
                    milvus_service=self._ensure_milvus_service(),
                    llm_client=self._ensure_rag_llm_client(),
                    max_search_results=max_results,
                )
                return await retriever.rag_query(question)
            except Exception as e:
                logger.error(f"RAG query error: {e}")
                return {"status": "error", "message": str(e)}

    async def store_experience(
        self,
        question: str,
        answer: str,
        metadata: Dict[str, Any] = None,
        store_faq: bool = True,
        max_items: int = 3,
    ) -> Dict[str, Any]:
        async with self._request_lock:
            if not await self.ready_for_connections():
                return {"status": "error", "message": "Server not ready"}
            try:
                builder = KnowledgeBuilder(
                    milvus_service=self._ensure_milvus_service(),
                    llm_client=self._ensure_rag_llm_client(),
                    chunk_size=DEFAULT_CHUNK_SIZE,
                    chunk_overlap=DEFAULT_CHUNK_OVERLAP,
                )
                return await builder.build_experience(
                    question=question,
                    answer=answer,
                    metadata=metadata,
                    max_items=max_items,
                    store_faq=store_faq,
                )
            except Exception as e:
                logger.error(f"Error storing experience: {e}")
                return {"status": "error", "message": str(e)}
