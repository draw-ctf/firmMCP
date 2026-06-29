"""
扫描工具函数模块
提供Go扫描器和semgrep扫描器相关工具函数
"""

import os
import json
import subprocess
import re
from pathlib import Path
from typing import Any, Dict, List, Optional, Tuple

from ..models.data_models import GoFinding


# 复杂规则列表 — 这些规则使用了 pattern-inside / pattern-not-inside /
# metavariable-regex / metavariable-pattern 等高级语法，Go扫描器无法准确处理，
# 必须由 semgrep 引擎执行。
COMPLEX_RULES = {
    "raptor-double-free",
    "raptor-high-entropy-assignment",
    "raptor-incorrect-order-setuid-setgid-etc",
    "raptor-incorrect-use-of-free",
    "raptor-incorrect-use-of-sizeof",
    "raptor-incorrect-use-of-strncat",
    "raptor-incorrect-use-of-strncpy-memcpy-etc",
    "raptor-insecure-api-scanf-etc",
    "raptor-insecure-api-sprintf-vsprintf",
    "raptor-integer-wraparound",
    "raptor-memory-address-exposure",
    "raptor-mismatched-memory-management-cpp",
    "raptor-mismatched-memory-management",
    "raptor-off-by-one",
    "raptor-overlapping-src-dst",
    "raptor-pointer-subtraction",
    "raptor-putenv-stack-var",
    "raptor-ret-stack-address",
    "raptor-suspicious-assert",
    "raptor-unchecked-ret-malloc-calloc-realloc",
    "raptor-unchecked-ret-scanf-etc",
    "raptor-unchecked-ret-setuid-seteuid",
    "raptor-unsafe-ret-snprintf-vsnprintf",
    "raptor-unsafe-ret-strlcpy-strlcat",
    "raptor-unsafe-strlen",
    "raptor-unterminated-string-strncpy-stpncpy",
    "raptor-use-after-free",
    "raptor-write-into-stack-buffer",
}


def get_repo_root() -> str:
    """获取项目根目录"""
    return str(Path(__file__).parent.parent.parent)


def get_default_go_scanner_exe() -> Optional[str]:
    """获取默认Go扫描器路径"""
    root = Path(get_repo_root())
    candidates = [
        root / "scanners" / "go_scanner" / "svscan",
        root / "scanners" / "go_scanner" / "svscan.exe",
    ]
    for p in candidates:
        if p.exists() and p.is_file():
            return str(p)
    return None


def get_default_rules_dir() -> Optional[str]:
    """获取默认规则目录"""
    root = Path(get_repo_root())
    p = root / "scanners" / "rule"
    if p.exists() and p.is_dir():
        return str(p)
    return None


def compute_vulnerability_priority(f: "GoFinding") -> int:
    """计算漏洞优先级"""
    check_id = str(getattr(f, "check_id", "") or "").strip().lower()
    msg = str(getattr(f, "message", "") or "").strip().lower()
    func = str(getattr(f, "dangerous_func", "") or "").strip().lower()
    code = str(getattr(f, "code", "") or "").strip().lower()
    text = " ".join([check_id, msg, func, code])

    cmd_funcs = {
        "system", "popen", "execl", "execle", "execlp",
        "execv", "execve", "execvp", "posix_spawn",
    }
    printf_funcs = {
        "printf", "vprintf", "fprintf", "vfprintf",
        "sprintf", "vsprintf", "snprintf", "vsnprintf",
        "dprintf", "vdprintf",
    }

    if func in cmd_funcs or any(k in text for k in [
        "command-injection", "system(", "popen(", "execl(", "execle(",
        "execlp(", "execv(", "execve(", "execvp(", "posix_spawn("
    ]):
        return 1000

    if func in printf_funcs or any(k in text for k in ["format-string", "format string", "%n"]):
        p = 900
        if "%n" in text:
            p += 120
        if "%s" in text:
            p += 40
        if func in {"sprintf", "vsprintf"} or "sprintf(" in text or "vsprintf(" in text:
            p += 20
        if '"' in text and "%" in text and "%s" not in text:
            p -= 250
        return p

    if any(k in text for k in ["use-after-free", "double-free"]):
        return 850
    if any(k in text for k in ["write-into-stack-buffer", "overflow", "off-by-one"]):
        return 800
    if any(k in text for k in ["scanf", "sscanf", "fscanf", "unchecked-ret-scanf"]):
        return 750
    if any(k in text for k in ["incorrect-use-of-free", "mismatched-memory-management"]):
        return 700

    return 100


