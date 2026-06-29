"""数据模型定义"""

import re
from dataclasses import dataclass, field
from typing import List, Dict, Any, Optional
from pydantic import BaseModel, Field, field_validator
from .enums import Verdict, ContextRequestType


@dataclass(frozen=True)
class GoFinding:
    """Go扫描结果数据结构"""
    check_id: str
    path: str
    line: int
    severity: str
    message: str
    code: str
    dangerous_func: str
    score: int

class ContextRequest(BaseModel):
    """上下文请求实体"""
    type: ContextRequestType
    name: str = Field(..., description="精确的标识符（函数名/变量名），严禁添加描述性文字")
    address: Optional[str] = Field(None, description="实体地址，如0x401000")
    reason: str = Field(..., description="请求该信息的原因")

class LLMAnalysisResponse(BaseModel):
    """LLM 分析响应模型"""
    model_config = {
        "use_enum_values": True
    }
    verdict: Verdict
    confidence: float = Field(..., ge=0.0, le=10.0)
    guided_analysis: Dict[str, str] = Field(..., description="引导式分析的各项结果")
    why: str = Field(..., description="关键推理要点")
    vulnerability_type: Optional[str] = Field(None, description="漏洞类型")
    evidence: Dict[str, List[str]] = Field(default_factory=dict, description="证据行")
    vulnerability_path: List[str] = Field(default_factory=list, description="漏洞传播路径，例如：外部输入点 -> 传播函数 -> 最终触发点")
    need: List[ContextRequest] = Field(default_factory=list, description="所需的额外上下文")
    recommendation: Optional[str] = Field(None, description="修复建议")

    @field_validator('verdict', mode='before')
    @classmethod
    def validate_verdict(cls, v):
        if isinstance(v, str):
            v = v.strip().upper()
        return v

@dataclass
class FunctionContext:
    """函数上下文信息"""
    name: str
    file_path: str
    start_line: int
    end_line: int
    code_slice: str = ""


