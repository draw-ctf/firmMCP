"""迭代式伪代码分析器"""

import json
import os
import re
from typing import List, Dict, Any, Optional

from ..models.data_models import AnalysisContext, AnalysisResult, FunctionContext, LLMAnalysisResponse
from ..models.enums import ContextRequestType, Verdict
from ..context_builder.dynamic_context_builder import DynamicContextBuilder
from ..guided_questions.guided_question_analyzer import GuidedQuestionAnalyzer
from ..utils.sqlite.sqlite_util import SQLiteUtil


class IterativePseudoAnalyzer:
    """迭代式伪代码分析器 v2.2"""

    _CTX_NAME_TOKEN_RE = re.compile(r"[A-Za-z_][A-Za-z0-9_]*")
    _REF_FILE_RE = re.compile(r"^\[file\]\s+(.+)$")
    _REF_HIT_RE = re.compile(r"^\s*(\d+)\s*\|\>\>\s")

    # Metadata Regex
    _META_CALLERS_RE = re.compile(r"^\s*\*\s*Callers:\s*(.*)$", re.IGNORECASE)
    _META_CALLEES_RE = re.compile(r"^\s*\*\s*Callees:\s*(.*)$", re.IGNORECASE)
    _META_FUNC_NAME_RE = re.compile(r"([a-zA-Z_][a-zA-Z0-9_]*)(?:\s*\(|$)")
    _FUNC_DEF_RE = re.compile(r"^\s*(?:[a-zA-Z0-9_]+\s+)+([a-zA-Z_][a-zA-Z0-9_]*)\s*\([^)]*\)\s*\{")

    @classmethod
    def _extract_metadata_from_code(cls, code: str) -> Dict[str, set]:
        """从代码头部注释解析 Callers 和 Callees"""
        callers = set()
        callees = set()
        
        # 只看前 50 行，避免全扫描
        lines = str(code or "").splitlines()[:50]
        
        for line in lines:
            # Parse Callers
            m_caller = cls._META_CALLERS_RE.match(line)
            if m_caller:
                content = m_caller.group(1).strip()
                if content and "missing" not in content.lower():
                    # 提取形如 0x123(func) 或 func 的名称
                    # Split by comma or space
                    parts = re.split(r"[,;]\s*", content)
                    for part in parts:
                        # Extract name inside parens or standalone
                        # e.g. "0x413264(jhl_httpd_reset_user)" -> "jhl_httpd_reset_user"
                        if "(" in part and ")" in part:
                            inner = part.split("(", 1)[1].split(")", 1)[0]
                            if inner.strip():
                                callers.add(inner.strip())
                        else:
                            # 尝试提取纯函数名
                            m_name = cls._META_FUNC_NAME_RE.search(part)
                            if m_name:
                                callers.add(m_name.group(1))

            # Parse Callees
            m_callee = cls._META_CALLEES_RE.match(line)
            if m_callee:
                content = m_callee.group(1).strip()
                if content:
                    parts = re.split(r"[,;]\s*", content)
                    for part in parts:
                        if "(" in part and ")" in part:
                            inner = part.split("(", 1)[1].split(")", 1)[0]
                            if inner.strip():
                                callees.add(inner.strip())
                        else:
                            m_name = cls._META_FUNC_NAME_RE.search(part)
                            if m_name:
                                callees.add(m_name.group(1))
            
            # [Enhancement] 尝试从函数定义中提取函数名作为隐含的 Valid Caller (针对自身)
            # 虽然这通常不用于 Caller 请求，但有助于识别当前上下文属于哪个函数
            m_def = cls._FUNC_DEF_RE.match(line)
            if m_def:
                # 当前函数定义，理论上不应作为 Caller 请求的目标（除非递归），但为了完整性先不加
                pass

        return {"callers": callers, "callees": callees}

    @classmethod
    def _parse_reference_hits(cls, refs_text: str, limit: int = 6) -> List[Dict[str, Any]]:
        if not refs_text:
            return []
        out: List[Dict[str, Any]] = []
        cur_file = None
        for raw in str(refs_text).splitlines():
            m = cls._REF_FILE_RE.match(raw.strip())
            if m:
                cur_file = m.group(1).strip()
                continue
            m2 = cls._REF_HIT_RE.match(raw)
            if m2 and cur_file:
                try:
                    ln = int(m2.group(1))
                except Exception:
                    continue
                out.append({"file": cur_file, "line": ln})
                if len(out) >= int(limit):
                    break
        seen = set()
        uniq: List[Dict[str, Any]] = []
        for it in out:
            k = (it.get("file"), it.get("line"))
            if k in seen:
                continue
            seen.add(k)
            uniq.append(it)
        return uniq

    @staticmethod
    def _normalize_context_request_name(req_type: str, name: str) -> str:
        s = str(name or "").strip()
        suffix = ""
        if s.endswith("["):
            suffix = "["
            s = s[:-1]
        if "@" in s:
            s = s.split("@", 1)[0]
        m = IterativePseudoAnalyzer._CTX_NAME_TOKEN_RE.search(s)
        if m:
            return m.group(0) + suffix
        return (s + suffix).strip()
    
    def __init__(self, pseudo_dir: str, llm_client, 
                 sqlite_util: Optional[SQLiteUtil] = None,
                 context_csv_path: Optional[str] = None,
                 max_iterations: int = 5,
                 full_context: bool = False,
                 full_context_max_chars: int = 260000):
        self.pseudo_dir = pseudo_dir
        self.llm_client = llm_client
        self.max_iterations = max_iterations
        self.full_context = bool(full_context)
        self.full_context_max_chars = int(full_context_max_chars) if full_context_max_chars is not None else 260000
        
        self.context_builder = DynamicContextBuilder(
            pseudo_dir=pseudo_dir,
            context_csv_path=context_csv_path,
            sqlite_util=sqlite_util
        )
        
        self.sqlite_util = sqlite_util

    def _ctx_max_chars(self, default: int) -> int:
        if self.full_context:
            return max(int(default), 60000)
        return int(default)

    def _cap_snippet(self, text: Optional[str], default_cap: int) -> Optional[str]:
        if text is None:
            return None
        cap = self._ctx_max_chars(default_cap) if self.full_context else int(default_cap)
        s = str(text)
        if cap > 0 and len(s) > cap:
            return s[:cap]
        return s

    @staticmethod
    def _detect_extend_direction(reason: str) -> str:
        s = str(reason or "").strip().lower()
        if not s:
            return ""
        above = any(k in s for k in ["上方", "上面", "向上", "above", "up"])
        below = any(k in s for k in ["下方", "下面", "向下", "below", "down"])
        if above and below:
            return "both"
        if above:
            return "above"
        if below:
            return "below"
        return ""

    _LIBC_FUNCTIONS = {
        "malloc", "calloc", "realloc", "free", "memcpy", "memmove", "memset", "memcmp",
        "strlen", "strnlen", "strcpy", "strncpy", "strcat", "strncat", "strcmp", "strncmp",
        "strchr", "strrchr", "strstr", "strdup", "snprintf", "sprintf", "vsnprintf", "vsprintf",
        "printf", "fprintf", "vprintf", "vfprintf", "puts", "putchar", "fputs", "fputc",
        "scanf", "sscanf", "fscanf", "vscanf", "vfscanf", "atoi", "atol", "strtol", "strtoul",
        "strtoll", "strtoull", "exit", "abort", "qsort", "bsearch", "time", "localtime",
        "gmtime", "mktime"
    }

    @staticmethod
    def _is_likely_library_function(name: str) -> bool:
        n = str(name or "").strip()
        if not n:
            return False
        nl = n.lower()
        if nl.startswith("__") and any(k in nl for k in ["libc", "imp", "plt", "got", "tls", "chk"]):
            return True
        if any(k in nl for k in ["@plt", "@got", "@glibc", "glibc_"]):
            return True
        base = nl.split("@", 1)[0].strip()
        
        if base in IterativePseudoAnalyzer._LIBC_FUNCTIONS:
            return True
        if base.startswith(("str", "mem")) and len(base) <= 12:
            return True
        return False

    def _extend_existing_context(self, req_id: str, direction: str, context: AnalysisContext) -> bool:
        rid = str(req_id or "").strip()
        if not rid or rid not in context.collected_contexts:
            return False

        meta = (context.collected_context_meta or {}).get(rid) or {}
        file_path = str(meta.get("file_path") or "").strip()
        if not file_path:
            return False

        try:
            start_line = int(meta.get("start_line") or 0)
            end_line = int(meta.get("end_line") or 0)
        except Exception:
            start_line = 0
            end_line = 0

        if start_line <= 0 or end_line <= 0 or end_line < start_line:
            return False

        pad = 240 if self.full_context else 140
        parts: List[str] = []
        new_start = start_line
        new_end = end_line

        if direction in {"above", "both"}:
            a = max(1, start_line - pad)
            b = max(1, start_line - 1)
            if b >= a:
                up = self.context_builder.slice_code(file_path, a, b)
                if up:
                    parts.append(f"\n--- EXTEND_ABOVE {file_path}:{a}-{b} ---\n{up}\n")
                    new_start = a

        if direction in {"below", "both"}:
            a = end_line + 1
            b = end_line + pad
            if b >= a:
                down = self.context_builder.slice_code(file_path, a, b)
                if down:
                    parts.append(f"\n--- EXTEND_BELOW {file_path}:{a}-{b} ---\n{down}\n")
                    new_end = b

        if not parts:
            return False

        base = context.collected_contexts.get(rid) or ""
        context.collected_contexts[rid] = (base + "\n" + "".join(parts)).strip()
        context.set_context_meta(rid, file_path=file_path, start_line=new_start, end_line=new_end, kind="extended")
        context.mark_context_for_replay(rid)
        return True
    
    def extract_dangerous_calls(self, code: str, dangerous_functions: List[str]) -> List[Dict[str, Any]]:
        """从代码中提取危险函数调用"""
        calls = []
        lines = code.split('\n')
        prefix_re = re.compile(r"^\s*(\d+)\s*\|\s*(.*)$")
        
        for line_num, line in enumerate(lines, 1):
            source_line_number = line_num
            content_line = line
            m = prefix_re.match(line)
            if m:
                try:
                    source_line_number = int(m.group(1))
                except Exception:
                    source_line_number = line_num
                content_line = m.group(2)
            for func in dangerous_functions:
                if f"{func}(" in content_line or f"{func} (" in content_line:
                    ctx_start = max(0, line_num - 4)
                    ctx_end = min(len(lines), line_num + 3)
                    
                    calls.append({
                        'function': func,
                        'line_number': line_num,
                        'source_line_number': source_line_number,
                        'line_content': content_line.strip(),
                        'raw_line': line.strip(),
                        'context_lines': lines[ctx_start:ctx_end]
                    })
        
        return calls

    @staticmethod
    def _call_priority(call: Dict[str, Any]) -> int:
        func = str(call.get("function") or "").strip().lower()
        line_raw = str(call.get("line_content") or "").strip()
        line = line_raw.lower()

        cmd_funcs = {
            "system",
            "popen",
            "execl",
            "execle",
            "execlp",
            "execv",
            "execve",
            "execvp",
            "posix_spawn",
        }
        printf_funcs = {
            "printf",
            "vprintf",
            "fprintf",
            "vfprintf",
            "sprintf",
            "vsprintf",
            "snprintf",
            "vsnprintf",
            "dprintf",
            "vdprintf",
        }
        copy_funcs = {"strcpy", "strcat", "gets", "memcpy", "memmove"}
        scan_funcs = {"scanf", "sscanf", "fscanf", "vfscanf", "vscanf"}

        def _fmt_has_spec(fmt: str, spec: str) -> bool:
            if not fmt:
                return False
            i = 0
            while i < len(fmt):
                if fmt[i] != "%":
                    i += 1
                    continue
                if i + 1 < len(fmt) and fmt[i + 1] == "%":
                    i += 2
                    continue
                j = i + 1
                while j < len(fmt) and fmt[j] in "#0- +":
                    j += 1
                while j < len(fmt) and fmt[j].isdigit():
                    j += 1
                if j < len(fmt) and fmt[j] == ".":
                    j += 1
                    while j < len(fmt) and (fmt[j].isdigit() or fmt[j] == "*"):
                        j += 1
                while j < len(fmt) and fmt[j] in "hljztL":
                    j += 1
                if j < len(fmt) and fmt[j] == spec:
                    return True
                i = j + 1
            return False

        fmt_lit = None
        if func in printf_funcs:
            arg = IterativePseudoAnalyzer._extract_call_argument(line_raw, func)
            if arg:
                args = IterativePseudoAnalyzer._split_top_level_commas(arg)
                fmt_index_map = {
                    "printf": 0,
                    "vprintf": 0,
                    "dprintf": 1,
                    "vdprintf": 1,
                    "fprintf": 1,
                    "vfprintf": 1,
                    "sprintf": 1,
                    "vsprintf": 1,
                    "snprintf": 2,
                    "vsnprintf": 2,
                }
                idx = fmt_index_map.get(func)
                if idx is not None and idx < len(args):
                    fmt_lit = IterativePseudoAnalyzer._try_parse_c_string_literal(args[idx])

        if func in cmd_funcs or any(x in line for x in [" system(", " popen(", " execl(", " execle(", " execlp(", " execv(", " execve(", " execvp(", " posix_spawn("]):
            return 1000
        if func in printf_funcs or any(x in line for x in ["format-string", "%n", " printf(", " fprintf(", " sprintf(", " snprintf(", " vsprintf(", " vsnprintf("]):
            p = 850
            if fmt_lit is not None:
                if _fmt_has_spec(fmt_lit, "n") or "%n" in fmt_lit:
                    p += 120
                if _fmt_has_spec(fmt_lit, "s"):
                    p += 60
                elif "%" in fmt_lit:
                    p -= 220
            else:
                if "%s" in line:
                    p += 40
                if '"' in line and "%" in line and "%s" not in line:
                    p -= 180
            if func in {"sprintf", "vsprintf"} or " sprintf(" in line or " vsprintf(" in line:
                p += 40
            return p
        if any(x in line for x in ["use-after-free", "double-free", " uaf", " free("]):
            return 880
        if func in copy_funcs or any(x in line for x in [" strcpy(", " strcat(", " gets(", " memcpy(", " memmove(", " overflow", " write-into-stack-buffer", " off-by-one"]):
            return 820
        if func in scan_funcs or any(x in line for x in [" scanf(", " sscanf(", " fscanf("]):
            return 760
        return 100

    @staticmethod
    def _select_target_call(
        dangerous_calls: List[Dict[str, Any]],
        target_line: Optional[int],
    ) -> Dict[str, Any]:
        if not dangerous_calls:
            return {}
        if not target_line or int(target_line) <= 0:
            scored: List[tuple[int, int, Dict[str, Any]]] = []
            for idx, c in enumerate(dangerous_calls):
                scored.append((IterativePseudoAnalyzer._call_priority(c), -idx, c))
            scored.sort(reverse=True)
            return scored[0][2] if scored else dangerous_calls[0]
        tl = int(target_line)

        def _line_of(call: Dict[str, Any]) -> Optional[int]:
            for k in ("source_line_number", "line_number"):
                v = call.get(k)
                if isinstance(v, int) and v > 0:
                    return v
                try:
                    iv = int(v)
                    if iv > 0:
                        return iv
                except Exception:
                    pass
            return None

        exact = [c for c in dangerous_calls if _line_of(c) == tl]
        if exact:
            return exact[0]

        scored: List[tuple[int, int, Dict[str, Any]]] = []
        for idx, c in enumerate(dangerous_calls):
            ln = _line_of(c)
            if ln is None:
                continue
            scored.append((abs(int(ln) - tl), idx, c))
        if scored:
            scored.sort(key=lambda x: (x[0], x[1]))
            return scored[0][2]
        return dangerous_calls[0]

    @staticmethod
    def _extract_call_argument(line: str, func: str) -> Optional[str]:
        if not line or not func:
            return None
        
        # 使用正则找到函数名和左括号的起始位置
        pattern = re.compile(rf"\b{re.escape(func)}\s*\(")
        match = pattern.search(line)
        if not match:
            return None
        
        start_idx = match.end() # 左括号之后的位置
        
        # 扫描匹配对应的右括号（处理嵌套括号）
        balance = 1
        current_idx = start_idx
        
        while current_idx < len(line):
            char = line[current_idx]
            if char == '(':
                balance += 1
            elif char == ')':
                balance -= 1
            
            if balance == 0:
                return line[start_idx:current_idx].strip() or None
            
            current_idx += 1
            
        return None

    @staticmethod
    def _extract_array_access(expr: str) -> Optional[Dict[str, str]]:
        if not expr:
            return None
        m = re.search(r"\b([A-Za-z_]\w*)\s*\[\s*([^\]]+?)\s*\]", expr)
        if not m:
            return None
        return {"array": m.group(1), "index": m.group(2).strip()}

    @staticmethod
    def _find_nearby_conditions(code_lines: List[str], line_number: int, window: int = 12) -> List[str]:
        if not code_lines or line_number <= 0:
            return []
        start = max(0, line_number - 1 - window)
        end = min(len(code_lines), line_number - 1 + window)
        conds: List[str] = []
        for i in range(start, end):
            line = code_lines[i]
            if not line:
                continue
            s = line.strip()
            if s.startswith("if") or " if " in s or s.startswith("while") or s.startswith("for"):
                conds.append(f"{i+1:4d} | {s}")
        return conds

    def _build_auto_evidence_block(self, code: str, target_call: Dict[str, Any], all_calls: Optional[List[Dict[str, Any]]] = None) -> str:
        lines = (code or "").splitlines()
        func = str(target_call.get("function") or "").strip()
        all_calls = all_calls or []
        call_lines = []
        for c in all_calls:
            if str(c.get("function") or "").strip() != func:
                continue
            raw = str(c.get("raw_line") or c.get("line_content") or "").strip()
            if raw:
                call_lines.append(raw)
        call_lines = call_lines[:8]

        chunks: List[str] = []
        chunks.append("\n=== 自动提取的证据（仅供参考，不代表已验证安全） ===")
        src_ln = target_call.get("source_line_number") or target_call.get("line_number")
        line_txt = str(target_call.get("raw_line") or target_call.get("line_content") or "").strip()
        if src_ln and line_txt:
            chunks.append(f"[target_call] line={src_ln} {line_txt}")
        ctx = target_call.get("context_lines")
        if isinstance(ctx, list) and ctx:
            ctx_txt = "\n".join(str(x) for x in ctx if x is not None).strip()
            if ctx_txt:
                chunks.append("[target_context]")
                chunks.append(ctx_txt)
        if call_lines:
            chunks.append(f"[calls_found] {len([c for c in all_calls if str(c.get('function') or '').strip() == func])}")
            chunks.append("[call_lines]")
            chunks.extend(call_lines)

        line_no0 = int(target_call.get("line_number") or 0)
        call_line0 = str(target_call.get("line_content") or "")
        guard_hints = self._build_write_guard_hints(
            code_lines=lines,
            line_no=line_no0,
            call_line=call_line0,
            func=func,
        )
        if guard_hints:
            chunks.append("[write_guard_hints]")
            chunks.extend(guard_hints.splitlines())

        if func.lower() in {"sprintf", "snprintf", "vsprintf", "vsnprintf"}:
            hint = self._build_printf_safety_hint(
                code_lines=lines,
                line_no=line_no0,
                call_line=call_line0,
                func=func,
            )
            if hint:
                chunks.append("[printf_safety_hint]")
                chunks.extend(hint.splitlines())
        return "\n".join(chunks) + "\n"

    @staticmethod
    def _parse_int_literal(text: str) -> Optional[int]:
        if not text:
            return None
        s = str(text).strip()
        try:
            if s.lower().startswith("0x"):
                return int(s, 16)
            return int(s, 10)
        except Exception:
            return None

    @staticmethod
    def _strip_c_casts(expr: str) -> str:
        if not expr:
            return ""
        s = str(expr)
        s = re.sub(r"\(\s*(?:unsigned\s+|signed\s+)?(?:char|int|long|short|void)\s*\*?\s*\)", "", s)
        s = re.sub(r"\(\s*(?:undefined\d*|byte|ushort|uint|ulong)\s*\*?\s*\)", "", s)
        s = s.replace("(", " ").replace(")", " ")
        return " ".join(s.split())

    @classmethod
    def _parse_simple_add(cls, expr: str) -> Optional[Dict[str, str]]:
        s = cls._strip_c_casts(expr)
        if not s:
            return None
        m = re.search(r"\b([A-Za-z_]\w*|param_\d+)\s*\+\s*([A-Za-z_]\w*|param_\d+)\b", s)
        if not m:
            return None
        return {"left": m.group(1), "right": m.group(2)}

    def _best_guard_for_offset(self, conds: List[str], off: str) -> Optional[Dict[str, Any]]:
        if not conds or not off:
            return None
        best: Optional[Dict[str, Any]] = None
        off0 = str(off).strip()
        for c in conds:
            s = str(c)
            pairs = []
            pairs.append(
                re.search(
                    rf"\b{re.escape(off0)}\s*\+\s*(0x[0-9a-fA-F]+|\d+)\s*<=\s*([A-Za-z_]\w*|param_\d+)\b",
                    s,
                )
            )
            pairs.append(
                re.search(
                    rf"\b(0x[0-9a-fA-F]+|\d+)\s*\+\s*{re.escape(off0)}\s*<=\s*([A-Za-z_]\w*|param_\d+)\b",
                    s,
                )
            )
            pairs.append(
                re.search(
                    rf"\b([A-Za-z_]\w*|param_\d+)\s*>=\s*{re.escape(off0)}\s*\+\s*(0x[0-9a-fA-F]+|\d+)\b",
                    s,
                )
            )
            pairs.append(
                re.search(
                    rf"\b([A-Za-z_]\w*|param_\d+)\s*>\s*{re.escape(off0)}\s*\+\s*(0x[0-9a-fA-F]+|\d+)\b",
                    s,
                )
            )
            pairs.append(
                re.search(
                    rf"\b{re.escape(off0)}\s*<\s*([A-Za-z_]\w*|param_\d+)\s*-\s*(0x[0-9a-fA-F]+|\d+)\b",
                    s,
                )
            )
            pairs.append(
                re.search(
                    rf"\b{re.escape(off0)}\s*<=\s*([A-Za-z_]\w*|param_\d+)\s*-\s*(0x[0-9a-fA-F]+|\d+)\b",
                    s,
                )
            )

            for m in pairs:
                if not m:
                    continue
                if len(m.groups()) != 2:
                    continue
                a, b = m.group(1), m.group(2)
                if a and b and (a.lower().startswith("0x") or a.isdigit()):
                    k_txt, lim = a, b
                elif a and b and (b.lower().startswith("0x") or b.isdigit()):
                    lim, k_txt = a, b
                else:
                    continue
                k_n = self._parse_int_literal(k_txt)
                if not isinstance(k_n, int) or k_n <= 0:
                    continue
                cand = {"cond": s.strip(), "limit": str(lim).strip(), "k": int(k_n)}
                if best is None or int(cand["k"]) > int(best["k"]):
                    best = cand
        return best

    def _build_write_guard_hints(
        self,
        code_lines: List[str],
        line_no: int,
        call_line: str,
        func: str,
    ) -> Optional[str]:
        arg = self._extract_call_argument(call_line, func) if func else None
        if not arg:
            return None
        args = self._split_top_level_commas(arg)
        conds = self._find_nearby_conditions(code_lines, line_no, window=30)
        if not conds:
            return None

        candidates: List[Dict[str, Any]] = []

        for idx, raw_arg in enumerate(args[:5]):
            expr = str(raw_arg or "").strip()
            if not expr:
                continue

            add = self._parse_simple_add(expr)
            if add:
                left = add["left"]
                right = add["right"]
                best_l = self._best_guard_for_offset(conds, left)
                best_r = self._best_guard_for_offset(conds, right)
                best = None
                off = None
                base = None
                if best_l and best_r:
                    if int(best_l["k"]) >= int(best_r["k"]):
                        best = best_l
                        off = left
                        base = right
                    else:
                        best = best_r
                        off = right
                        base = left
                elif best_l:
                    best = best_l
                    off = left
                    base = right
                elif best_r:
                    best = best_r
                    off = right
                    base = left
                if best and off and base:
                    candidates.append(
                        {
                            "arg_index": idx,
                            "arg_expr": expr,
                            "base": base,
                            "off": off,
                            "best": best,
                        }
                    )
                continue

            arr = self._extract_array_access(expr)
            if arr:
                base = str(arr.get("array") or "").strip()
                idx_expr = str(arr.get("index") or "").strip()
                idx_var = None
                m = re.search(r"\b([A-Za-z_]\w*|param_\d+)\b", idx_expr)
                if m:
                    idx_var = m.group(1)
                if idx_var:
                    best = self._best_guard_for_offset(conds, idx_var)
                    if best:
                        candidates.append(
                            {
                                "arg_index": idx,
                                "arg_expr": expr,
                                "base": base,
                                "off": idx_var,
                                "best": best,
                            }
                        )

        if not candidates:
            return None

        candidates.sort(key=lambda x: int(x["best"]["k"]), reverse=True)
        top = candidates[:2]

        out: List[str] = []
        for item in top:
            best = item["best"]
            base = str(item["base"])
            off = str(item["off"])
            out.append(f"arg_index={item['arg_index']}")
            out.append(f"arg_expr={item['arg_expr']}")
            out.append(f"base={base}")
            out.append(f"offset={off}")
            out.append(f"guard_condition={best['cond']}")
            out.append(f"guard_limit_var={best['limit']}")
            out.append(f"remaining_at_least={best['k']}")
            try:
                start = max(0, int(line_no) - 1 - 45)
                end = min(len(code_lines), int(line_no) - 1 + 45)
                lim = str(best.get("limit") or "").strip()
                refs: List[str] = []
                for i in range(start, end):
                    s0 = str(code_lines[i]).strip()
                    if not s0:
                        continue
                    if (lim and re.search(rf"\b{re.escape(lim)}\b", s0)) or re.search(rf"\b{re.escape(base)}\b", s0):
                        refs.append(f"{i+1:4d} | {s0}")
                    if len(refs) >= 6:
                        break
                if refs:
                    out.append("nearby_refs=" + " || ".join(refs))
            except Exception:
                pass
            out.append("---")
        if out and out[-1] == "---":
            out = out[:-1]
        return "\n".join(out)

    @staticmethod
    def _split_top_level_commas(text: str) -> List[str]:
        if not text:
            return []
        parts: List[str] = []
        buf: List[str] = []
        depth = 0
        in_str = False
        esc = False
        for ch in text:
            if in_str:
                buf.append(ch)
                if esc:
                    esc = False
                elif ch == "\\":
                    esc = True
                elif ch == '"':
                    in_str = False
                continue
            if ch == '"':
                in_str = True
                buf.append(ch)
                continue
            if ch == "(":
                depth += 1
                buf.append(ch)
                continue
            if ch == ")":
                if depth > 0:
                    depth -= 1
                buf.append(ch)
                continue
            if ch == "," and depth == 0:
                part = "".join(buf).strip()
                if part:
                    parts.append(part)
                buf = []
                continue
            buf.append(ch)
        tail = "".join(buf).strip()
        if tail:
            parts.append(tail)
        return parts

    @staticmethod
    def _try_parse_c_string_literal(text: str) -> Optional[str]:
        if not text:
            return None
        s = text.strip()
        if s.startswith("L\"") and s.endswith("\""):
            s = s[1:]
        if len(s) < 2 or not (s.startswith('"') and s.endswith('"')):
            return None
        body = s[1:-1]
        try:
            return bytes(body, "utf-8").decode("unicode_escape")
        except Exception:
            return body

    @staticmethod
    def _collect_local_array_sizes(code_lines: List[str]) -> Dict[str, int]:
        sizes: Dict[str, int] = {}
        if not code_lines:
            return sizes
        decl_re = re.compile(
            r"\b(?:char|unsigned\s+char|signed\s+char|undefined1|byte|undefined)\s+([A-Za-z_]\w*)\s*\[\s*(\d+)\s*\]"
        )
        for raw in code_lines:
            m = decl_re.search(raw)
            if not m:
                continue
            name = m.group(1)
            try:
                sz = int(m.group(2))
            except Exception:
                continue
            if name and sz > 0 and name not in sizes:
                sizes[name] = sz
        return sizes

    @staticmethod
    def _estimate_printf_max_len(fmt: str, arg_bound_hint: Optional[int] = None) -> Optional[int]:
        if fmt is None:
            return None
        i = 0
        total = 0
        while i < len(fmt):
            ch = fmt[i]
            if ch != "%":
                total += 1
                i += 1
                continue
            if i + 1 < len(fmt) and fmt[i + 1] == "%":
                total += 1
                i += 2
                continue
            j = i + 1
            while j < len(fmt) and fmt[j] in "#0- +":
                j += 1
            while j < len(fmt) and fmt[j].isdigit():
                j += 1
            prec = None
            if j < len(fmt) and fmt[j] == ".":
                j += 1
                if j < len(fmt) and fmt[j].isdigit():
                    k = j
                    while k < len(fmt) and fmt[k].isdigit():
                        k += 1
                    try:
                        prec = int(fmt[j:k])
                    except Exception:
                        prec = None
                    j = k
                else:
                    prec = None
                    while j < len(fmt) and fmt[j] in "*":
                        j += 1
            while j < len(fmt) and fmt[j] in "hljztL":
                j += 1
            if j >= len(fmt):
                return None
            spec = fmt[j]
            if spec in "diuoxX":
                total += int(arg_bound_hint) if isinstance(arg_bound_hint, int) and arg_bound_hint > 0 else 24
            elif spec in "p":
                total += 24
            elif spec in "c":
                total += 1
            elif spec in "s":
                if isinstance(prec, int) and prec >= 0:
                    total += prec
                else:
                    return None
            elif spec in "n":
                return None
            else:
                total += 24
            i = j + 1
        return total

    @staticmethod
    def _extract_small_int_constraint(conds: List[str], var_name: str) -> Optional[int]:
        if not conds or not var_name:
            return None
        for c in conds:
            m = re.search(rf"\b{re.escape(var_name)}\s*<\s*(\d+)\b", c)
            if m:
                try:
                    n = int(m.group(1))
                except Exception:
                    continue
                if n <= 0:
                    continue
                return len(str(n - 1))
            m = re.search(rf"\b{re.escape(var_name)}\s*<=\s*(\d+)\b", c)
            if m:
                try:
                    n = int(m.group(1))
                except Exception:
                    continue
                if n < 0:
                    continue
                return len(str(n))
        return None

    @staticmethod
    def _extract_small_int_constraint_global(code_lines: List[str], var_name: str) -> Optional[int]:
        if not code_lines or not var_name:
            return None
        for raw in code_lines:
            s = str(raw).strip()
            if not s:
                continue
            m = re.search(rf"\b{re.escape(var_name)}\s*<\s*(\d+)\b", s)
            if m:
                try:
                    n = int(m.group(1))
                except Exception:
                    continue
                if n <= 0:
                    continue
                return len(str(n - 1))
            m = re.search(rf"\b{re.escape(var_name)}\s*<=\s*(\d+)\b", s)
            if m:
                try:
                    n = int(m.group(1))
                except Exception:
                    continue
                if n < 0:
                    continue
                return len(str(n))
        return None

    def _build_printf_safety_hint(
        self,
        code_lines: List[str],
        line_no: int,
        call_line: str,
        func: str,
    ) -> Optional[str]:
        arg = self._extract_call_argument(call_line, func) if func else None
        if not arg:
            return None
        args = self._split_top_level_commas(arg)
        if len(args) < 2:
            return None
        dest = args[0].strip()
        fmt_lit = self._try_parse_c_string_literal(args[1])
        if fmt_lit is None:
            return None

        conds = self._find_nearby_conditions(code_lines, line_no, window=18)
        bound_hint = None
        if len(args) == 3:
            v = args[2].strip()
            if re.fullmatch(r"[A-Za-z_]\w*", v):
                bound_hint = self._extract_small_int_constraint(conds, v)

        max_body = self._estimate_printf_max_len(fmt_lit, arg_bound_hint=bound_hint)
        if max_body is None:
            return None

        sizes = self._collect_local_array_sizes(code_lines)
        buf_size = sizes.get(dest)
        if not buf_size:
            return None

        needed = int(max_body) + 1
        ok = needed <= int(buf_size)
        return "\n".join(
            [
                f"dest={dest}",
                f"buf_size={buf_size}",
                f"fmt={args[1].strip()}",
                f"max_len_estimate={max_body} (+1 for NUL => {needed})",
                f"within_bounds={str(ok).lower()}",
            ]
        )

    def _build_printf_safety_summary(self, code_lines: List[str], func: str) -> Optional[str]:
        if not code_lines or not func:
            return None
        sizes = self._collect_local_array_sizes(code_lines)
        if not sizes:
            return None

        within = 0
        total_checked = 0
        unknown = 0

        for raw in code_lines:
            line = str(raw)
            if f"{func}(" not in line and f"{func} (" not in line:
                continue
            arg = self._extract_call_argument(line, func)
            if not arg:
                unknown += 1
                continue
            args = self._split_top_level_commas(arg)
            if len(args) < 2:
                unknown += 1
                continue
            dest = args[0].strip()
            buf_size = sizes.get(dest)
            if not buf_size:
                unknown += 1
                continue
            fmt_lit = self._try_parse_c_string_literal(args[1])
            if fmt_lit is None:
                unknown += 1
                continue
            bound_hint = None
            if len(args) >= 3:
                v = args[2].strip()
                if re.fullmatch(r"[A-Za-z_]\w*", v):
                    bound_hint = self._extract_small_int_constraint_global(code_lines, v)
            max_body = self._estimate_printf_max_len(fmt_lit, arg_bound_hint=bound_hint)
            if max_body is None:
                unknown += 1
                continue
            total_checked += 1
            if int(max_body) + 1 <= int(buf_size):
                within += 1

        if total_checked <= 0:
            return None
        all_within = within == total_checked and unknown == 0
        return "\n".join(
            [
                f"checked_calls={total_checked}",
                f"within_bounds_calls={within}",
                f"unknown_calls={unknown}",
                f"all_within_bounds={str(all_within).lower()}",
            ]
        )

    def _auto_context_requests_for_call(
        self,
        code: str,
        target_call: Dict[str, Any],
        context: AnalysisContext,
        llm_result: Dict[str, Any],
    ) -> List[Dict[str, Any]]:
        call_line = str(target_call.get("line_content") or "").strip()
        func = str(target_call.get("function") or "").strip()
        arg = self._extract_call_argument(call_line, func) if func else None
        requests: List[Dict[str, Any]] = []

        if func.lower() in {"sprintf", "vsprintf", "snprintf", "vsnprintf"}:
            target_fn = ""
            try:
                target_fn = str((context.target_function.name if context.target_function else "") or "").strip()
            except Exception:
                target_fn = ""
            if not target_fn:
                target_fn = str(llm_result.get("function_name") or "").strip()
            if not target_fn:
                target_fn = ""
            if target_fn:
                rid = f"caller:{self._normalize_context_request_name('caller', target_fn)}"
                
                # Check if we already know callers are missing
                meta = (context.collected_context_meta or {}).get(rid) or {}
                if meta.get("kind") == "missing_callers_stub":
                    # Skip if we already know there are no callers
                    pass
                elif rid in context.collected_contexts:
                    requests.append(
                        {
                            "type": "caller",
                            "name": target_fn,
                            "reason": "需要向上与向下扩展调用者上下文，定位目标缓冲区来源/分配大小，以及param_2/param_3含义",
                        }
                    )
                else:
                    requests.append(
                        {
                            "type": "caller",
                            "name": target_fn,
                            "reason": "需要查看调用此函数的上下文，以确定目标缓冲区来源/大小，以及param_2/param_3含义",
                        }
                    )

        if func == "free" and arg:
            arr = self._extract_array_access(arg)
            if arr:
                array_name = arr["array"]
                req_id = f"global_var:{DynamicContextBuilder.normalize_function_name(array_name)}"
                if req_id not in context.collected_contexts and req_id not in context.failed_requests:
                    requests.append(
                        {
                            "type": "global_var",
                            "name": array_name,
                            "reason": "free参数来自数组索引，需要确认数组大小/边界，并评估释放后是否存在UAF/Double Free风险",
                        }
                    )
                idx_refs_id = f"global_var:{DynamicContextBuilder.normalize_function_name(array_name + '[')}"
                if idx_refs_id not in context.collected_contexts and idx_refs_id not in context.failed_requests:
                    requests.append(
                        {
                            "type": "global_var",
                            "name": array_name + "[",
                            "reason": "需要查看该全局数组元素在其他位置的使用/再次free证据，以判断UAF或Double Free是否成立",
                        }
                    )

        return requests
    
    def process_context_requests(self, requests: List[Dict[str, Any]], 
                                  context: AnalysisContext) -> bool:
        """
        处理上下文扩展请求
        Returns: 是否有任何请求成功
        """
        any_success = False
        
        for req in requests:
            req_type = req.get('type', 'callee')
            name = req.get('name', '')
            address_str = str(req.get('address') or "").strip()
            reason = req.get('reason', '')
            
            if not name and not address_str:
                continue

            if req_type == "buffer_decl":
                continue
            
            # 标准化函数名（去掉@地址）
            normalized_name = self._normalize_context_request_name(req_type, name)
            
            # 生成请求标识符（使用标准化名称）
            req_id = f"{req_type}:{normalized_name}"

            if req_id in context.collected_contexts:
                # 显式检查 missing_callers_stub，避免尝试扩展或混淆
                meta = (context.collected_context_meta or {}).get(req_id) or {}
                if meta.get("kind") == "missing_callers_stub":
                    print(f"  [SKIP] [Missing Callers] 已确认无调用者，忽略重复请求: {normalized_name}")
                    context.mark_context_for_replay(req_id)
                    continue

                print(f"  [SKIP] 已有上下文，跳过请求: [{req_type}] {normalized_name}")
                direction = self._detect_extend_direction(reason)
                if direction:
                    ok = self._extend_existing_context(req_id, direction, context)
                    if ok:
                        print(f"    [OK] 已按 {direction} 扩展已有上下文: {req_id}")
                context.mark_context_for_replay(req_id)
                any_success = True
                continue
            
            # [NEW] 校验是否在白名单中
            # 对于 caller 请求：必须在 context.valid_callers 中，或者是已知上下文的 caller
            # 对于 callee 请求：必须在 context.valid_callees 中
            if req_type == "caller":
                # 禁止请求 Target 自身
                target_name = ""
                if context.target_function:
                    target_name = str(context.target_function.name or "").strip()
                elif context.analyzed_functions:
                     # 尝试从 analyzed_functions[0]（通常是文件名）或 initial context 提取
                     target_name = str(os.path.basename(context.analyzed_functions[0])).split(".")[0]
                
                if target_name and normalized_name == target_name:
                    print(f"  [REFUSED] Cannot request caller for target function '{normalized_name}' itself. Please request specific callers from 'Callers' list.")
                    context.failed_requests.add(req_id)
                    context.collected_context_meta[req_id] = {
                        "kind": "refused_caller",
                        "reason": f"Requesting caller for target '{normalized_name}' is not allowed. Please request specific callers from the 'Callers' list."
                    }
                    continue

                # 允许请求已获取的上下文函数的 Caller (即 Caller 的 Caller)
                # 但这里我们只在获取到新代码时更新 valid_callers，所以只需检查 valid_callers
                if normalized_name not in context.valid_callers:
                     if context.valid_callers:
                        print(f"  [REFUSED] Caller '{normalized_name}' not in valid list.")
                        # 记录到 failed_requests 以便生成提示
                        context.failed_requests.add(req_id)
                        # 在 context 中记录具体的拒绝原因供 Prompt 使用
                        context.collected_context_meta[req_id] = {
                            "kind": "refused_caller", 
                            "reason": f"Caller '{normalized_name}' is NOT in the valid callers list. It is treated as an External Entry Point or Library Function and CANNOT be expanded."
                        }
                        continue
                     else:
                        # 如果 valid_callers 为空，说明没有任何元数据。
                        # 根据新策略，严格执行，不放行。因为如果为空，LLM 应该无法知道有哪些 Caller。
                        # 除非是 Target 是入口且无注释。
                        print(f"  [REFUSED] Valid callers list is empty. No known callers to request.")
                        context.failed_requests.add(req_id)
                        context.collected_context_meta[req_id] = {
                            "kind": "refused_caller",
                            "reason": "Valid callers list is empty. This function is treated as a Top-Level Entry Point (No known callers)."
                        }
                        continue
            elif req_type == "callee":
                is_valid = False
                
                # 检查是否在白名单中
                if normalized_name in context.valid_callees:
                    is_valid = True
                else:
                    if not context.valid_callees and not context.valid_callers:
                        print(f"  [REFUSED] No metadata available (Callers/Callees list empty). Cannot verify '{normalized_name}'.")
                    else:
                        print(f"  [REFUSED] Callee '{normalized_name}' is NOT in the valid callees list.")
                
                if not is_valid:
                    context.failed_requests.add(req_id)
                    reason_msg = f"Callee '{normalized_name}' is NOT in the valid callees list."
                    if not context.valid_callees:
                         reason_msg = "Valid callees list is empty (no metadata found). Cannot verify request."
                    
                    context.collected_context_meta[req_id] = {
                        "kind": "refused_callee",
                        "reason": f"{reason_msg} It is treated as a Library/External Function and CANNOT be expanded."
                    }
                    continue

            # 检查是否已经失败过
            if req_id in context.failed_requests:
                print(f"  [SKIP] 跳过已失败的请求: [{req_type}] {normalized_name}")
                continue
            
            # 记录尝试次数
            context.attempted_requests[req_id] = context.attempted_requests.get(req_id, 0) + 1
            
            # 如果同一请求尝试超过2次，标记为失败
            if context.attempted_requests[req_id] > 2:
                print(f"  [WARN] 请求尝试次数过多，标记为失败: [{req_type}] {normalized_name}")
                context.failed_requests.add(req_id)
                continue
            
            print(f"  -> 处理请求: [{req_type}] {normalized_name} (第{context.attempted_requests[req_id]}次尝试)")
            if name != normalized_name:
                print(f"    原始名称: {name}")
            if address_str:
                print(f"    指定地址: {address_str}")
            print(f"    原因: {reason}")
            
            collected_code = None
            meta_file = None
            meta_start = None
            meta_end = None
            meta_kind = None

            # 0. 优先尝试直接使用地址查找 (适用于所有类型，但 caller 除外)
            # 原因: caller 请求中的 address 是被调用者(callee)的地址。
            # 如果直接用此地址查找，会返回 callee 自身的代码，而不是 caller 的代码。
            # 因此 caller 请求必须跳过此步骤，交给后续的 get_callers 逻辑处理。
            if address_str and req_type != 'caller':
                try:
                    addr_val = self.context_builder.try_parse_address(address_str)
                    if addr_val is not None:
                        fpath = self.context_builder.find_file_by_address_fuzzy(int(addr_val))
                        if fpath and os.path.exists(fpath):
                            try:
                                with open(fpath, 'r', encoding='utf-8', errors='ignore') as f:
                                    full_text = f.read()
                                    # 大幅提升上下文长度
                                    collected_code = self._cap_snippet(full_text, 15000)
                                    meta_file = fpath
                                    meta_kind = "address_match"
                                    print(f"    [OK] 通过地址 {address_str} 找到文件: {os.path.basename(fpath)}")
                            except Exception:
                                pass
                except Exception:
                    pass
            
            if collected_code:
                # 如果通过地址直接找到了，直接保存
                pass
            
            elif req_type == 'caller':
                # 禁止请求 Target 自身
                target_name = ""
                if context.target_function:
                    target_name = str(context.target_function.name or "").strip()
                elif context.analyzed_functions:
                    target_name = str(os.path.basename(context.analyzed_functions[0])).split(".")[0]
                
                if target_name and normalized_name == target_name:
                    print(f"  [REFUSED] Cannot request caller for target function '{normalized_name}' itself. Please request specific callers from 'Callers' list.")
                    context.failed_requests.add(req_id)
                    context.collected_context_meta[req_id] = {
                        "kind": "refused_caller",
                        "reason": f"Requesting caller for target '{normalized_name}' is not allowed. Please request specific callers from the 'Callers' list."
                    }
                    continue

                addr_val = None
                if address_str:
                    addr_val = self.context_builder.try_parse_address(address_str)

                callers = self.context_builder.get_callers(name, address=addr_val) or self.context_builder.get_callers(normalized_name, address=addr_val)
                if callers:
                    focus_terms = [t for t in [name, normalized_name] if t]
                    seen = set()
                    focus_terms = [t for t in focus_terms if not (t in seen or seen.add(t))]

                    caller_codes = []
                    for caller in callers[:5]:
                        caller_name = caller.get('caller_name', caller.get('name', ''))
                        caller_start = caller.get('caller_start') or caller.get('start')
                        
                        code = None
                        
                        # 1. 优先尝试通过地址查找文件 (针对 sub_XXXX / FUN_XXXX)
                        if caller_start:
                            try:
                                addr_val = self.context_builder.try_parse_address(str(caller_start))
                                fpath = (
                                    self.context_builder.find_file_by_address_fuzzy(int(addr_val))
                                    if addr_val is not None
                                    else None
                                )
                                if fpath:
                                    if os.path.exists(fpath):
                                        try:
                                            with open(fpath, 'r', encoding='utf-8', errors='ignore') as f:
                                                full_text = f.read()
                                                code = self._cap_snippet(full_text, 3000)
                                        except:
                                            pass
                            except:
                                pass

                        # 2. 如果地址没找到，尝试通过名称查找
                        if not code and caller_name:
                            func_ctx = self.context_builder.get_function_context(caller_name)
                            if func_ctx and func_ctx.start_line > 0:
                                code = self.context_builder.slice_relevant_code(
                                    func_ctx.file_path,
                                    func_ctx.start_line,
                                    func_ctx.end_line,
                                    focus_terms=focus_terms,
                                    context_lines=40,
                                    max_hits=12,
                                    max_lines=600,
                                    max_chars=self._ctx_max_chars(20000),
                                )
                                if code and not meta_file:
                                    # [NEW] 提取新代码中的 Callers/Callees 并更新白名单
                                    new_meta = self._extract_metadata_from_code(code)
                                    context.valid_callers.update(new_meta["callers"])
                                    context.valid_callees.update(new_meta["callees"])
                                    # [Fix] 同时把当前找到的 Caller 自身加入白名单，因为它也是调用链上的一环
                                    context.valid_callers.add(caller_name)
                                    print(f"    [Update] Added caller '{caller_name}' and its {len(new_meta['callers'])} upstream callers to whitelist")

                                    meta_file = func_ctx.file_path
                                    meta_start = func_ctx.start_line
                                    meta_end = func_ctx.end_line
                                    meta_kind = "caller_slice"
                            else:
                                code = self.context_builder.read_full_file(caller_name)
                                if code:
                                    code = self._cap_snippet(code, 15000)
                        
                        if code:
                            # [NEW] 提取新代码中的 Callers/Callees 并更新白名单
                            new_meta = self._extract_metadata_from_code(code)
                            context.valid_callers.update(new_meta["callers"])
                            context.valid_callees.update(new_meta["callees"])
                            context.valid_callers.add(caller_name)
                            print(f"    [Update] Added caller '{caller_name}' and its {len(new_meta['callers'])} upstream callers to whitelist")
                            caller_codes.append(f"[Caller] {caller_name}\n{code}")
                    
                    if caller_codes:
                        collected_code = "\n\n".join(caller_codes)
                        context.call_chain.insert(0, f"callers_of_{normalized_name}")
                        meta_kind = "caller_sources"
                if not collected_code:
                    sym = f"{normalized_name}("
                    refs = self.context_builder.search_references(
                        sym,
                        max_files=15,
                        max_hits_per_file=6,
                        context_lines=12,
                        max_chars=self._ctx_max_chars(15000),
                    )
                    if refs:
                        hits = self._parse_reference_hits(refs, limit=6)
                        pieces: List[str] = []
                        for h in hits[:3]:
                            fp = h.get("file")
                            ln = h.get("line")
                            if not fp or not ln:
                                continue
                            scoped = self.context_builder.slice_enclosing_function(
                                fp,
                                int(ln),
                                focus_terms=[sym],
                                context_lines=60,
                                max_hits=12,
                                max_lines=600,
                                max_chars=self._ctx_max_chars(24000),
                            )
                            if scoped:
                                pieces.append(f"[Caller Enclosing] {fp}:{ln}\n{scoped}")
                        if pieces:
                            collected_code = f"[Caller From CallSites] {sym}\n" + "\n\n".join(pieces)
                            meta_kind = "caller_from_callsites"
                        else:
                            collected_code = f"[Caller CallSites] {sym}\n{refs}"
                            meta_kind = "caller_callsites"
                
                # 3. 如果没找到直接调用（带括号），尝试查找函数指针引用（不带括号）
                #    这对于 Web 接口注册、回调函数注册等场景非常关键
                if not collected_code:
                    sym_ptr = normalized_name
                    refs_ptr = self.context_builder.search_references(
                        sym_ptr,
                        max_files=15,
                        max_hits_per_file=6,
                        context_lines=12,
                        max_chars=self._ctx_max_chars(15000),
                    )
                    if refs_ptr:
                        collected_code = f"[Potential Callback/Pointer Reference] {sym_ptr}\n{refs_ptr}"
                        meta_kind = "caller_pointer_ref"

                if not collected_code:
                    collected_code = f"[Missing Callers] {normalized_name}\n(no caller source available to expand)"
                    meta_kind = "missing_callers_stub"
            
            elif req_type == 'callee':
                # 直接使用函数名模糊匹配在伪代码目录搜索
                # 这里的 normalized_name 即为被调用的函数名
                func_ctx = self.context_builder.get_function_context(normalized_name)
                code = None
                if func_ctx and func_ctx.start_line > 0 and func_ctx.end_line >= func_ctx.start_line:
                    code = self.context_builder.slice_relevant_code(
                        func_ctx.file_path,
                        func_ctx.start_line,
                        func_ctx.end_line,
                        focus_terms=[normalized_name],
                        context_lines=24,
                        max_hits=6,
                        max_lines=520,
                        max_chars=self._ctx_max_chars(24000),
                    )
                    if code:
                        # [NEW] 提取新代码中的 Callers/Callees 并更新白名单
                        new_meta = self._extract_metadata_from_code(code)
                        context.valid_callers.update(new_meta["callers"])
                        context.valid_callees.update(new_meta["callees"])
                        print(f"    [Update] Added {len(new_meta['callers'])} callers, {len(new_meta['callees'])} callees from {normalized_name}")

                        collected_code = f"[Callee] {normalized_name}\n{code}"
                        meta_file = func_ctx.file_path
                        meta_start = func_ctx.start_line
                        meta_end = func_ctx.end_line
                        meta_kind = "callee_slice"

                if not collected_code:
                    code = self.context_builder.read_full_file(normalized_name)
                if code:
                    cap = self._cap_snippet(code, 15000)
                    collected_code = f"[Callee] {normalized_name}\n{cap}"
                    meta_kind = "callee_source"
                
                if not collected_code:
                    sym = normalized_name or name
                    if self._is_likely_library_function(sym):
                        collected_code = f"[Library Function] {sym}\n(non-expandable)"
                        meta_kind = "library_stub"
                    else:
                        collected_code = f"[Missing Function] {sym}\n(no source found in pseudo_dir)"
                        meta_kind = "missing_stub"
            
            elif req_type == 'global_var':
                # 1. 如果是全局变量，优先尝试直接读取同名文件（模糊匹配）
                code = self.context_builder.read_full_file(normalized_name)
                if code:
                    cap = self._cap_snippet(code, 15000)
                    collected_code = f"// Global var export (fuzzy file match): {normalized_name}\n{cap}"
                    meta_kind = "global_var_file"
                
                # 2. 引用搜索 (大幅提升上下文)
                if not collected_code:
                    if '[' in normalized_name:
                        refs = self.context_builder.search_references(
                            normalized_name,
                            max_files=20,
                            max_hits_per_file=8,
                            context_lines=12,
                            max_chars=self._ctx_max_chars(15000),
                        )
                    else:
                        refs = self.context_builder.search_references(
                            normalized_name,
                            max_files=15,
                            max_hits_per_file=6,
                            context_lines=12,
                            max_chars=self._ctx_max_chars(15000),
                        )
                    if refs:
                        collected_code = f"// References: {normalized_name}\n{refs}"
                
                # 3. 头文件搜索
                if not collected_code:
                    for ext in ['.h', '.hpp', '_defs.h']:
                        code = self.context_builder.read_full_file(normalized_name + ext)
                        if code:
                            collected_code = f"// Definition search: {normalized_name}\n{code[:3000]}"
                            break
            
            
            # 保存或标记失败
            if collected_code:
                context.collected_contexts[req_id] = collected_code
                context.analyzed_functions.append(normalized_name)
                context.consecutive_failures = 0
                context.set_context_meta(
                    req_id,
                    file_path=meta_file,
                    start_line=meta_start,
                    end_line=meta_end,
                    kind=meta_kind,
                )
                context.mark_context_for_replay(req_id)
                any_success = True
                print(f"    [OK] 已收集 {len(collected_code)} 字符")
            else:
                context.failed_requests.add(req_id)
                context.consecutive_failures += 1
                print(f"    [FAIL] 未找到相关代码 (已标记为失败)")
        
        return any_success
    
    def analyze(self, filename: str, dangerous_functions: List[str],
                target_line: Optional[int] = None) -> Dict[str, Any]:
        """执行迭代式分析"""
        print(f"\n{'='*60}")
        print(f"迭代式安全分析 v2.2 (SQLite集成)")
        print(f"{'='*60}")
        print(f"目标文件: {filename}")
        print(f"危险函数: {', '.join(dangerous_functions)}")
        print(f"最大迭代: {self.max_iterations}")
        
        context = AnalysisContext(max_iterations=self.max_iterations)
        
        print(f"\n[步骤1] 定位目标代码...")
        
        initial_code = None
        function_name = filename
        
        initial_code = self.context_builder.read_full_file(filename)
        if initial_code:
            print(f"  [OK] 读取完整文件: {filename}")
        else:
            return {"error": f"无法读取文件: {filename}"}

        if target_line:
            func_ctx = self.context_builder.locate_function_by_line(filename, target_line)      # 定位目标函数
            if func_ctx:
                function_name = func_ctx.name
                context.target_function = func_ctx
                print(f"  [OK] 定位到函数: {function_name} (行 {func_ctx.start_line}-{func_ctx.end_line})")
        
        dangerous_calls = self.extract_dangerous_calls(initial_code, dangerous_functions)       # 提取危险函数调用
        if not dangerous_calls:
            return {
                "filename": filename,
                "verdict": "FALSE_POSITIVE",
                "confidence": 1.0,
                "why": "未发现目标危险函数调用",
                "iterations": 0
            }
        current_result = None
        target_call = self._select_target_call(dangerous_calls, target_line)       # 选择目标调用点
        if target_call and target_line:
            dangerous_calls = [target_call]
        print(f"  发现 {len(dangerous_calls)} 处危险函数调用")

        focus_code = initial_code

        context.collected_contexts[f"initial:{filename}"] = focus_code              
        try:
            context.set_context_meta(
                f"initial:{filename}",
                file_path=filename,
                start_line=1,
                end_line=len(str(focus_code or "").splitlines()),
                kind="initial_full_file",
            )
        except Exception:
            pass
        context.analyzed_functions.append(filename)

        if target_call:
            tl = target_call.get("source_line_number") or target_call.get("line_number")
            txt = str(target_call.get("line_content") or "").strip()
            if tl and txt:
                print(f"  [OK] 选择目标调用点: line {tl} {txt}")

        # [NEW] 初始化有效调用者/被调用者白名单
        if initial_code:
            meta = self._extract_metadata_from_code(initial_code)
            context.valid_callers.update(meta["callers"])
            context.valid_callees.update(meta["callees"])
            print(f"  [Init] Valid Callers: {len(context.valid_callers)}, Valid Callees: {len(context.valid_callees)}")
        
        for iteration in range(1, self.max_iterations + 1):
            context.iteration = iteration
            print(f"\n{'='*40}")
            print(f"迭代 {iteration}/{self.max_iterations}")
            print(f"{'='*40}")
            
            # 检查连续失败次数
            if context.consecutive_failures >= 3:
                print(f"  [WARN] 连续{context.consecutive_failures}次请求失败，强制基于现有信息判定")
                force_decision_note = (
                    "\n\n系统提示: 已尝试多次获取额外上下文但均失败，必须基于现有代码做出最终判定。\n"
                    "规则:\n"
                    "1) 严禁猜测可控性/调用链/过滤逻辑；必须逐字引用证据。\n"
                    "2) 只有在能逐字引用“外部输入 -> 关键参数 -> 危险调用”的明确传播证据时，才允许 TRUE_POSITIVE。\n"
                    "3) 若无法证明外部可控性或缺少关键约束证据，请输出 NEED_MORE_CONTEXT，need 置空，confidence 不得超过 0.4。\n"
                )
            else:
                force_decision_note = ""
            
            # 动态生成 Missing Callers 提示
            missing_callers_note = ""
            if context.collected_context_meta:
                missing_funcs = []
                refused_reqs = []  # [NEW] 收集被白名单拒绝的请求
                
                for rid, meta in context.collected_context_meta.items():
                    if meta.get("kind") == "missing_callers_stub" and str(rid).startswith("caller:"):
                        func_name = str(rid).split(":", 1)[1]
                        missing_funcs.append(func_name)
                    # [NEW] 收集被拒绝的请求信息
                    if meta.get("kind") in ("refused_caller", "refused_callee"):
                        refused_reqs.append(meta.get("reason", ""))
                
                notes = []
                if missing_funcs:
                    missing_str = ", ".join(f"`{f}`" for f in missing_funcs)
                    notes.append(
                        f"\n[System Hint] The following functions are CONFIRMED to be Top-Level Entries (NO callers found): {missing_str}.\n"
                        "DO NOT request callers for them again. Treat them as external entry points (potentially controllable)."
                    )
                
                if refused_reqs:
                    uniq_refusals = list(set(refused_reqs))
                    notes.append(
                        "\n[System Error] The following requests were REFUSED. These functions are NOT in the valid Callers/Callees whitelist and are strictly treated as Library/External Functions (Black Box). You CANNOT request their source code:\n" + 
                        "\n".join(f"- {r}" for r in uniq_refusals)
                    )
                
                if notes:
                    missing_callers_note = "\n".join(notes)

            additional_context = context.get_collected_context_text_with_limit(
                per_item_max_len=12000,
                max_total_len=self.full_context_max_chars,
                full=self.full_context,
            )
            additional_context += context.get_recent_context_text(clear=False)
            if context.history_qa:
                additional_context += "\n" + context.get_history_text()

            failed_context = context.get_failed_requests_text() + force_decision_note + missing_callers_note

            additional_context += self._build_auto_evidence_block(initial_code, target_call, all_calls=[target_call])

            context_inventory = context.get_context_inventory_text(max_items=90)
            prev_summary = ""
            if context.history_qa:
                prev_summary = str((context.history_qa[-1] or {}).get("answer") or "").strip()

            if iteration <= 1:
                prompt = GuidedQuestionAnalyzer.build_audit_prompt(
                    function_name=function_name,
                    dangerous_func=target_call["function"],
                    code_context=focus_code,
                    additional_context=additional_context,
                    failed_context=failed_context,
                )
            else:
                prompt = GuidedQuestionAnalyzer.build_iteration_prompt(
                    function_name=function_name,
                    dangerous_func=target_call["function"],
                    code_context=focus_code,
                    additional_context=additional_context,
                    failed_context=failed_context,
                    context_inventory=context_inventory,
                    iteration=iteration,
                    previous_summary=prev_summary,
                )
            
            print("  调用LLM进行Guided Questions分析...")
            messages = [
                {"role": "system", "content": GuidedQuestionAnalyzer.system_message()},
                {"role": "user", "content": prompt}
            ]
            
            try:
                # 使用 Pydantic 模型进行结构化输出
                analysis_response = self.llm_client.chat_model(messages, LLMAnalysisResponse)
                current_result = analysis_response.model_dump()
            except Exception as e:
                print(f"  [FAIL] LLM 调用或解析失败: {e}")
                context.add_qa_record(
                    question=f"分析 {target_call['function']} 在 {function_name} 中的使用",
                    answer=f"LLM分析失败: {e}",
                    iteration=iteration,
                    prompt=prompt,
                    llm_result={"error": str(e)},
                    need=None,
                )
                continue

            context.recent_context_ids.clear()
            
            # 从模型中获取字段，确保类型安全
            verdict = analysis_response.verdict
            if hasattr(verdict, "value"):
                verdict = verdict.value
            verdict = str(verdict).strip().upper()
            
            confidence = analysis_response.confidence
            why = analysis_response.why
            need_list_for_record = current_result.get("need")

            vulnerability_type = analysis_response.vulnerability_type
            vulnerability_path = analysis_response.vulnerability_path

            # 如果判定为 TRUE_POSITIVE 且没有路径，尝试从 evidence 构造（保底逻辑）
            if verdict == "TRUE_POSITIVE" and not vulnerability_path:
                reachability = analysis_response.evidence.get("reachability", [])
                if reachability:
                    vulnerability_path = reachability

            func0 = str(target_call.get("function") or "").strip().lower()
            if func0 == "sprintf" and isinstance(current_result, dict):
                summary0 = self._build_printf_safety_summary((initial_code or "").splitlines(), "sprintf")
                if summary0 and "all_within_bounds=true" in summary0.replace(" ", "").lower():
                    vt = str(current_result.get("vulnerability_type") or "").strip().lower()
                    if str(verdict).strip().upper() == "TRUE_POSITIVE" and (not vt or vt == "buffer_overflow"):
                        verdict = "FALSE_POSITIVE"
                        current_result["verdict"] = verdict
                        current_result["vulnerability_type"] = None
                        try:
                            confidence = min(float(confidence or 0.0), 0.35)
                        except Exception:
                            confidence = 0.35
                        current_result["confidence"] = confidence
                        why = "sprintf的format为常量且目标缓冲区大小可确定，估算所有调用点的最坏写入长度未超过边界，因此按溢出角度应判FALSE_POSITIVE。"
                        current_result["why"] = why

            if isinstance(current_result, dict):
                verdict = current_result.get("verdict", verdict)
                if hasattr(verdict, "value"):
                    verdict = verdict.value
                verdict = str(verdict or "").strip().upper()
                
                confidence = current_result.get("confidence", confidence)
                why = current_result.get("why", why)

            forced_mode = bool(context.consecutive_failures >= 3)
            if forced_mode and isinstance(current_result, dict):
                reach = (current_result.get("evidence") or {}).get("reachability")
                if not isinstance(reach, list):
                    reach = []
                reach_text = "\n".join([str(x or "") for x in reach]).lower()
                has_external_source_hint = any(
                    k in reach_text
                    for k in [
                        "httpd_get_parm",
                        "cgi",
                        "query",
                        "argv",
                        "getenv",
                        "recv",
                        "read(",
                        "fgets",
                        "scanf",
                        "socket",
                        "url",
                        "header",
                        "cookie",
                    ]
                )
                v0 = str(verdict or "").strip().upper()
                if v0 == "TRUE_POSITIVE" and not has_external_source_hint:
                    verdict = "NEED_MORE_CONTEXT"
                    current_result["verdict"] = verdict
                    current_result["need"] = []
                    try:
                        confidence = min(float(confidence or 0.0), 0.4)
                    except Exception:
                        confidence = 0.4
                    current_result["confidence"] = confidence
                    why = (
                        (str(why or "") + " ").strip()
                        + "强制判定模式下缺少可逐字引用的外部可控性传播证据，不能直接判TRUE。"
                    ).strip()
                    current_result["why"] = why
                else:
                    try:
                        confidence = min(float(confidence or 0.0), 0.4 if v0 == "NEED_MORE_CONTEXT" else 0.6)
                    except Exception:
                        confidence = 0.4 if v0 == "NEED_MORE_CONTEXT" else 0.6
                    current_result["confidence"] = confidence
                    current_result["verdict"] = v0
                    verdict = current_result["verdict"]
                    why = current_result.get("why", why)
            
            print(f"\n  判定: {verdict}")
            print(f"  置信度: {confidence}")
            print(f"  原因: {why[:100]}..." if len(why) > 100 else f"  原因: {why}")
            
            guided = current_result.get('guided_analysis', {})
            if guided:
                context.guided_answers.update(guided)

            if verdict == "FALSE_POSITIVE":
                auto_needs = self._auto_context_requests_for_call(initial_code, target_call, context, current_result)
                if auto_needs:
                    current_result["verdict"] = "NEED_MORE_CONTEXT"
                    current_result["confidence"] = min(float(confidence or 0.0), 0.6)
                    current_result["why"] = (
                        f"{why}（但缺少关键定义/边界证据，自动请求上下文以避免误判）"
                        if why
                        else "缺少关键定义/边界证据，自动请求上下文以避免误判"
                    )
                    current_result.setdefault("need", [])
                    current_result["need"].extend(auto_needs)
                    verdict = "NEED_MORE_CONTEXT"
                    confidence = current_result["confidence"]
                    why = current_result["why"]
            
            context.add_qa_record(
                question=f"分析 {target_call['function']} 在 {function_name} 中的使用",
                answer=f"判定:{verdict}, 原因:{why}",
                iteration=iteration,
                prompt=prompt,
                llm_result=current_result if isinstance(current_result, dict) else None,
                need=need_list_for_record if isinstance(need_list_for_record, list) else None,
            )
            
            if verdict in ['TRUE_POSITIVE', 'FALSE_POSITIVE']:
                context.final_verdict = verdict
                context.confidence = confidence
                print(f"\n[OK] 分析完成: {verdict}")
                break
            
            # 连续失败强制判定
            if context.consecutive_failures >= 3 and verdict == 'NEED_MORE_CONTEXT':
                print(f"\n[WARN] 已尝试多次但无法获取更多上下文，最终判定为 NEED_MORE_CONTEXT")
                verdict = 'NEED_MORE_CONTEXT'
                current_result['verdict'] = verdict
                current_result['why'] = (
                    f"原判定原因: {why}. 但由于无法获取足够的关键上下文（如调用链/全局定义），无法可靠确认安全性。"
                    if why
                    else "由于无法获取足够的关键上下文（如调用链/全局定义），无法可靠确认安全性。"
                )
                context.final_verdict = verdict
                context.confidence = min(context.confidence or 0.0, 0.4) if context.confidence else 0.4
                break
            
            need_list = current_result.get('need', [])
            if need_list:
                uniq_need: List[Dict[str, Any]] = []
                seen_need = set()
                for req in need_list:
                    rt = str(req.get("type", "callee") or "callee")
                    nm = str(req.get("name", "") or "").strip()
                    if not nm or rt == "buffer_decl":
                        continue
                    nn = self._normalize_context_request_name(rt, nm)
                    k = (rt, nn)
                    if k in seen_need:
                        continue
                    seen_need.add(k)
                    uniq_need.append(req)
                need_list = uniq_need

                new_need: List[Dict[str, Any]] = []
                redundant_need_ids: List[str] = []
                for req in need_list:
                    rt = str(req.get("type", "other_func") or "other_func")
                    nm = str(req.get("name", "") or "").strip()
                    if not nm or rt == "buffer_decl":
                        continue
                    nn = self._normalize_context_request_name(rt, nm)
                    rid = f"{rt}:{nn}"
                    if rid in context.collected_contexts:
                        direction = self._detect_extend_direction(str(req.get("reason", "") or ""))
                        if direction:
                            new_need.append(req)
                            continue
                        context.mark_context_for_replay(rid)
                        context.redundant_requests.add(rid)
                        redundant_need_ids.append(rid)
                        continue
                    if rid in context.failed_requests:
                        continue
                    new_need.append(req)

                if redundant_need_ids and not new_need:
                    extended = 0
                    for rid in redundant_need_ids:
                        if self._extend_existing_context(rid, "both", context):
                            extended += 1
                    if extended > 0:
                        print(
                            f"\n  [WARN] need 全为重复请求({len(redundant_need_ids)}项)，已自动扩展{extended}项并回灌后继续分析"
                        )
                        context.consecutive_failures = max(int(context.consecutive_failures or 0), 2)
                    else:
                        print(f"\n  [WARN] need 全为重复请求({len(redundant_need_ids)}项)，将回灌已有上下文并继续分析")
                        context.consecutive_failures = max(int(context.consecutive_failures or 0), 3)
                    continue

                print(f"\n  需要额外上下文: {len(new_need)} 项")
                success = self.process_context_requests(new_need, context)
                if success:
                    context.consecutive_failures = 0
                    continue
                if not success:
                    all_known = True
                    for req in new_need:
                        rt = req.get("type", "callee")
                        nm = req.get("name", "")
                        if not nm:
                            continue
                        if rt == "buffer_decl":
                            continue
                        nn = self._normalize_context_request_name(rt, nm)
                        rid = f"{rt}:{nn}"
                        if rid not in context.collected_contexts and rid not in context.failed_requests:
                            all_known = False
                            break
                    if all_known:
                        auto_needs = self._auto_context_requests_for_call(
                            initial_code, target_call, context, current_result or {}
                        )
                        if auto_needs:
                            print("\n  [WARN] need 项均已处理/失败，自动补充上下文请求后继续分析")
                            auto_success = self.process_context_requests(auto_needs, context)
                            if auto_success:
                                context.consecutive_failures = 0
                            else:
                                context.consecutive_failures = max(int(context.consecutive_failures or 0), 2)
                            continue
                        print("  [WARN] 无法获取新的上下文（请求项均已处理/失败），将强制基于现有信息判定")
                        context.consecutive_failures = max(int(context.consecutive_failures or 0), 3)
                        if iteration < self.max_iterations:
                            continue
                        context.final_verdict = verdict
                        try:
                            context.confidence = float(confidence or 0.0)
                        except Exception:
                            context.confidence = 0.0
                        break
                    context.consecutive_failures += 1
            else:
                auto_needs = self._auto_context_requests_for_call(
                    initial_code, target_call, context, current_result or {}
                )
                if auto_needs:
                    print("\n  [WARN] NEED_MORE_CONTEXT 无新need，自动补充上下文请求后继续分析")
                    auto_success = self.process_context_requests(auto_needs, context)
                    if auto_success:
                        context.consecutive_failures = 0
                    else:
                        context.consecutive_failures = max(int(context.consecutive_failures or 0), 2)
                    continue
                print("\n  [WARN] NEED_MORE_CONTEXT 但未提供新的可请求项，将强制基于现有信息判定")
                context.consecutive_failures = max(int(context.consecutive_failures or 0), 3)
                if iteration < self.max_iterations:
                    continue
                context.final_verdict = verdict
                try:
                    context.confidence = float(confidence or 0.0)
                except Exception:
                    context.confidence = 0.0
                break

        if context.final_verdict is None:
            context.final_verdict = (
                str((current_result or {}).get("verdict") or "").strip()
                or "NEED_MORE_CONTEXT"
            )
            try:
                context.confidence = float((current_result or {}).get("confidence") or 0.0)
            except Exception:
                context.confidence = 0.0
        
        # 使用新的AnalysisResult类
        result = AnalysisResult.from_analysis_context(
            context,
            filename=filename,
            function_name=function_name,
            dangerous_functions=dangerous_functions,
            dangerous_calls_count=len(dangerous_calls),
            why=current_result.get('why', '') if current_result else '',
            vulnerability_type=current_result.get('vulnerability_type') if current_result else None,
            vulnerability_path=current_result.get('vulnerability_path', []) if current_result else [],
            recommendation=current_result.get('recommendation', '') if current_result else ''
        )
        out = result.__dict__
        if isinstance(current_result, dict):
            out["evidence"] = current_result.get("evidence")
            out["need"] = current_result.get("need")
        return out
