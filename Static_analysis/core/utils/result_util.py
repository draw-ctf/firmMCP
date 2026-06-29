"""
结果处理工具模块
提供批量裁决和结果格式化功能
"""

from typing import Any, Dict, List, Optional, Tuple

from core.models.data_models import GoFinding
from core.guided_questions.guided_question_analyzer import GuidedQuestionAnalyzer
from core.utils.common_util import (
    flatten_texts,
    is_hardcoded_command_call,
    extract_window,
    severity_rank,
)
from core.utils.scan_util import compute_vulnerability_priority


def build_batch_prompt(file_path: str, items: List[GoFinding], code_windows: Dict[str, str]) -> str:
    """构建批量裁决提示词"""
    entries: List[str] = []
    for i, f in enumerate(items, 1):
        key = f"{f.path}:{f.line}:{f.check_id}:{f.dangerous_func}"
        ctx = code_windows.get(key, "")
        entries.append(
            "\n".join(
                [
                    f"[{i}]",
                    f"path: {f.path}",
                    f"line: {f.line}",
                    f"check_id: {f.check_id}",
                    f"severity: {f.severity}",
                    f"dangerous_func: {f.dangerous_func}",
                    "context:",
                    ctx,
                ]
            )
        )

    body = "\n\n".join(entries)
    return f"""
你是一位严谨的安全审计专家。你将收到同一个文件中的多个"疑似危险点"片段（每个点给出行号与局部上下文）。

任务：
1) 逐个点位判断是否真实存在漏洞：TRUE_POSITIVE / FALSE_POSITIVE / NEED_MORE_CONTEXT
2) 必须基于提供的上下文逐字引用证据，不要编造不存在的检查/约束
3) 无罪推定：若无逐字证据链证明可利用漏洞，不得输出 TRUE_POSITIVE
4) TRUE_POSITIVE 仅当你能逐字引用证据同时证明："外部可控输入 -> 关键参数 -> 危险调用点"，且缺少有效防护
5) evidence 字段必须逐字引用 context 中的行（不要写"推断/可能/猜测"到 evidence）
6) NEED_MORE_CONTEXT：若无法确认关键参数可控/边界/可达/防护，请返回 NEED_MORE_CONTEXT，并在 need 中提出最多 3 个"具体可检索"的实体（caller/callee/global_var/宏/结构体/赋值点等）
7) confidence 必须从集合 {{0.1, 0.3, 0.6, 0.85, 0.95}} 中选择，并与 verdict 对齐（NEED_MORE_CONTEXT<=0.3，TRUE_POSITIVE>=0.85）
8) system/popen/exec* 优先评估命令/参数注入；free/delete 评估 UAF/Double Free 证据；格式化与拷贝类评估长度/边界与约束

文件：{file_path}

点位列表（每个点位的 context 已含行号）：
{body}

严格只输出一个 JSON 对象（不要其他文字），格式如下：
{{
  "file": "{file_path}",
  "items": [
    {{
      "path": "...",
      "line": 123,
      "check_id": "...",
      "dangerous_func": "...",
      "verdict": "TRUE_POSITIVE|FALSE_POSITIVE|NEED_MORE_CONTEXT",
      "confidence": 0.1|0.3|0.6|0.85|0.95,
      "vulnerability_type": "command_injection|buffer_overflow|format_string|uaf|double_free|other|null",
      "why": "简短原因",
      "evidence": ["逐字引用的关键行（来自context）"],
      "need": [
        {{"type":"caller|callee|global_var","name":"...","reason":"..."}}
      ]
    }}
  ]
}}
""".strip()


def triage_batch_per_file(
    llm: Any,
    grouped: Dict[str, List[GoFinding]],
    window: int,
    max_sites: int,
) -> List[Dict[str, Any]]:
    """按文件批量裁决"""
    from core.utils.common_util import read_text_file
    
    results: List[Dict[str, Any]] = []
    for path, items in grouped.items():
        lines = read_text_file(path)
        if not lines:
            for f in items:
                results.append({
                    "finding": to_finding_dict(f),
                    "batch_analysis": {"error": f"无法读取文件: {path}"},
                })
            continue

        chunk_size = max(1, int(max_sites))
        for idx in range(0, len(items), chunk_size):
            chunk = items[idx : idx + chunk_size]
            chunk.sort(
                key=lambda x: (
                    -compute_vulnerability_priority(x),
                    -int(getattr(x, "score", 0) or 0),
                    -severity_rank(x.severity),
                    x.line,
                    x.check_id,
                    x.dangerous_func,
                )
            )
            code_windows = {
                f"{f.path}:{f.line}:{f.check_id}:{f.dangerous_func}": 
                extract_window(lines, f.line, window) 
                for f in chunk
            }
            prompt = build_batch_prompt(path, chunk, code_windows)
            messages = [
                {"role": "system", "content": GuidedQuestionAnalyzer.system_message()},
                {"role": "user", "content": prompt},
            ]
            try:
                obj = llm.chat_json(messages)
            except Exception as e:
                obj = {"error": f"LLM 调用或解析失败: {e}"}
            
            if isinstance(obj, dict) and obj.get("error"):
                for f in chunk:
                    results.append({
                        "finding": to_finding_dict(f),
                        "batch_analysis": obj,
                    })
                continue
            
            # 构建映射表
            mapped: Dict[Tuple[str, int, str, str], Dict[str, Any]] = {}
            for it in (obj.get("items") or []) if isinstance(obj, dict) else []:
                try:
                    k = (str(it.get("path") or ""), int(it.get("line") or 0), 
                         str(it.get("check_id") or ""), str(it.get("dangerous_func") or ""))
                    mapped[k] = it
                except Exception:
                    continue

            for f in chunk:
                k = (f.path, f.line, f.check_id, f.dangerous_func)
                results.append({
                    "finding": to_finding_dict(f),
                    "batch_analysis": mapped.get(k, {"error": "LLM未返回该点位结果"}),
                })
    return results


