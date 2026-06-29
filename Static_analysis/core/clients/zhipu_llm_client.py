# zhipu_llm_client.py
import json
import re
from typing import Any, Dict, List, Optional

from .llm_client import LLMClient
from ..utils.zhipu_util import ZhipuAIUtil


class ZhipuLLM(LLMClient):
    def __init__(
        self,
        util: Optional[ZhipuAIUtil] = None,
        model: str = "glm-4.7-flash",
        temperature: float = 0.2,
        max_tokens: int = 65536,
    ):
        self.util = util or ZhipuAIUtil()
        self.model = model
        self.temperature = temperature
        self.max_tokens = max_tokens

    def chat_raw(self, messages: List[Dict[str, str]]) -> str:
        """发送请求并返回原始响应（字符串） - 与基类兼容的实现"""
        text = self.util.chat_completion(
            messages=messages,
            model=self.model,
            temperature=self.temperature,
            max_tokens=self.max_tokens,
        )

        if isinstance(text, str) and text.startswith("错误:"):
            raise RuntimeError(text)

        return text

    def chat_json(self, messages: List[Dict[str, str]]) -> Dict[str, Any]:
        """发送请求并解析为 JSON - 与基类兼容的实现"""
        text = self.chat_raw(messages)

        if isinstance(text, str) and text.startswith("错误:"):
            raise RuntimeError(text)

        # 使用基类的通用 JSON 提取方法
        try:
            return self._extract_json(text)
        except Exception as e:
            raise ValueError(f"Failed to parse LLM response into JSON: {e}\nRaw: {text[:500]}")

