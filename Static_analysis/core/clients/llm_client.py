import json
import re
from typing import Any, Dict, List, Type, TypeVar, Optional
from pydantic import BaseModel

T = TypeVar("T", bound=BaseModel)

class LLMClient:
    """
    LLM 客户端基类
    """

    def chat_raw(self, messages: List[Dict[str, str]]) -> Any:
        """发送原始请求并返回响应内容（通常是字符串或原始 dict）"""
        raise NotImplementedError

    def chat_model(self, messages: List[Dict[str, str]], response_model: Type[T]) -> T:
        """发送请求并解析为 Pydantic 模型"""
        raw_response = self.chat_raw(messages)
        
        # 如果 raw_response 已经是 dict，直接解析
        if isinstance(raw_response, dict) and not raw_response.get("error"):
             return response_model.model_validate(raw_response)
        
        # 如果是字符串，尝试提取并解析 JSON
        if isinstance(raw_response, str):
            try:
                obj = self._extract_json(raw_response)
                return response_model.model_validate(obj)
            except Exception as e:
                raise ValueError(f"Failed to parse LLM response into {response_model.__name__}: {e}\nRaw: {raw_response[:500]}")
        
        if isinstance(raw_response, dict) and raw_response.get("error"):
            raise RuntimeError(f"LLM Error: {raw_response.get('error')}")
            
        raise ValueError(f"Unexpected response type from LLM: {type(raw_response)}")

    def _extract_json(self, text: str) -> Dict[str, Any]:
        """通用的 JSON 提取和修复逻辑"""
        obj_str = ""
        try:
            # 1. 尝试寻找第一个完整的 JSON 对象
            obj_str = self._extract_first_json_object_str(text)
            return json.loads(obj_str)
        except Exception as e1:
            # 尝试截断修复逻辑（针对 Incomplete JSON object）
            if "Incomplete" in str(e1) or "Expecting" in str(e1):
                try:
                    repaired_str = self._repair_truncated_json(text)
                    if repaired_str:
                        return json.loads(repaired_str)
                except:
                    pass
            
            if not obj_str:
                raise ValueError(f"Could not extract valid JSON: {e1}")
            try:
                # 2. 尝试修复反斜杠后再次解析
                fixed = self._fix_invalid_json_backslashes(obj_str)
                return json.loads(fixed)
            except Exception as e2:
                raise ValueError(f"Could not extract valid JSON: {e2}")

    def _repair_truncated_json(self, text: str) -> Optional[str]:
        """尝试修复被截断的 JSON（补全括号和引号）"""
        s = text.strip()
        start = s.find("{")
        if start < 0:
            return None
        
        s = s[start:]
        # 移除结尾的 Markdown 代码块标识
        if s.endswith("```"):
            s = s[:-3].strip()
        
        # 统计平衡性
        depth = 0
        in_str = False
        str_ch = ""
        esc = False
        
        repaired = []
        for i in range(len(s)):
            ch = s[i]
            repaired.append(ch)
            if in_str:
                if esc:
                    esc = False
                    continue
                if ch == "\\":
                    esc = True
                    continue
                if ch == str_ch:
                    in_str = False
                continue
            
            if ch == '"' or ch == "'":
                in_str = True
                str_ch = ch
                continue
            
            if ch == "{":
                depth += 1
            elif ch == "}":
                depth -= 1
        
        # 修复逻辑
        res = "".join(repaired)
        if in_str:
            res += str_ch
        
        # 补全所有未闭合的层级
        while depth > 0:
            # 检查最后一个字符，如果不是逗号或左括号，可能需要补齐引号后的结构
            res = res.rstrip()
            if res.endswith(","):
                res = res[:-1]
            
            # 如果看起来在 key 后面缺少 value
            if res.endswith(":"):
                res += ' ""'
            
            res += "}"
            depth -= 1
        
        return res

    def _extract_first_json_object_str(self, text: str) -> str:
        s = text or ""
        start = s.find("{")
        if start < 0:
            raise ValueError("No JSON object found")

        depth = 0
        in_str = False
        str_ch = ""
        esc = False

        for i in range(start, len(s)):
            ch = s[i]
            if in_str:
                if esc:
                    esc = False
                    continue
                if ch == "\\":
                    esc = True
                    continue
                if ch == str_ch:
                    in_str = False
                continue

            if ch == '"' or ch == "'":
                in_str = True
                str_ch = ch
                continue

            if ch == "{":
                depth += 1
                continue
            if ch == "}":
                depth -= 1
                if depth == 0:
                    return s[start : i + 1]
        raise ValueError("Incomplete JSON object")

    def _fix_invalid_json_backslashes(self, s: str) -> str:
        out: List[str] = []
        i = 0
        while i < len(s):
            ch = s[i]
            if ch != "\\":
                out.append(ch)
                i += 1
                continue
            if i + 1 >= len(s):
                out.append("\\\\")
                i += 1
                continue
            nxt = s[i + 1]
            if nxt in ['\\', '/', '"', "b", "f", "n", "r", "t"]:
                out.append("\\")
                out.append(nxt)
                i += 2
                continue
            if nxt == "u" and i + 5 < len(s):
                hex_part = s[i + 2 : i + 6]
                if all(c in "0123456789abcdefABCDEF" for c in hex_part):
                    out.append(s[i : i + 6])
                    i += 6
                    continue
            out.append("\\\\")
            out.append(nxt)
            i += 2
        return "".join(out)