def group_findings_by_path(findings: List[GoFinding]) -> Dict[str, List[GoFinding]]:
    """按文件路径分组findings"""
    from core.utils.common_util import severity_rank
    
    grouped: Dict[str, List[GoFinding]] = {}
    for f in findings:
        grouped.setdefault(f.path, []).append(f)
    for p in list(grouped.keys()):
        grouped[p].sort(
            key=lambda x: (
                -compute_vulnerability_priority(x),
                -int(getattr(x, "score", 0) or 0),
                -severity_rank(x.severity),
                x.line,
                x.check_id,
                x.dangerous_func,
            )
        )
    return grouped


def run_go_scan(
    scanner_path: str,
    target: str,
    rules_dir: Optional[str] = None,
    preset: Optional[str] = None,
    severity: Optional[str] = None,
    exclude: Optional[str] = None,
    min_score: Optional[int] = None,
    workers: Optional[int] = None,
) -> List[GoFinding]:
    """运行Go扫描器"""
    if not os.path.exists(scanner_path):
        raise FileNotFoundError(f"Go扫描器不存在: {scanner_path}")
    if not os.path.exists(target):
        raise FileNotFoundError(f"扫描目标不存在: {target}")

    cmd = [scanner_path, "--json", "--target", target]
    
    params = {
        "--rules": rules_dir,
        "--preset": preset,
        "--severity": severity,
        "--exclude": exclude,
        "--min-score": str(int(min_score)) if min_score is not None else None,
        "--workers": str(int(workers)) if workers and int(workers) > 0 else None
    }
    
    for flag, value in params.items():
        if value:
            cmd.extend([flag, value])

    proc = subprocess.run(cmd, capture_output=True, text=True, encoding="utf-8", errors="replace")
    if proc.returncode != 0:
        stderr = (proc.stderr or "").strip()
        stdout = (proc.stdout or "").strip()
        detail = stderr if stderr else stdout
        raise RuntimeError(f"Go扫描器执行失败(exit={proc.returncode}): {detail[:2000]}")

    raw = json.loads(proc.stdout or "{}")
    results = raw.get("results") or []
    out: List[GoFinding] = []
    call_re = re.compile(r"\b([A-Za-z_][A-Za-z0-9_]*)\s*\(")
    file_cache: Dict[str, Optional[List[str]]] = {}

    def _get_file_lines(p: str) -> Optional[List[str]]:
        if not p:
            return None
        if p in file_cache:
            return file_cache[p]
        from core.utils.common_util import read_text_file
        file_cache[p] = read_text_file(p)
        return file_cache[p]

    for r in results:
        extra = r.get("extra") or {}
        start = r.get("start") or {}
        code = str(extra.get("lines") or "")
        dangerous_func = str(extra.get("dangerous_func") or "")
        try:
            score = int(extra.get("score") or 0)
        except Exception:
            score = 0
        if not dangerous_func and code:
            m = call_re.search(code)
            if m:
                dangerous_func = m.group(1)
        if not dangerous_func:
            p = str(r.get("path") or "")
            ln = int(start.get("line") or 0)
            lines = _get_file_lines(p)
            if lines and 1 <= ln <= len(lines):
                for off in (0, -1, 1, -2, 2):
                    i = ln + off
                    if 1 <= i <= len(lines):
                        m = call_re.search(lines[i - 1])
                        if m:
                            dangerous_func = m.group(1)
                            break
        out.append(
            GoFinding(
                check_id=str(r.get("check_id") or ""),
                path=str(r.get("path") or ""),
                line=int(start.get("line") or 0),
                severity=str(extra.get("severity") or ""),
                message=str(extra.get("message") or ""),
                code=code,
                dangerous_func=dangerous_func,
                score=score,
            )
        )
    return out


def _extract_dangerous_func_from_code(code_line: str) -> str:
    """从代码行中提取危险函数名"""
    call_re = re.compile(r"\b([A-Za-z_][A-Za-z0-9_]*)\s*\(")
    m = call_re.search(code_line or "")
    return m.group(1) if m else ""


