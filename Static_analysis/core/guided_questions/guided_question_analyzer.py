"""引导式提问分析器"""

from typing import Dict, Any, Optional
from ..models.enums import ContextRequestType


class GuidedQuestionAnalyzer:
    """引导式提问分析器"""

    SYSTEM_MESSAGE = (
        "你是一个严谨的安全分析专家。只输出一个严格JSON对象（不要多余文本/Markdown）。"
        "核心原则：若无逐字证据则不判定漏洞（无罪推定、误报成本优先）。"
        "证据规则：必须逐字引用提供的代码/上下文；禁止编造不存在的检查/约束/数据流/调用链。"
        "可控性要求：Source 必须是明确的外部输入接口（如 HTTP 参数、网络数据包、环境变量、文件输入等），严禁将来源不明的函数参数默认为可控。"
        "上下文请求限制：禁止在 need 中请求或扩展标准库/系统库函数的实现或“库函数调用上下文”（例如 system/sprintf/printf/strcpy/malloc/free 等）。"
        "若要判断权限降级/隔离/输入校验等，只能通过调用点附近代码，或请求 caller/全局变量/项目内函数来补全证据。"
        "稳定性协议："
        "1) 只使用 verdict=TRUE_POSITIVE|FALSE_POSITIVE|NEED_MORE_CONTEXT。"
        "2) 不要在缺少新证据时反复改变结论；如果与上一轮相比没有新增逐字证据，请保持 verdict 不变。"
        "3) 若要从 NEED_MORE_CONTEXT 变为 TRUE_POSITIVE/FALSE_POSITIVE，必须在 why 中明确写出“新增的逐字证据行”。"
        "4) need 列表最多 3 项，必须是新的、可检索的实体；不要重复请求已给上下文。"
        "5) 最小必要上下文原则：一旦在当前代码中确认了完整的漏洞路径（Source->Sink且无防护），立即判定 TRUE_POSITIVE，严禁请求额外上下文（如 Callers/Callees）。"
        "若确需扩展已给片段，允许在 need 中重复同一实体，但 reason 必须明确写明需要“上方/下方/两者”的更多行，以及缺失的信息点。"
    )

    @classmethod
    def system_message(cls) -> str:
        return cls.SYSTEM_MESSAGE
    
    GUIDED_QUESTIONS = {
        "declaration_and_size": """
1. 声明与大小：关键变量/缓冲区的声明位置与大小信息（逐字引用）。
""",
        "source_tracking": """
2. 来源追踪：关键参数来自哪里（赋值/拷贝/返回值/参数传递链，逐字引用）。
""",
        "constraint_checking": """
3. 约束检查：是否存在边界/校验/转义等防护；必须逐字引用对应条件/代码行，禁止编造。
""",
        "other_operations": """
4. 其他操作：调用前后对相关数据的写入/截断/重分配/状态变更（逐字引用）。
""",
    }
    
    @classmethod
    def get_all_questions(cls) -> str:
        """获取所有引导问题的文本"""
        return "\n".join(cls.GUIDED_QUESTIONS.values())
    
    @classmethod
    def build_audit_prompt(cls, function_name: str, dangerous_func: str,
                           code_context: str, additional_context: str = "",
                           failed_context: str = "") -> str:
        """构建审计思维流提示词"""
        danger = str(dangerous_func or "").strip().lower()
        extra = ""
        if danger in {"free", "delete", "kfree"}:
            extra = "\n补充问题（仅对释放类函数回答）：逐字引用释放参数、是否置空/清理、是否存在后续再次 free 或使用同一指针的证据。\n"

        prompt = f"""
任务：审计 `{function_name}` 中 `{dangerous_func}` 的调用是否构成真实漏洞。
要求：只基于提供的上下文逐字引用证据；无明确证据链则不判定漏洞；保持结论稳定。

判定协议（必须逐条满足，否则降级）：
1) TRUE_POSITIVE 仅当你能逐字引用证据同时证明：
   - 外部可控输入进入关键参数（必须明确引用 Source 来源，如 httpd_get_parm/recv/argv 等，严禁猜测）
   - 触发机制确定（可达、参数确实被使用）
   - 缺少有效防护（无白名单/无转义/无长度上界/无权限隔离等逐字证据）
   (注意：一旦满足上述条件，立即停止请求上下文，直接输出判定结果。)
2) FALSE_POSITIVE 仅当你能逐字引用证据证明：
   - 参数不可控（仅常量/仅内部固定值），或
   - 存在有效防护/上界约束足以阻断利用，或
   - 调用不可达（逐字证据证明路径不成立）
3) 其余一律 NEED_MORE_CONTEXT（并在 need 中提出“具体可检索”的缺失实体；若无法提出新的 need，则 need 置空并解释为何无法推进）。

上下文请求规则：
- 最小必要原则：如果在当前代码中已经发现了明确的 Source -> Sink 路径且无有效防护，请立即判定 TRUE_POSITIVE，**不要**再请求 Callers 以试图寻找更多 Source 或验证更上层的逻辑。我们只需要确认当前函数内存在漏洞即可。
- 只有在“能明确指出缺少什么且该信息可能存在于代码库中”时，才输出 NEED_MORE_CONTEXT。
- need 列表必须是新的、可检索的实体；尽量不要重复请求 Context Snippets 中已出现的实体/片段。
- 如果注释中包含函数/变量的 Address (如 0x4434d0)，请务必在 need 中提供 "address" 字段，这将极大提高查找准确率。
- 禁止在 need 中请求或扩展标准库/系统库函数（例如 system/sprintf/printf/strcpy/malloc/free 等）；如需判断权限/隔离/校验，只能请求 caller 或相关项目内实体（全局变量/宏/结构体/项目内函数）。
- 如果你无法提出新的具体 need（例如只能泛泛地说“需要更多上下文”或重复已给内容），请返回 NEED_MORE_CONTEXT 且 need 置空，并在 why 里说明当前为何无法继续推进。
- 如果你认为“同一实体的片段被截断”导致无法判断，允许在 need 中重复该实体，但 reason 必须明确指出要扩展“上方/下方/两者”的代码行，并写出缺失点是什么（例如缺少边界检查所在位置）。
- 命名规范：name 字段必须是精确的标识符（函数名/变量名），严禁包含“的调用者”、“callers of”等描述性文字。
- 元数据尊重：若上下文头部显示某字段为空（如 Callers: ），或出现 [Missing Callers] 标记，请勿请求该类型上下文，这表示静态分析确认无数据。

=== Code ===
```c
{code_context}
```

=== Context Snippets (may be truncated) ===
{additional_context}
{failed_context}

按以下 4 项输出 guided_analysis（每项可简短，但必须引用证据）：
{cls.get_all_questions()}
{extra}

输出：严格 JSON（不要 Markdown/解释性文字）：
```json
{{
    "verdict": "TRUE_POSITIVE" | "FALSE_POSITIVE" | "NEED_MORE_CONTEXT",
    "confidence": 0.0 ~ 10.0,
    "guided_analysis": {{
        "declaration_and_size": "对问题1的分析...",
        "source_tracking": "对问题2的分析...",
        "constraint_checking": "对问题3的分析...",
        "other_operations": "对问题4的分析..."
    }},
    "why": "关键推理要点(简短)",
    "vulnerability_type": "漏洞类型(如command_injection, buffer_overflow, format_string等，若无则为null)",
    "vulnerability_path": ["外部输入点 (如 httpd_get_parm)", "传播函数/变量 (如 var_x)", "最终触发点 (如 system)"],
    "evidence": {{
        "constraint_checking": ["逐字引用的条件/代码行..."],
        "memory_safety": ["逐字引用的free参数/置空/再次使用证据..."],
        "reachability": [
          "逐字引用：外部输入来源/赋值/传播证据（例如 httpd_get_parm/nvram_set/argv/recv/read 等）",
          "逐字引用：危险调用点本身（例如 system(...)/sprintf(...)/free(...)）"
        ]
    }},
    "need": [
        {{
            "type": "caller|callee|global_var",
            "name": "实体名称（严禁添加'的调用者'/'callers of'等描述词，只填准确的函数/变量名）",
            "address": "实体地址(可选，如0x401000，若注释中有请务必提供)",
            "reason": "为什么需要这个信息"
        }}
    ],
    "recommendation": "修复建议(若为TRUE_POSITIVE)"
}}
```
"""
        return prompt

    @classmethod
    def build_iteration_prompt(
        cls,
        *,
        function_name: str,
        dangerous_func: str,
        code_context: str,
        additional_context: str = "",
        failed_context: str = "",
        context_inventory: str = "",
        iteration: int = 2,
        previous_summary: Optional[str] = None,
    ) -> str:
        danger = str(dangerous_func or "").strip().lower()
        extra = ""
        if danger in {"free", "delete", "kfree"}:
            extra = "\n补充问题（仅对释放类函数回答）：逐字引用释放参数、是否置空/清理、是否存在后续再次 free 或使用同一指针的证据。\n"

        prev = (previous_summary or "").strip()
        if prev:
            prev = prev[:1200]

        prompt = f"""
你正在进行第 {int(iteration)} 轮复核分析（目标不变，但请按“迭代协议”执行）。

迭代协议（强制）：
1) 先阅读 Context Inventory，视其为“已提供清单”；need 中禁止请求清单内任何ID/实体（即使片段被截断也视为已提供）。
2) 若与上一轮相比没有新增“逐字证据行”，请保持 verdict 不变，并在 why 中说明“本轮未获得新增逐字证据”。
3) 若要改变 verdict，必须在 why 中明确列出“新增的逐字证据行”（原文拷贝）。
4) need 列表最多 3 项；每项必须是新的、可检索的实体，并写清楚缺失点。
5) 命名规范：name 字段必须是精确的标识符（函数名/变量名），严禁包含“的调用者”、“callers of”等描述性文字。
6) 地址优先：若注释中包含 Address (如 0x4434d0)，务必在 need 中提供 "address" 字段，这比名称查找更准确。
7) 元数据尊重：若上下文头部显示某字段为空（如 Callers: ），或出现 [Missing Callers] 标记，请勿请求该类型上下文，这表示静态分析确认无数据。
8) 函数扩展限制：只能请求扩展 `Callees:` 列表中明确列出的函数。任何未列出的函数默认视为库函数或不可见，严禁请求（除非它是明确的全局变量）。
9) 白名单约束：系统维护了严格的 Callers/Callees 白名单（基于代码元数据）。
   1. 仅允许请求上下文注释中明确列出的函数（Callers: A, B 或 Callees: C, D）。
   2. 严禁请求不在列表中的函数，否则会被系统拦截并视为无效。
   3. 允许请求 **已获取的上下文函数** 的 Caller（即 Caller 的 Caller），以追踪更上层数据流。
   4. 若目标函数显示 [Missing Callers]，严禁请求其 Caller。
10) 禁止请求标准库（system/sprintf/malloc等）；如需判断逻辑，请请求 caller 或项目内相关实体（支持全局变量模糊匹配）。
11) 最小必要原则：如果在当前代码中已经发现了明确的 Source -> Sink 路径且无有效防护，请立即判定 TRUE_POSITIVE，**不要**再请求 Callers 以试图寻找更多 Source 或验证更上层的逻辑。我们只需要确认当前函数内存在漏洞即可。
例外：若你确信同一实体的上下文“被截断”导致无法判断，允许重复请求该实体，但 reason 必须明确写明需要扩展“上方/下方/两者”，并说明缺失点是什么。

上一轮摘要（仅供保持稳定/对齐，不是证据）：
{prev if prev else "(无)"}

任务：审计 `{function_name}` 中 `{dangerous_func}` 的调用是否构成真实漏洞。
要求：只基于提供的上下文逐字引用证据；无明确证据链则不判定漏洞；保持结论稳定。
约束：如果上下文里出现扫描器/告警结论（例如 CodeQL Alert），仅视为线索；禁止顺着告警结论推理。

判定协议（必须逐条满足，否则降级）：
1) TRUE_POSITIVE 仅当你能逐字引用证据同时证明：
   - 外部可控输入进入关键参数（必须明确引用 Source 来源，如 httpd_get_parm/recv/argv 等，严禁猜测）
   - 触发机制确定（可达、参数确实被使用）
   - 缺少有效防护（无白名单/无转义/无长度上界/无权限隔离等逐字证据）
   (注意：一旦满足上述条件，立即停止请求上下文，直接输出判定结果。)
2) FALSE_POSITIVE 仅当你能逐字引用证据证明：
   - 参数不可控（仅常量/仅内部固定值），或
   - 存在有效防护/上界约束足以阻断利用，或
   - 调用不可达（逐字证据证明路径不成立）
3) 其余一律 NEED_MORE_CONTEXT（并在 need 中提出“具体可检索”的缺失实体；若无法提出新的 need，则 need 置空并解释为何无法推进）。

=== Code ===
```c
{code_context}
```

{context_inventory}

=== Context Snippets (may be truncated) ===
{additional_context}
{failed_context}

按以下 4 项输出 guided_analysis（每项可简短，但必须引用证据）：
{cls.get_all_questions()}
{extra}

输出：严格 JSON（不要 Markdown/解释性文字）：
```json
{{
    "verdict": "TRUE_POSITIVE" | "FALSE_POSITIVE" | "NEED_MORE_CONTEXT",
    "confidence": 0.0 ~ 10.0,
    "guided_analysis": {{
        "declaration_and_size": "对问题1的分析...",
        "source_tracking": "对问题2的分析...",
        "constraint_checking": "对问题3的分析...",
        "other_operations": "对问题4的分析..."
    }},
    "why": "关键推理要点(简短)",
    "vulnerability_type": "漏洞类型(如command_injection, buffer_overflow, format_string等，若无则为null)",
    "vulnerability_path": ["外部输入点 (如 httpd_get_parm)", "传播函数/变量 (如 var_x)", "最终触发点 (如 system)"],
    "evidence": {{
        "constraint_checking": ["逐字引用的条件/代码行..."],
        "memory_safety": ["逐字引用的free参数/置空/再次使用证据..."],
        "reachability": [
          "逐字引用：外部输入来源/赋值/传播证据（例如 httpd_get_parm/nvram_set/argv/recv/read 等）",
          "逐字引用：危险调用点本身（例如 system(...)/sprintf(...)/free(...)）"
        ]
    }},
    "need": [
        {{
            "type": "caller|callee|global_var",
            "name": "实体名称（严禁添加'的调用者'/'callers of'等描述词，只填准确的函数/变量名）",
            "reason": "为什么需要这个信息"
        }}
    ],
    "recommendation": "修复建议(若为TRUE_POSITIVE)"
}}
```
"""
        return prompt