@dataclass
class AnalysisContext:
    """分析上下文，保存迭代过程中的所有信息"""
    iteration: int = 0
    max_iterations: int = 5
    
    # 函数追踪
    target_function: Optional[FunctionContext] = None
    analyzed_functions: List[str] = field(default_factory=list)
    call_chain: List[str] = field(default_factory=list)
    
    # 收集的代码片段
    collected_contexts: Dict[str, str] = field(default_factory=dict)
    collected_context_meta: Dict[str, Dict[str, Any]] = field(default_factory=dict)
    
    # 历史分析记录
    history_qa: List[Dict[str, Any]] = field(default_factory=list)
    
    # Guided Questions 回答记录
    guided_answers: Dict[str, str] = field(default_factory=dict)
    
    # 最终判定
    final_verdict: Optional[str] = None
    confidence: float = 0.0
    
    # 请求跟踪
    failed_requests: set = field(default_factory=set)
    attempted_requests: Dict[str, int] = field(default_factory=dict)
    consecutive_failures: int = 0

    recent_context_ids: List[str] = field(default_factory=list)
    redundant_requests: set = field(default_factory=set)

    # 有效调用者/被调用者白名单（动态更新）
    valid_callers: set = field(default_factory=set)
    valid_callees: set = field(default_factory=set)
    
    def add_qa_record(
        self,
        question: str,
        answer: str,
        iteration: int,
        prompt: Optional[str] = None,
        llm_result: Optional[Dict[str, Any]] = None,
        need: Optional[List[Dict[str, Any]]] = None,
    ):
        """添加问答记录"""
        rec: Dict[str, Any] = {
            "iteration": iteration,
            "question": question,
            "answer": answer,
        }
        if prompt is not None:
            rec["prompt"] = str(prompt)
        if llm_result is not None:
            rec["llm_result"] = llm_result
        if need is not None:
            rec["need"] = need
        self.history_qa.append(rec)

    def mark_context_for_replay(self, req_id: str) -> None:         # 标记上下文用于重放
        rid = str(req_id or "").strip()
        if not rid:
            return
        if rid in self.recent_context_ids:
            return
        self.recent_context_ids.append(rid)

    def set_context_meta(
        self,
        req_id: str,
        *,
        file_path: Optional[str] = None,
        start_line: Optional[int] = None,
        end_line: Optional[int] = None,
        kind: Optional[str] = None,
    ) -> None:
        rid = str(req_id or "").strip()
        if not rid:
            return
        meta = self.collected_context_meta.get(rid) or {}
        if file_path:
            meta["file_path"] = str(file_path)
        if start_line is not None:
            try:
                meta["start_line"] = int(start_line)
            except Exception:
                pass
        if end_line is not None:
            try:
                meta["end_line"] = int(end_line)
            except Exception:
                pass
        if kind:
            meta["kind"] = str(kind)
        if meta:
            self.collected_context_meta[rid] = meta
    
    def get_history_text(self) -> str:                  # 获取历史问答文本
        """获取历史问答文本"""
        if not self.history_qa:
            return ""
        
        text = "=== 历史分析记录 ===\n"
        for record in self.history_qa:
            text += f"\n[迭代 {record['iteration']}]\n"
            text += f"分析摘要: {record['answer'][:500]}...\n" if len(record['answer']) > 500 else f"分析摘要: {record['answer']}\n"
        return text
    
    def get_collected_context_text(self) -> str:
        """获取已收集的上下文文本"""
        return self.get_collected_context_text_with_limit()

    def get_collected_context_text_with_limit(
        self,
        *,
        per_item_max_len: int = 3200,
        max_total_len: int = 90000,
        full: bool = False,
    ) -> str:
        if not self.collected_contexts:
            return ""
        
        text = "\n=== 已收集的相关代码片段 ===\n"
        total = 0
        for name, code in self.collected_contexts.items():      # 遍历已收集的上下文
            if not isinstance(code, str):
                code = str(code)
            if full:
                chunk = code
            else:
                chunk = self._truncate_context_code(code, max_len=int(per_item_max_len))            # 截断上下文代码
            add = f"\n--- {name} ---\n{chunk}\n"
            if int(max_total_len) > 0 and total + len(add) > int(max_total_len):        # 检查是否超出总长度限制
                remaining = int(max_total_len) - total
                if remaining <= 0:
                    break
                text += add[:remaining]
                total += remaining
                break
            text += add
            total += len(add)
        return text

    def get_recent_context_text(self, clear: bool = True) -> str:
        if not self.recent_context_ids:
            return ""
        uniq: List[str] = []
        seen = set()
        for rid in list(self.recent_context_ids)[-10:]:
            if rid in seen:
                continue
            seen.add(rid)
            uniq.append(rid)

        pieces: List[str] = []
        for rid in uniq[-6:]:
            code = self.collected_contexts.get(rid)
            if not code:
                continue
            truncated = self._truncate_context_code(str(code), max_len=24000)
            pieces.append(f"\n--- {rid} (replay) ---\n{truncated}\n")

        if clear:
            self.recent_context_ids.clear()

        if not pieces:
            return ""
        return "\n=== 本轮重点回灌上下文(更完整) ===\n" + "".join(pieces)

    def get_context_inventory_text(self, *, max_items: int = 80, max_entities: int = 120) -> str:
        if not self.collected_contexts:
            return ""

        keys = list(self.collected_contexts.keys())
        keep: List[str] = []
        if keys:
            keep.append(keys[0])
        if len(keys) > 1:
            tail = keys[1:]
            if int(max_items) > 0:
                tail = tail[-int(max_items) :]
            keep.extend(tail)

        uniq: List[str] = []
        seen = set()
        for k in keep:
            if k in seen:
                continue
            seen.add(k)
            uniq.append(k)

        entities: List[str] = []
        ent_seen = set()
        for k in uniq:
            if ":" in k:
                ent = k.split(":", 1)[1].strip()
                if ent and ent not in ent_seen:
                    ent_seen.add(ent)
                    entities.append(ent)
                    if int(max_entities) > 0 and len(entities) >= int(max_entities):
                        break

        text = "\n=== Context Inventory (authoritative) ===\n"
        text += "已提供的上下文ID（need中禁止重复请求以下ID）：\n"
        for k in uniq:
            text += f"  - {k}\n"
        if entities:
            text += "已拓展的实体名称（need中不要重复请求；即使片段截断也视为已提供）：\n"
            text += "  - " + ", ".join(entities) + "\n"
        return text

    @staticmethod
    def _truncate_context_code(code: str, max_len: int = 6000) -> str:
        s = str(code or "")
        if len(s) <= int(max_len):
            return s

        lines = s.splitlines()
        if not lines:
            return s[: int(max_len)]

        key_re = re.compile(                
            r"(?i)\b("
            r"sizeof|strlen|strn(?:cpy|cat)|snprintf|sprintf|vsnprintf|vsprintf|mem(?:cpy|move|set)|"
            r"malloc|calloc|realloc|free|new|delete|alloc|copy|truncate|limit|max|min|bound|"
            r"return|goto|break|continue|if|else|while|for|switch|case|assert|"
            r"nvram|get_def|config|getenv|argv|recv|read|http|cgi|param"
            r")\b"
        )

        keep = set()

        def _mark(i: int, pad: int) -> None:
            a = max(0, i - pad)
            b = min(len(lines) - 1, i + pad)
            for k in range(a, b + 1):
                keep.add(k)

        head_n = min(24, len(lines))
        tail_n = min(14, len(lines))
        for i in range(head_n):
            keep.add(i)
        for i in range(max(0, len(lines) - tail_n), len(lines)):
            keep.add(i)

        hits = 0
        for i, ln in enumerate(lines):
            if hits >= 28:
                break
            if not ln or not ln.strip():
                continue
            if key_re.search(ln):
                _mark(i, 2)
                hits += 1

        idxs = sorted(keep)
        if not idxs:
            return s[: int(max_len)]

        out: List[str] = []
        last = None
        for i in idxs:
            if last is not None and i > last + 1:
                out.append("...")
            out.append(lines[i])
            last = i

        joined = "\n".join(out).strip()
        if len(joined) <= int(max_len):
            return joined

        parts = joined.splitlines()
        head = "\n".join(parts[: max(1, min(len(parts), 40))])
        if len(head) >= int(max_len):
            return head[: int(max_len)]

        remaining = int(max_len) - len(head) - 5
        tail = "\n".join(parts[-max(1, min(len(parts), 18)) :])
        if len(tail) > remaining:
            tail = tail[-remaining:]
        return (head + "\n...\n" + tail).strip()
    
    def get_failed_requests_text(self) -> str:
        """获取失败请求的反馈文本"""
        if not self.failed_requests and not self.redundant_requests:
            return ""
        
        text = "\n=== [WARN] 上下文请求状态 ===\n"
        if self.failed_requests:
            text += "以下请求已尝试但未找到相关代码:\n"
            for req in self.failed_requests:
                text += f"  - {req}\n"
        if self.redundant_requests:
            text += "以下信息已提供（不要重复请求；请基于已给片段推进判断）:\n"
            for req in self.redundant_requests:
                text += f"  - {req}\n"
        text += "\n请基于现有信息进行判断；不要重复请求以上内容。若必须扩展同一实体片段，请在 reason 中明确说明需要上方/下方/两者。\n"
        return text