def run_semgrep_scan(
    target: str,
    rules_dir: Optional[str] = None,
) -> List[GoFinding]:
    """
    运行 semgrep 扫描复杂规则。

    仅处理 COMPLEX_RULES 中的规则，这些规则需要 AST 级别的模式匹配，
    Go 扫描器无法准确处理。

    Args:
        target: 扫描目标路径
        rules_dir: 规则目录路径

    Returns:
        GoFinding 列表
    """
    if rules_dir is None:
        rules_dir = get_default_rules_dir()
    if not rules_dir or not os.path.isdir(rules_dir):
        raise FileNotFoundError(f"规则目录不存在: {rules_dir}")
    if not os.path.exists(target):
        raise FileNotFoundError(f"扫描目标不存在: {target}")

    # 收集复杂规则文件
    rule_files = []
    for fname in os.listdir(rules_dir):
        if not fname.endswith((".yaml", ".yml")):
            continue
        fpath = os.path.join(rules_dir, fname)
        try:
            with open(fpath, "r", encoding="utf-8") as f:
                import yaml  # noqa: delay import
                data = yaml.safe_load(f)
            for rule in (data or {}).get("rules", []) or []:
                rid = rule.get("id", "")
                if rid in COMPLEX_RULES:
                    rule_files.append(fpath)
                    break
        except Exception:
            continue

    if not rule_files:
        return []

    cmd = ["semgrep", "--json", "--no-git-ignore"]
    for rf in rule_files:
        cmd.extend(["--config", rf])
    cmd.append(target)

    proc = subprocess.run(
        cmd,
        capture_output=True,
        text=True,
        encoding="utf-8",
        errors="replace",
        timeout=300,
    )

    if proc.returncode not in (0, 1):
        stderr = (proc.stderr or "").strip()
        raise RuntimeError(f"semgrep 执行失败(exit={proc.returncode}): {stderr[:2000]}")

    try:
        raw = json.loads(proc.stdout or "{}")
    except json.JSONDecodeError:
        raise RuntimeError("semgrep 输出解析失败")

    results = raw.get("results") or []
    out: List[GoFinding] = []
    file_cache: Dict[str, List[str]] = {}
    call_re = re.compile(r"\b([A-Za-z_][A-Za-z0-9_]*)\s*\(")

    for r in results:
        check_id = str(r.get("check_id") or "")
        # 去掉 semgrep 添加的前缀 "scanners.rule."
        if check_id.startswith("scanners.rule."):
            check_id = check_id[len("scanners.rule."):]

        if check_id not in COMPLEX_RULES:
            continue

        path = str(r.get("path") or "")
        start = r.get("start") or {}
        line_no = int(start.get("line") or 0)
        extra = r.get("extra") or {}
        severity = str(extra.get("severity") or "INFO")
        message = str(extra.get("message") or "")

        # semgrep 免费版 lines 字段为 "requires login"，需自行提取
        code = str(extra.get("lines") or "")
        if not code or code == "requires login":
            if path not in file_cache:
                from core.utils.common_util import read_text_file
                file_cache[path] = read_text_file(path) or []
            lines = file_cache[path]
            if lines and 1 <= line_no <= len(lines):
                code = lines[line_no - 1].rstrip("\r\n")

        dangerous_func = _extract_dangerous_func_from_code(code)

        out.append(
            GoFinding(
                check_id=check_id,
                path=path,
                line=line_no,
                severity=severity,
                message=message,
                code=code,
                dangerous_func=dangerous_func,
                score=0,
            )
        )

    return out


def merge_findings(
    go_findings: List[GoFinding],
    semgrep_findings: List[GoFinding],
) -> List[GoFinding]:
    """
    合并 Go 扫描器和 semgrep 的结果。

    合并策略：
    - 对于 COMPLEX_RULES 中的规则：优先使用 semgrep 结果（更准确）
    - 对于 SIMPLE_RULES 中的规则：使用 Go 扫描器结果
    - 按 (check_id, path, line) 去重
    """
    if not semgrep_findings:
        return go_findings

    # 构建 semgrep 结果的去重键集合
    semgrep_keys: Dict[Tuple[str, str, int], GoFinding] = {}
    for f in semgrep_findings:
        key = (f.check_id, os.path.normpath(f.path).lower(), f.line)
        semgrep_keys[key] = f

    # 过滤 Go 结果：移除被 semgrep 覆盖的复杂规则
    merged: List[GoFinding] = []
    seen_keys: set = set()

    for f in go_findings:
        key = (f.check_id, os.path.normpath(f.path).lower(), f.line)
        if f.check_id in COMPLEX_RULES and key in semgrep_keys:
            # 复杂规则：用 semgrep 结果替换
            continue
        if key not in seen_keys:
            merged.append(f)
            seen_keys.add(key)

    # 追加 semgrep 结果
    for f in semgrep_findings:
        key = (f.check_id, os.path.normpath(f.path).lower(), f.line)
        if key not in seen_keys:
            merged.append(f)
            seen_keys.add(key)

    return merged