def is_hardcoded_command_injection_finding(f: GoFinding) -> bool:
    """检查是否为硬编码命令注入发现"""
    if (f.check_id or "").strip() != "raptor-command-injection":
        return False
    fn = (f.dangerous_func or "").strip().lower()
    if fn not in {"system", "popen"}:
        return False
    return is_hardcoded_command_call(f.code or "")


def to_finding_dict(finding: Any) -> Dict[str, Any]:
    """将 GoFinding 对象或字典转换为标准字典格式"""
    if isinstance(finding, dict):
        return {
            "check_id": finding.get("check_id"),
            "path": finding.get("path"),
            "line": finding.get("line"),
            "severity": finding.get("severity"),
            "score": int(getattr(finding, "score", 0) or 0),
            "message": finding.get("message"),
            "code": finding.get("code"),
            "dangerous_func": finding.get("dangerous_func"),
        }
    return {
        "check_id": getattr(finding, "check_id", None),
        "path": getattr(finding, "path", None),
        "line": getattr(finding, "line", None),
        "severity": getattr(finding, "severity", None),
        "score": int(getattr(finding, "score", 0) or 0),
        "message": getattr(finding, "message", None),
        "code": getattr(finding, "code", None),
        "dangerous_func": getattr(finding, "dangerous_func", None),
    }


def finalize_single_result(r: Dict[str, Any]) -> Optional[Dict[str, Any]]:
    """处理单个结果"""
    f = r.get("finding") or {}
    analysis = r.get("analysis") or {}
    batch = r.get("batch_analysis") or {}
    final_src = analysis if isinstance(analysis, dict) and analysis.get("verdict") else batch

    verdict = str(final_src.get("verdict") or "").strip().upper() or "UNKNOWN"
    confidence = float(final_src.get("confidence") or 0.0) if final_src else 0.0

    # 过滤硬编码命令注入
    if (
        verdict != "TRUE_POSITIVE"
        and str(f.get("check_id") or "").strip() == "raptor-command-injection"
        and str(f.get("dangerous_func") or "").strip().lower() in {"system", "popen"}
    ):
        texts = flatten_texts(f.get("code")) + flatten_texts(final_src.get("evidence"))
        if any(is_hardcoded_command_call(t) for t in texts):
            return None

    return {
        "path": f.get("path"),
        "line": f.get("line"),
        "check_id": f.get("check_id"),
        "dangerous_func": f.get("dangerous_func"),
        "severity": f.get("severity"),
        "score": f.get("score"),
        "verdict": verdict,
        "confidence": confidence,
        "vulnerability_type": final_src.get("vulnerability_type") if verdict == "TRUE_POSITIVE" else None,
        "why": final_src.get("why"),
        "recommendation": final_src.get("recommendation"),
        "evidence": final_src.get("evidence"),
        "need": final_src.get("need") if isinstance(final_src, dict) else None,
        "failed_requests": analysis.get("failed_requests") if isinstance(analysis, dict) else None,
    }


def finalize_results(triage_results: List[Dict[str, Any]]) -> Tuple[List[Dict[str, Any]], Dict[str, int]]:
    """合并结果处理与统计"""
    finalized: List[Dict[str, Any]] = []
    counts: Dict[str, int] = {}
    
    for r in triage_results:
        f = r.get("finding") or {}
        analysis = r.get("analysis") or {}
        batch = r.get("batch_analysis") or {}
        final_src = analysis if isinstance(analysis, dict) and analysis.get("verdict") else batch

        verdict = str(final_src.get("verdict") or "").strip().upper() or "UNKNOWN"
        confidence = float(final_src.get("confidence") or 0.0) if final_src else 0.0

        # 过滤硬编码命令注入
        if (
            verdict != "TRUE_POSITIVE"
            and str(f.get("check_id") or "").strip() == "raptor-command-injection"
            and str(f.get("dangerous_func") or "").strip().lower() in {"system", "popen"}
        ):
            texts = flatten_texts(f.get("code")) + flatten_texts(final_src.get("evidence"))
            if any(is_hardcoded_command_call(t) for t in texts):
                continue

        item = {
            "path": f.get("path"),
            "line": f.get("line"),
            "check_id": f.get("check_id"),
            "dangerous_func": f.get("dangerous_func"),
            "severity": f.get("severity"),
            "score": f.get("score"),
            "verdict": verdict,
            "confidence": confidence,
            "vulnerability_type": final_src.get("vulnerability_type") if verdict == "TRUE_POSITIVE" else None,
            "why": final_src.get("why"),
            "recommendation": final_src.get("recommendation"),
            "evidence": final_src.get("evidence"),
            "need": final_src.get("need") if isinstance(final_src, dict) else None,
            "failed_requests": analysis.get("failed_requests") if isinstance(analysis, dict) else None,
        }
        finalized.append(item)
        counts[verdict] = counts.get(verdict, 0) + 1

    return finalized, counts