@dataclass
class AnalysisResult:
    """分析结果数据模型"""
    filename: str
    function_name: str
    dangerous_functions: List[str]
    dangerous_calls_count: int
    iterations: int
    verdict: str
    confidence: float
    why: str
    vulnerability_type: Optional[str] = None
    vulnerability_path: List[str] = field(default_factory=list)
    recommendation: str = ""
    guided_analysis: Dict[str, str] = field(default_factory=dict)
    call_chain: List[str] = field(default_factory=list)
    analyzed_functions: List[str] = field(default_factory=list)
    failed_requests: List[str] = field(default_factory=list)
    analysis_history: List[Dict[str, Any]] = field(default_factory=list)
    
    @classmethod
    def from_analysis_context(cls, context: AnalysisContext, **kwargs) -> 'AnalysisResult':
        """从分析上下文创建结果对象"""
        return cls(
            filename=kwargs.get('filename', ''),
            function_name=kwargs.get('function_name', ''),
            dangerous_functions=kwargs.get('dangerous_functions', []),
            dangerous_calls_count=kwargs.get('dangerous_calls_count', 0),
            iterations=context.iteration,
            verdict=context.final_verdict or 'NEED_MORE_CONTEXT',
            confidence=context.confidence,
            why=kwargs.get('why', ''),
            vulnerability_type=kwargs.get('vulnerability_type'),
            vulnerability_path=kwargs.get('vulnerability_path', []),
            recommendation=kwargs.get('recommendation', ''),
            guided_analysis=context.guided_answers,
            call_chain=context.call_chain,
            analyzed_functions=context.analyzed_functions,
            failed_requests=list(context.failed_requests),
            analysis_history=[
                {
                    "iteration": r.get("iteration"),
                    "summary": r.get("answer"),
                    "question": r.get("question"),
                    "prompt": r.get("prompt"),
                    "llm_result": r.get("llm_result"),
                    "need": r.get("need"),
                }
                for r in context.history_qa
            ]
        )
