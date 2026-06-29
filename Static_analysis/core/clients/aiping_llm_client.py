# aiping_llm_client.py
import json
import os
import re
from typing import Any, Dict, List, Optional

from openai import OpenAI

from .llm_client import LLMClient


# JSON提取正则表达式
_JSON_RE = re.compile(r"\{.*\}", flags=re.S)


def _extract_json_obj(text: str) -> Dict[str, Any]:
    """提取JSON对象"""
    m = _JSON_RE.search(text or "")
    if not m:
        raise ValueError("No JSON object found in model output")
    return json.loads(m.group(0))


def _validate_contract(obj: Dict[str, Any]) -> None:
    """验证AIPING响应格式契约"""
    if not isinstance(obj, dict):
        raise ValueError("Output is not a dict")
    analysis = obj.get("analysis")
    if not isinstance(analysis, dict):
        raise ValueError("Missing 'analysis' dict")
    required = [
        "declaration_and_size",
        "source_tracking",
        "constraints",
        "other_operations",
    ]
    missing = [k for k in required if k not in analysis]
    if missing:
        raise ValueError(f"analysis missing keys: {missing}")


class AipingLLM(LLMClient):
    """AIPING LLM 客户端（OpenAI 兼容接口）"""
    
    def __init__(
        self,
        api_key: Optional[str] = None,
        base_url: str = "https://aiping.cn/api/v1",
        model: str = "Qwen3-32B",
        temperature: float = 0.7,
        max_tokens: int = 4096,
        enable_thinking: bool = False,
    ):
        self.api_key = api_key or os.getenv("AIPING_API_KEY")
        if not self.api_key:
            raise ValueError("AIPING API key not provided and not found in environment")
        
        self.base_url = base_url or os.getenv("AIPING_BASE_URL", "https://aiping.cn/api/v1")
        self.model = model or os.getenv("AIPING_MODEL", "Qwen3-32B")
        self.temperature = temperature
        self.max_tokens = max_tokens
        self.enable_thinking = enable_thinking
        
        self.client = OpenAI(
            base_url=self.base_url,
            api_key=self.api_key
        )
    
    def chat_raw(self, messages: List[Dict[str, str]]) -> str:
        """发送流式请求并返回完整响应"""
        try:
            response = self.client.chat.completions.create(
                model=self.model,
                stream=True,
                extra_body={
                    "enable_thinking": self.enable_thinking,
                    "provider": {
                        "only": [], 
                        "order": [],
                        "sort": None,
                        "input_price_range": [0, 0], 
                        "output_price_range": [0, 0], 
                        "input_length_range": [],
                        "output_length_range": [],
                        "throughput_range": [],
                        "latency_range": []
                    }
                },
                messages=messages,
                temperature=self.temperature,
                max_tokens=self.max_tokens,
            )
            
            # 收集流式响应
            full_content = ""
            reasoning_content = ""
            
            for chunk in response:
                if not getattr(chunk, "choices", None):
                    continue
                
                # 获取思考内容
                reasoning = getattr(chunk.choices[0].delta, "reasoning_content", None)
                if reasoning:
                    reasoning_content += reasoning
                
                # 获取实际内容
                content = getattr(chunk.choices[0].delta, "content", None)
                if content:
                    full_content += content
            
            # 如果有思考内容，返回思考内容 + 实际内容
            if reasoning_content:
                return f"[思考过程]\n{reasoning_content}\n\n[回答]\n{full_content}"
            return full_content
            
        except Exception as e:
            raise RuntimeError(f"AIPING API error: {str(e)}")
    
    def chat_json(self, messages: List[Dict[str, str]]) -> Dict[str, Any]:
        """发送请求并返回 JSON 响应"""
        from .zhipu_llm_client import _extract_json_obj, _validate_contract
        
        text = self.chat_raw(messages)
        
        if isinstance(text, str) and text.startswith("错误:"):
            raise RuntimeError(text)
        
        try:
            obj = _extract_json_obj(text)
            _validate_contract(obj)
            return obj
        except Exception:
            # 修复逻辑
            repair_messages = list(messages)
            repair_messages.append(
                {
                    "role": "user",
                    "content": (
                        "你刚才的输出未满足格式要求。请严格只输出一个 JSON 对象（不要多余文字），并确保包含：\n"
                        "analysis.declaration_and_size\n"
                        "analysis.source_tracking\n"
                        "analysis.constraints\n"
                        "analysis.other_operations\n"
                        "同时给出 need_more(boolean)、requests(list)、conclusion(string)、confidence(string)。"
                    ),
                }
            )
            text2 = self.chat_raw(repair_messages)
            if isinstance(text2, str) and text2.startswith("错误:"):
                raise RuntimeError(text2)
            
            obj2 = _extract_json_obj(text2)
            _validate_contract(obj2)
            return obj2
