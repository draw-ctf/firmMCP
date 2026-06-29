"""枚举定义"""

from enum import Enum


class Verdict(Enum):
    """判定结果枚举"""
    TRUE_POSITIVE = "TRUE_POSITIVE"
    FALSE_POSITIVE = "FALSE_POSITIVE"
    NEED_MORE_CONTEXT = "NEED_MORE_CONTEXT"


class ContextRequestType(Enum):
    """上下文请求类型"""
    CALLER = "caller"
    CALLEE = "callee"
    GLOBAL_VAR = "global_var"