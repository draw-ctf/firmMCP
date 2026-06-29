# suanli_llm_client.py
import json
import os
import random
import re
import time
from typing import Any, Dict, List, Optional

import requests

from .llm_client import LLMClient

class SuanliLLM(LLMClient):
    def __init__(
        self,
        api_key: Optional[str] = None,
        model: str = "free:QwQ-32B",
        temperature: float = 0.2,
        max_tokens: int = 4096,
        url: str = "https://api.suanli.cn/v1/chat/completions",
        verify_ssl: bool = False,
    ):
        self.api_key = api_key or os.environ.get("SUANLI_API_KEY")
        self.model = model
        self.temperature = temperature
        self.max_tokens = max_tokens
        self.url = url
        self.verify_ssl = verify_ssl

        self.headers = {
            "Authorization": f"Bearer {self.api_key}",
            "Content-Type": "application/json",
        }

    def chat_raw(self, messages: List[Dict[str, str]]) -> Any:
        data = {
            "model": self.model,
            "messages": messages,
            "stream": False,
            "temperature": self.temperature,
            "max_tokens": self.max_tokens,
        }
        try:
            resp = requests.post(
                self.url,
                headers=self.headers,
                json=data,
                verify=self.verify_ssl,
                timeout=180,
            )
            resp.raise_for_status()
            res_json = resp.json()
            if "choices" in res_json and len(res_json["choices"]) > 0:
                content = res_json["choices"][0]["message"]["content"]
                return content
            return {"error": "No content in response", "raw": res_json}
        except Exception as e:
            return {"error": str(e)}

    def chat_json(self, messages: List[Dict[str, str]]) -> Dict[str, Any]:
        raw = self.chat_raw(messages)
        if isinstance(raw, str):
            return self._extract_json(raw)
        return raw
