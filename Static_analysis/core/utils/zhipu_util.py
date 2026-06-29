"""
ZhipuAI utility class for LLM interactions
"""

import os
from typing import Dict, List, Any, Optional

# 尝试导入新 SDK (zai)，如果失败则使用旧 SDK (zhipuai)
try:
    from zai import ZhipuAiClient as ZhipuAI
    _USE_NEW_SDK = True
except ImportError:
    from zhipuai import ZhipuAI
    _USE_NEW_SDK = False


class ZhipuAIUtil:
    """
    Utility class for interacting with ZhipuAI API
    """

    def __init__(self, api_key: Optional[str] = None):
        self.api_key = api_key or os.getenv("ZHIPUAI_API_KEY")
        if not self.api_key:
            raise ValueError("ZhipuAI API key not provided and not found in environment")

        self.client = ZhipuAI(api_key=self.api_key)

    def chat_completion(
        self,
        messages: List[Dict[str, str]],
        model: str = "glm-4.7-flash",
        temperature: float = 0.2,
        max_tokens: int = 65536,
    ) -> str:
        try:
            response = self.client.chat.completions.create(
                model=model,
                messages=messages,
                temperature=temperature,
                max_tokens=max_tokens,
                stream=False,
            )

            if response.choices and len(response.choices) > 0:
                return response.choices[0].message.content
            raise RuntimeError("No response content received")

        except Exception as e:
            raise RuntimeError(f"ZhipuAI API error: {str(e)}")

    def models_list(self) -> List[Dict[str, Any]]:
        try:
            response = self.client.models.list()
            return [model.model_dump() for model in response.data]
        except Exception as e:
            raise RuntimeError(f"Failed to list models: {str(e)}")

