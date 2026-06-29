"""动态上下文构建器"""

import os
import glob
import csv
import re
from typing import List, Dict, Any, Optional, Tuple

from ..models.data_models import FunctionContext
from ..utils.sqlite.sqlite_util import SQLiteUtil

# 预编译正则表达式
RE_HEX = re.compile(r"0x[0-9a-f]+", re.IGNORECASE)
RE_DEC = re.compile(r"[0-9]+")
RE_FUN_HEX = re.compile(r"(?:fun|sub|func)_(?P<hx>[0-9a-f]{6,16})", re.IGNORECASE)
# 支持 qword/dword/word/byte/off/loc/unk 前缀
RE_VAR_HEX = re.compile(r"(?:qword|dword|word|byte|off|loc|unk)_(?P<hx>[0-9a-f]+)", re.IGNORECASE)
# 允许地址后面跟 _ 或 . 或 结束符，以支持 @0x..._4.txt 格式
RE_AT_ADDR = re.compile(r"@(?:(?:0x)?([0-9a-fA-F]+))(?:[_\.]|$)")


class DynamicContextBuilder:
    """动态上下文构建器"""
    
    def __init__(self, pseudo_dir: str, context_csv_path: Optional[str] = None,
                 sqlite_util: Optional[SQLiteUtil] = None):
        self.pseudo_dir = pseudo_dir
        self.sqlite_util = sqlite_util
        self.function_index: Dict[str, FunctionContext] = {}
        self._address_file_index: Dict[int, str] = {}
        
        if context_csv_path and os.path.exists(context_csv_path):
            self._load_context_csv(context_csv_path)

        self._build_address_file_index()
        
        # 如果有SQLite，也从中构建索引
        if sqlite_util:
            self._load_from_sqlite()
    
    @staticmethod
    def normalize_function_name(func_name: str) -> str:
        """
        标准化函数名：去掉@后面的地址
        
        例如: explore@0x401208 -> explore
              main@0x400000 -> main
        """
        if '@' in func_name:
            return func_name.split('@')[0]
        return func_name

    @staticmethod
    def try_parse_address(text: str) -> Optional[int]:
        if not text:
            return None
        s = str(text).strip().lower()
        if RE_HEX.fullmatch(s):
            try:
                return int(s, 16)
            except ValueError:
                return None
        if RE_DEC.fullmatch(s):
            try:
                return int(s, 10)
            except ValueError:
                return None
        m = RE_FUN_HEX.fullmatch(s)
        if m:
            try:
                return int(m.group("hx"), 16)
            except ValueError:
                return None
        
        m = RE_VAR_HEX.fullmatch(s)
        if m:
            try:
                return int(m.group("hx"), 16)
            except ValueError:
                return None
        
        # 尝试匹配无 0x 前缀的十六进制字符串 (常见于文件名中的地址)
        # 限制长度 6-16 位以减少误判
        if re.fullmatch(r"[0-9a-f]{6,16}", s):
            try:
                return int(s, 16)
            except ValueError:
                return None
                
        return None

    def find_file_by_address(self, address: int) -> Optional[str]:
        return self._address_file_index.get(int(address))

    def find_file_by_address_fuzzy(self, address: int) -> Optional[str]:
        try:
            address = int(address)
        except Exception:
            return None

        direct = self.find_file_by_address(address)
        if direct and os.path.exists(direct):
            return direct

        hx = f"{address:x}"
        exts = ["*.c", "*.cpp", "*.h", "*.hpp", "*.txt"]
        patterns = []
        for ext in exts:
            patterns.append(os.path.join(self.pseudo_dir, "**", f"*@0x{hx}*{ext}"))
            patterns.append(os.path.join(self.pseudo_dir, "**", f"*@{hx}*{ext}"))

        candidates: List[str] = []
        for pat in patterns:
            try:
                candidates.extend(glob.glob(pat, recursive=True))
            except Exception:
                continue

        if not candidates:
            for ext in exts:
                pat = os.path.join(self.pseudo_dir, "**", f"*{hx}*{ext}")
                try:
                    candidates.extend(glob.glob(pat, recursive=True))
                except Exception:
                    continue

        if not candidates:
            return None

        best = None
        best_key = None
        for p in candidates:
            if not os.path.exists(p):
                continue
            fn = os.path.basename(p)
            exact = 0
            m = RE_AT_ADDR.search(fn)
            if m:
                try:
                    if int(m.group(1), 16) == address:
                        exact = 1
                except Exception:
                    exact = 0
            key = (0 if exact else 1, len(p))
            if best_key is None or key < best_key:
                best_key = key
                best = p

        return best

    def _build_address_file_index(self) -> None:
        index: Dict[int, str] = {}
        for root, _dirs, files in os.walk(self.pseudo_dir):
            for fn in files:
                if "@" not in fn:
                    continue
                m = RE_AT_ADDR.search(fn)
                if not m:
                    continue
                hx = m.group(1)
                try:
                    addr = int(hx, 16)
                except ValueError:
                    continue
                p = os.path.join(root, fn)
                if addr not in index:
                    index[addr] = p
                else:
                    cur = index[addr]
                    if len(p) < len(cur):
                        index[addr] = p
        self._address_file_index = index

    def search_references(self, symbol: str, max_files: int = 5, max_hits_per_file: int = 3,
                          context_lines: int = 3, max_chars: int = 2000, max_scanned_files: int = 1000) -> Optional[str]:
        if not symbol:
            return None

        symbol = str(symbol)
        
        # 使用 set 避免重复，且 glob 支持 list of patterns 并不直接，需要循环
        files = set()
        extensions = ["*.c", "*.cpp", "*.h", "*.hpp", "*.txt"]
        for ext in extensions:
            files.update(glob.glob(os.path.join(self.pseudo_dir, "**", ext), recursive=True))
        
        # 转换为列表并排序，确保确定性
        file_list = sorted(list(files))

        # 尝试解析 symbol 中的地址
        symbol_addr = self.try_parse_address(symbol)
        target_file_by_addr = None
        if symbol_addr is not None:
            target_file_by_addr = self.find_file_by_address(symbol_addr)

        # 内存管理相关的关键词，用于提升优先级
        priority_keywords = {'free', 'delete', 'malloc', 'calloc', 'realloc', 'new', 'release', 'kfree'}
        
        results = [] 
        
        # 扫描文件，收集所有匹配项
        scanned_count = 0
        
        for path in file_list:
            if scanned_count >= max_scanned_files:
                break
            
            # 如果是地址对应的文件，给予最高优先级
            is_target_addr_file = (target_file_by_addr and os.path.abspath(path) == os.path.abspath(target_file_by_addr))
            
            try:
                # 使用 errors='replace' 以避免编码错误导致的异常中断，同时保留可读内容
                with open(path, "r", encoding="utf-8", errors="replace") as f:
                    lines = f.readlines()
            except (IOError, UnicodeError):
                continue
            
            scanned_count += 1
            
            hit_lines = [] # list of (line_index, priority)
            file_priority = 0 # 文件整体优先级
            
            # 快速检查 symbol 是否在文件中（这比逐行检查快，但 readlines 已经读取了）
            # 如果文件极大，readlines 不好。但在伪代码场景下通常可以接受。
            # 优化：如果在逐行扫描前先 join check 可能慢，直接逐行吧。
            
            found_in_file = False
            for i, line in enumerate(lines):
                if symbol in line:
                    found_in_file = True
                    line_prio = 0
                    
                    if is_target_addr_file:
                        line_prio = 100  # 地址匹配的文件给予极高优先级
                    else:
                        # 检查是否包含高优先级关键词
                        for kw in priority_keywords:
                            if kw in line: 
                                line_prio = 1
                                break
                    
                    hit_lines.append((i, line_prio))
                    if line_prio > file_priority:
                        file_priority = line_prio
            
            # 如果是目标地址文件，即使没有搜到字符串（可能因为格式不同），也应该加入结果？
            # 不，前提是 symbol 必须在 line 中。
            # 但如果 symbol 是 qword_1E0，而文件内容是 .got:0x1E0 .word ...
            # 那么 "qword_1E0" 字符串并不存在于文件中。
            # 所以我们需要放宽条件：如果是 is_target_addr_file，直接认为匹配，并提取所有内容
            if is_target_addr_file and not found_in_file:
                found_in_file = True
                file_priority = 100
                # 添加前几行作为 hit
                for i in range(min(len(lines), 20)):
                    hit_lines.append((i, 100))
            
            if found_in_file:
                results.append({
                    'path': path,
                    'priority': file_priority,
                    'hits': hit_lines,
                    'lines': lines
                })

        # 排序：优先显示包含高优先级关键词的文件
        results.sort(key=lambda x: x['priority'], reverse=True)

        out_chunks: List[str] = []
        used_files = 0

        for res in results:
            if used_files >= max_files:
                break
            
            used_files += 1
            path = res['path']
            hits = res['hits']
            lines = res['lines']
            
            rel = os.path.relpath(path, self.pseudo_dir)
            out_chunks.append(f"[file] {rel}")

            # 文件内引用排序：优先高优先级，其次按行号
            hits.sort(key=lambda x: (x[1], -x[0]), reverse=True)
            
            hits_added = 0
            for i, priority in hits:
                if hits_added >= max_hits_per_file:
                    break
                
                # 高优先级引用给予更多上下文
                ctx = context_lines + 2 if priority > 0 else context_lines
                start = max(0, i - ctx)
                end = min(len(lines), i + ctx + 1)
                
                for ln in range(start, end):
                    prefix = ">>" if ln == i else "  "
                    out_chunks.append(f"{ln+1:4d} |{prefix} {lines[ln].rstrip()}")
                out_chunks.append("")
                hits_added += 1

            if sum(len(x) + 1 for x in out_chunks) >= max_chars:
                break

        text = "\n".join(out_chunks).strip()
        return text if text else None
    
    def _load_context_csv(self, csv_path: str):
        """加载context.csv构建函数索引"""
        try:
            with open(csv_path, 'r', encoding='utf-8') as f:
                reader = csv.DictReader(f)
                for row in reader:
                    func_name = row.get('function_name') or row.get('name', '')
                    if func_name:
                        # 同时保存原始名称和标准化名称
                        normalized_name = self.normalize_function_name(func_name)
                        
                        func_ctx = FunctionContext(
                            name=func_name,  # 保留原始名称
                            file_path=row.get('file_path', row.get('file', '')),
                            start_line=int(row.get('start_line', row.get('start', 0))),
                            end_line=int(row.get('end_line', row.get('end', 0)))
                        )
                        
                        # 用两个key都保存
                        self.function_index[func_name] = func_ctx
                        if normalized_name != func_name:
                            self.function_index[normalized_name] = func_ctx
                        
            print(f"  [OK] 加载函数索引: {len(self.function_index)} 个函数")
        except Exception as e:
            print(f"  [WARN] 加载context.csv失败: {e}")
    
    def _load_from_sqlite(self):
        """从SQLite加载函数信息"""
        if not self.sqlite_util:
            return
        
        try:
            # 获取所有函数
            functions = self.sqlite_util.get_all_functions()
            
            for func in functions:
                func_name = func.get('name', '')
                if not func_name:
                    continue
                
                # 如果已经在索引中，跳过
                if func_name in self.function_index:
                    continue
                
                normalized_name = self.normalize_function_name(func_name)

                file_path = func.get('file_path')
                start = func.get("start")
                if not file_path and start is not None:
                    try:
                        guessed = self.find_file_by_address(int(start))
                    except Exception:
                        guessed = None
                    if guessed:
                        file_path = os.path.relpath(guessed, self.pseudo_dir)
                if not file_path:
                    file_path = f"{normalized_name}.c"
                
                func_ctx = FunctionContext(
                    name=func_name,
                    file_path=file_path,
                    start_line=0,
                    end_line=0
                )
                
                self.function_index[func_name] = func_ctx
                if normalized_name != func_name:
                    self.function_index[normalized_name] = func_ctx
                
            print(f"  [OK] 从SQLite加载: {len(functions)} 个函数")
        except Exception as e:
            print(f"  [WARN] 从SQLite加载函数失败: {e}")
    
    def locate_function_by_line(self, file_path: str, line_number: int) -> Optional[FunctionContext]:
        """根据文件和行号定位函数"""
        for func_name, func_ctx in self.function_index.items():
            if (func_ctx.file_path.endswith(file_path) or file_path.endswith(func_ctx.file_path)):
                if func_ctx.start_line <= line_number <= func_ctx.end_line:
                    return func_ctx
        return None

    def slice_enclosing_function(
        self,
        file_path: str,
        line_number: int,
        focus_terms: Optional[List[str]] = None,
        context_lines: int = 12,
        max_hits: int = 6,
        max_lines: int = 260,
        max_chars: int = 9000,
    ) -> Optional[str]:
        if not file_path or int(line_number or 0) <= 0:
            return None

        ln = int(line_number)
        func_ctx = self.locate_function_by_line(file_path, ln)
        if func_ctx and int(func_ctx.start_line) > 0 and int(func_ctx.end_line) >= int(func_ctx.start_line):
            return self.slice_relevant_code(
                func_ctx.file_path,
                int(func_ctx.start_line),
                int(func_ctx.end_line),
                focus_terms=focus_terms,
                context_lines=int(context_lines),
                max_hits=int(max_hits),
                max_lines=int(max_lines),
                max_chars=int(max_chars),
            )

        possible_paths = [
            file_path,
            os.path.join(self.pseudo_dir, file_path),
            os.path.join(self.pseudo_dir, os.path.basename(file_path)),
        ]
        glob_pattern = os.path.join(self.pseudo_dir, "**", os.path.basename(file_path))
        matches = glob.glob(glob_pattern, recursive=True)
        possible_paths.extend(matches)

        actual_path = None
        for p in possible_paths:
            if os.path.exists(p):
                actual_path = p
                break
        if not actual_path:
            return None

        try:
            with open(actual_path, "r", encoding="utf-8", errors="ignore") as f:
                lines = f.readlines()
        except Exception:
            return None
        if not lines:
            return None

        idx = max(0, min(len(lines) - 1, ln - 1))

        header_re = re.compile(r"\b(?:FUN|sub|func)_[0-9a-fA-F]{6,16}\s*\(")
        generic_hdr_re = re.compile(r"\b[A-Za-z_]\w*\s*\(")

        def _is_ctrl(s: str) -> bool:
            t = s.lstrip()
            return t.startswith("if") or t.startswith("while") or t.startswith("for") or t.startswith("switch")

        start_idx = None
        up_limit = max(0, idx - 800)
        for i in range(idx, up_limit - 1, -1):
            s = lines[i].strip()
            if not s:
                continue
            if _is_ctrl(s):
                continue
            if not ("(" in s and (header_re.search(s) or generic_hdr_re.search(s))):
                continue
            look = "".join(lines[i : min(len(lines), i + 4)])
            if "{" not in look:
                continue
            start_idx = i
            break

        if start_idx is None:
            a = max(1, ln - 80)
            b = min(len(lines), ln + 80)
            return self.slice_code(file_path, a, b)

        brace_idx = None
        for i in range(start_idx, min(len(lines), start_idx + 10)):
            if "{" in lines[i]:
                brace_idx = i
                break
        if brace_idx is None:
            a = max(1, ln - 80)
            b = min(len(lines), ln + 80)
            return self.slice_code(file_path, a, b)

        depth = 0
        entered = False
        end_idx = None
        down_limit = min(len(lines) - 1, brace_idx + 2500)
        for i in range(brace_idx, down_limit + 1):
            s = lines[i]
            if "{" in s:
                depth += s.count("{")
                entered = True
            if "}" in s:
                depth -= s.count("}")
            if entered and depth <= 0:
                end_idx = i
                break

        if end_idx is None or end_idx <= start_idx:
            a = max(1, ln - 80)
            b = min(len(lines), ln + 80)
            return self.slice_code(file_path, a, b)

        return self.slice_relevant_code(
            file_path,
            int(start_idx + 1),
            int(end_idx + 1),
            focus_terms=focus_terms,
            context_lines=int(context_lines),
            max_hits=int(max_hits),
            max_lines=int(max_lines),
            max_chars=int(max_chars),
        )
    
    def get_function_context(self, function_name: str) -> Optional[FunctionContext]:
        """
        根据函数名获取函数上下文
        自动处理函数名标准化
        """
        # 先尝试原始名称
        if function_name in self.function_index:
            return self.function_index[function_name]
        
        # 尝试标准化名称
        normalized = self.normalize_function_name(function_name)
        if normalized in self.function_index:
            return self.function_index[normalized]

        addr = self.try_parse_address(function_name)
        if addr is not None and self.sqlite_util:
            try:
                info = self.sqlite_util.get_function_by_address(int(addr))
            except Exception:
                info = None
            if info and info.get("name"):
                name = str(info["name"])
                guessed = self.find_file_by_address(int(addr))
                file_path = os.path.relpath(guessed, self.pseudo_dir) if guessed else f"{name}.c"
                func_ctx = FunctionContext(name=name, file_path=file_path, start_line=0, end_line=0)
                self.function_index[name] = func_ctx
                normalized_name = self.normalize_function_name(name)
                if normalized_name != name:
                    self.function_index[normalized_name] = func_ctx
                self.function_index[str(function_name)] = func_ctx
                return func_ctx
        
        return None
    
    def slice_code(self, file_path: str, start_line: int, end_line: int) -> Optional[str]:
        """切片读取源文件的指定行范围"""
        possible_paths = [
            file_path,
            os.path.join(self.pseudo_dir, file_path),
            os.path.join(self.pseudo_dir, os.path.basename(file_path)),
        ]
        
        glob_pattern = os.path.join(self.pseudo_dir, '**', os.path.basename(file_path))
        matches = glob.glob(glob_pattern, recursive=True)
        possible_paths.extend(matches)
        
        for path in possible_paths:
            if os.path.exists(path):
                try:
                    with open(path, 'r', encoding='utf-8', errors='ignore') as f:
                        lines = f.readlines()
                    
                    start_idx = max(0, start_line - 1)
                    end_idx = min(len(lines), end_line)
                    
                    numbered_lines = []
                    for i, line in enumerate(lines[start_idx:end_idx], start=start_line):
                        numbered_lines.append(f"{i:4d} | {line.rstrip()}")
                    
                    return '\n'.join(numbered_lines)
                except Exception as e:
                    continue
        
        return None

    def slice_relevant_code(
        self,
        file_path: str,
        start_line: int,
        end_line: int,
        focus_terms: Optional[List[str]] = None,
        as_call: bool = True,
        context_lines: int = 6,
        max_hits: int = 6,
        max_lines: int = 260,
        max_chars: int = 9000,
    ) -> Optional[str]:
        possible_paths = [
            file_path,
            os.path.join(self.pseudo_dir, file_path),
            os.path.join(self.pseudo_dir, os.path.basename(file_path)),
        ]

        glob_pattern = os.path.join(self.pseudo_dir, "**", os.path.basename(file_path))
        matches = glob.glob(glob_pattern, recursive=True)
        possible_paths.extend(matches)

        actual_path = None
        for p in possible_paths:
            if os.path.exists(p):
                actual_path = p
                break
        if not actual_path:
            return None

        try:
            with open(actual_path, "r", encoding="utf-8", errors="ignore") as f:
                lines = f.readlines()
        except Exception:
            return None

        if not lines:
            return None

        if start_line <= 0:
            start_line = 1
        if end_line <= 0:
            end_line = len(lines)

        start_idx = max(0, int(start_line) - 1)
        end_idx = min(len(lines), int(end_line))
        scoped = lines[start_idx:end_idx]
        scoped_len = len(scoped)
        if scoped_len <= 0:
            return None

        terms = [t for t in (focus_terms or []) if t]
        hit_lines: List[int] = []
        if terms:
            escaped = [re.escape(t) for t in terms]
            if as_call:
                pat = re.compile(r"(?:" + "|".join(escaped) + r")\s*\(")
            else:
                pat = re.compile(r"(?:"
                                 + "|".join(escaped)
                                 + r")")
            for rel_i, raw in enumerate(scoped, start=0):
                if pat.search(raw):
                    hit_lines.append(start_line + rel_i)
                    if len(hit_lines) >= int(max_hits):
                        break

        windows: List[Tuple[int, int]] = []
        if hit_lines:
            ctx = max(0, int(context_lines))
            for ln in hit_lines:
                a = max(start_line, ln - ctx)
                b = min(end_line, ln + ctx)
                windows.append((a, b))
            windows.sort()
            merged: List[Tuple[int, int]] = []
            for a, b in windows:
                if not merged:
                    merged.append((a, b))
                else:
                    pa, pb = merged[-1]
                    if a <= pb + 1:
                        merged[-1] = (pa, max(pb, b))
                    else:
                        merged.append((a, b))
            windows = merged
        else:
            head = min(scoped_len, 120)
            tail = min(scoped_len - head, 60) if scoped_len > head else 0
            windows = [(start_line, start_line + head - 1)]
            if tail > 0:
                windows.append((end_line - tail + 1, end_line))

        numbered_lines: List[str] = []
        used = 0
        for a, b in windows:
            for i in range(int(a), int(b) + 1):
                if used >= int(max_lines):
                    break
                if 1 <= i <= len(lines):
                    numbered_lines.append(f"{i:4d} | {lines[i - 1].rstrip()}")
                    used += 1
            if used >= int(max_lines):
                break
            numbered_lines.append("")

        out = "\n".join(numbered_lines).strip()
        if not out:
            return None
        if len(out) > int(max_chars):
            out = out[: int(max_chars)]
        return out
    
    def read_full_file(self, filename: str) -> Optional[str]:
        """读取完整文件内容"""
        # 先标准化文件名
        normalized_filename = self.normalize_function_name(filename)

        addr = self.try_parse_address(filename)
        if addr is not None:
            p = self.find_file_by_address_fuzzy(int(addr))
            if p and os.path.exists(p):
                try:
                    with open(p, 'r', encoding='utf-8', errors='ignore') as f:
                        return f.read()
                except Exception:
                    pass
        
        # 尝试使用 normalize_function_name 的结果作为地址再次查找
        # 很多时候 normalized_filename 可能是 "main"，或者 "sub_1234"
        # 这里的逻辑是：如果 normalized_filename 只是名字，这里不会匹配到地址
        # 但如果 normalized_filename 本身包含地址信息（不太常见，通常 normalize 会去掉地址），
        # 或者我们应该尝试对 normalized_filename 进行 try_parse_address（虽然通常 normalize 后就没有地址了）
        # 关键点：如果 filename 是 "main"，它没有地址，无法进入上面的 find_file_by_address
        # 所以我们需要在 possible_paths 里增加模糊匹配逻辑

        # 如果是 qword_1E0 这种形式，尝试解析地址
        if addr is None:
            addr = self.try_parse_address(filename)
            if addr is not None:
                p = self.find_file_by_address_fuzzy(int(addr))
                if p and os.path.exists(p):
                    try:
                        with open(p, 'r', encoding='utf-8', errors='ignore') as f:
                            return f.read()
                    except Exception:
                        pass

        possible_paths = {
            os.path.join(self.pseudo_dir, filename),
            os.path.join(self.pseudo_dir, normalized_filename),
            os.path.join(self.pseudo_dir, filename + '.c'),
            os.path.join(self.pseudo_dir, normalized_filename + '.c'),
        }
        
        for ext in ['', '.c', '.cpp', '.h', '.txt']:
            # 原始文件名匹配
            pattern = os.path.join(self.pseudo_dir, '**', filename + ext)
            matches = glob.glob(pattern, recursive=True)
            possible_paths.update(matches)
            
            # 标准化文件名匹配
            pattern = os.path.join(self.pseudo_dir, '**', normalized_filename + ext)
            matches = glob.glob(pattern, recursive=True)
            possible_paths.update(matches)

            for file_ext in ['*.c', '*.cpp', '*.txt']:
                pattern = os.path.join(self.pseudo_dir, '**', normalized_filename + '@' + file_ext)
                matches = glob.glob(pattern, recursive=True)
                possible_paths.update(matches)

                pattern = os.path.join(self.pseudo_dir, '**', normalized_filename + '_0x' + file_ext)
                matches = glob.glob(pattern, recursive=True)
                possible_paths.update(matches)

                pattern = os.path.join(self.pseudo_dir, '**', normalized_filename + '_' + file_ext)
                matches = glob.glob(pattern, recursive=True)
                for p in matches:
                    fn = os.path.basename(p)
                    if not fn.lower().startswith(normalized_filename.lower() + "_"):
                        continue
                    tail = fn[len(normalized_filename) + 1 :]
                    m = re.match(r"^(?:0x)?([0-9a-fA-F]{4,16})(?:[@_\.]|$)", tail)
                    if not m:
                        continue
                    possible_paths.add(p)
        
        for path in possible_paths:
            if os.path.exists(path):
                try:
                    with open(path, 'r', encoding='utf-8', errors='ignore') as f:
                        return f.read()
                except:
                    continue
        
        return None
    
    def get_callers(self, function_name: str, address: Optional[int] = None) -> List[Dict[str, Any]]:
        """
        获取调用指定函数的函数列表
        优化策略：
        1. 如果提供了地址，直接使用地址查询
        2. 如果函数名匹配 sub_HEX / FUN_HEX，提取地址并在数据库中匹配
        3. 否则直接在数据库中匹配名称
        """
        if not self.sqlite_util:
            return []
        
        callers: List[Dict[str, Any]] = []

        # 1. 优先使用提供的地址
        if address is not None:
            try:
                callers = self.sqlite_util.get_callers_by_function_address(int(address))
            except Exception:
                pass
        
        if callers:
            return self._deduplicate_callers(callers)

        # 2. 尝试从函数名提取地址 (sub_XXXX, FUN_XXXX)
        addr = None
        try:
            addr_match = RE_FUN_HEX.search(str(function_name))
        except Exception:
            addr_match = None
        if addr_match:
            try:
                addr = int(addr_match.group("hx"), 16)
            except Exception:
                addr = None
        if addr is not None:
            try:
                callers = self.sqlite_util.get_callers_by_function_address(int(addr))
            except Exception:
                callers = []

        # 如果通过地址没找到，或者不是地址格式函数名，尝试通过名称查找
        if not callers:
            normalized_name = self.normalize_function_name(function_name)
            for query_name in [function_name, normalized_name]:
                if not query_name:
                    continue
                try:
                    callers = self.sqlite_util.get_callers_by_function_name(query_name)
                except Exception:
                    continue
                if callers:
                    break

        return self._deduplicate_callers(callers)

    def _deduplicate_callers(self, callers: List[Dict[str, Any]]) -> List[Dict[str, Any]]:
        # 去重逻辑
        seen = set()
        unique_callers = []
        for it in callers:
            key = (
                it.get("caller_fid"),
                it.get("caller_name") or it.get("name"),
                it.get("callsite_ea"),
                it.get("call_kind") or it.get("kind"),
            )
            if key in seen:
                continue
            seen.add(key)
            unique_callers.append(it)
            
        return unique_callers
    
    def get_callees(self, function_name: str) -> List[Dict[str, Any]]:
        """
        获取指定函数调用的函数列表
        使用SQLite调用关系表，自动处理函数名标准化
        """
        if not self.sqlite_util:
            return []
        
        try:
            # 标准化函数名
            normalized_name = self.normalize_function_name(function_name)
            
            # 尝试两种查询方式
            callees = []
            
            # 方式1: 使用原始名称查询
            try:
                callees = self.sqlite_util.get_callees_by_function_name(function_name)
            except:
                pass
            
            # 方式2: 如果没结果，尝试标准化名称
            if not callees and normalized_name != function_name:
                try:
                    callees = self.sqlite_util.get_callees_by_function_name(normalized_name)
                except:
                    pass

            if not callees:
                addr = self.try_parse_address(function_name) or self.try_parse_address(normalized_name)
                if addr is not None:
                    try:
                        info = self.sqlite_util.get_function_by_address(int(addr))
                        if info and info.get("name"):
                            callees = self.sqlite_util.get_callees_by_function_name(str(info["name"]))
                    except Exception:
                        callees = []
            
            return callees
        except Exception as e:
            print(f"    查询被调用者失败: {e}")
            return []
