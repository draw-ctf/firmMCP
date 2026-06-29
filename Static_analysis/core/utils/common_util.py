"""
通用工具函数模块
提供项目范围内可复用的工具函数
"""

import re
from pathlib import Path
from typing import Any, Dict, List, Optional


# ==================== 路径工具 ====================

def get_repo_root() -> str:
    """获取项目根目录"""
    return str(Path(__file__).parent.parent.parent)


def find_file_in_parents(filename: str, start_dir: Optional[str] = None) -> Optional[str]:
    """在父目录中查找文件"""
    current = Path(start_dir or get_repo_root())
    for _ in range(10):  # 最多向上查找10层
        candidate = current / filename
        if candidate.exists():
            return str(candidate)
        parent = current.parent
        if parent == current:
            break
        current = parent
    return None


# ==================== 文件读写 ====================

def read_text_file(path: str) -> Optional[List[str]]:
    """读取文本文件，返回行列表"""
    try:
        with open(path, "r", encoding="utf-8", errors="ignore") as f:
            return f.readlines()
    except Exception:
        return None


def read_file_content(path: str) -> Optional[str]:
    """读取文件完整内容"""
    try:
        with open(path, "r", encoding="utf-8", errors="ignore") as f:
            return f.read()
    except Exception:
        return None


# ==================== 代码提取 ====================

def extract_window(lines: List[str], line_no: int, window: int) -> str:
    """提取代码窗口"""
    if not lines or line_no <= 0:
        return ""
    n = len(lines)
    start = max(0, line_no - 1 - window)
    end = min(n, line_no - 1 + window + 1)
    return "".join(f"{i+1}: {lines[i]}" for i in range(start, end))


# ==================== 文本处理 ====================

def flatten_texts(obj: Any) -> List[str]:
    """递归展开嵌套对象为文本列表"""
    out: List[str] = []
    if obj is None:
        return out
    if isinstance(obj, str):
        return [obj]
    if isinstance(obj, list):
        for item in obj:
            out.extend(flatten_texts(item))
    elif isinstance(obj, dict):
        for v in obj.values():
            out.extend(flatten_texts(v))
    return out


# ==================== 漏洞优先级 ====================

def severity_rank(sev: str) -> int:
    """严重程度排序值"""
    s = (sev or "").strip().upper()
    ranks = {"ERROR": 3, "WARNING": 2, "INFO": 1}
    return ranks.get(s, 0)


# ==================== 正则表达式 ====================

# 命令注入检测正则
CMD_CALL_RE = re.compile(
    r"\b(system|popen)\s*\(\s*(?:L|u|u8)?\s*\"([^\"\\]|\\.)*\"\s*(?:,|\))",
    re.IGNORECASE,
)


def is_hardcoded_command_call(line: str) -> bool:
    """检测是否使用硬编码命令"""
    return bool(CMD_CALL_RE.search(line or ""))
