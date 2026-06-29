# -*- coding:utf-8 -*-

from idaapi import plugin_t
from idaapi import PLUGIN_PROC
from idaapi import PLUGIN_OK
from PyQt5 import QtWidgets

import os
import ida_nalt
import idaapi
import idautils
import idc
import re
import ida_hexrays
import ida_funcs
import ida_xref
import ida_segment
import ida_bytes
import ida_entry
import ida_idp
import ida_name
import ida_lines
import ida_auto

_HEXRAYS_AVAILABLE = None
_EXPORT_DIR = None
_HEXRAYS_BLACKLIST = set()
DECOMPILE_IN_CONTEXT = False

def hexrays_available():
    global _HEXRAYS_AVAILABLE
    if _HEXRAYS_AVAILABLE is not None:
        return _HEXRAYS_AVAILABLE
    try:
        _HEXRAYS_AVAILABLE = bool(ida_hexrays.init_hexrays_plugin())
    except Exception:
        _HEXRAYS_AVAILABLE = False
    return _HEXRAYS_AVAILABLE

def _hexrays_marker_path(export_dir):
    return os.path.join(export_dir, "hexrays_last_attempt.txt")

def _hexrays_blacklist_path(export_dir):
    return os.path.join(export_dir, "hexrays_blacklist.txt")

def _read_hexrays_blacklist(export_dir):
    try:
        path = _hexrays_blacklist_path(export_dir)
        if not os.path.exists(path):
            return set()
        bad = set()
        with open(path, "r", encoding="utf-8", errors="replace") as f:
            for line in f:
                s = line.strip()
                if not s or s.startswith("#"):
                    continue
                try:
                    bad.add(int(s, 16))
                except Exception:
                    continue
        return bad
    except Exception:
        return set()

def _write_hexrays_blacklist(export_dir, bad_addrs):
    try:
        path = _hexrays_blacklist_path(export_dir)
        with open(path, "w", encoding="utf-8") as f:
            for ea in sorted(set(int(x) for x in bad_addrs)):
                f.write(f"{hex(ea)}\n")
    except Exception:
        pass

def _write_hexrays_marker(export_dir, ea, stage):
    try:
        marker = _hexrays_marker_path(export_dir)
        with open(marker, "w", encoding="utf-8") as f:
            f.write(f"{stage} {hex(int(ea))}\n")
    except Exception:
        pass

def _clear_hexrays_marker(export_dir):
    try:
        marker = _hexrays_marker_path(export_dir)
        if os.path.exists(marker):
            os.remove(marker)
    except Exception:
        pass

def _consume_crash_marker_into_blacklist(export_dir):
    try:
        marker = _hexrays_marker_path(export_dir)
        if not os.path.exists(marker):
            return
        content = ""
        try:
            content = open(marker, "r", encoding="utf-8", errors="replace").read().strip()
        except Exception:
            content = ""
        parts = content.split()
        if len(parts) >= 2:
            try:
                ea = int(parts[-1], 16)
            except Exception:
                ea = None
            if ea is not None:
                bad = _read_hexrays_blacklist(export_dir)
                bad.add(int(ea))
                _write_hexrays_blacklist(export_dir, bad)
        _clear_hexrays_marker(export_dir)
    except Exception:
        pass

def _load_hexrays_blacklist(export_dir):
    global _HEXRAYS_BLACKLIST
    bad = _read_hexrays_blacklist(export_dir)
    normalized = set()
    for ea in bad:
        try:
            normalized.add(int(normalize_decompile_ea(int(ea))))
        except Exception:
            continue
    _HEXRAYS_BLACKLIST = set(int(x) for x in bad) | normalized

def normalize_decompile_ea(func_ea):
    try:
        processor_name = ida_idp.get_idp_name()
    except Exception:
        return func_ea

    if processor_name and "ARM" in processor_name:
        try:
            if idc.get_sreg(func_ea, "T") == 1:
                return func_ea | 1
        except Exception:
            return func_ea

    return func_ea

def safe_decompile(func_ea, export_dir=None):
    export_dir = export_dir or _EXPORT_DIR
    if not export_dir:
        return ida_hexrays.decompile(normalize_decompile_ea(func_ea))
    try:
        if int(func_ea) in _HEXRAYS_BLACKLIST or int(normalize_decompile_ea(int(func_ea))) in _HEXRAYS_BLACKLIST:
            return None
    except Exception:
        pass
    _write_hexrays_marker(export_dir, func_ea, "decompile")
    try:
        cfunc = ida_hexrays.decompile(normalize_decompile_ea(func_ea))
        return cfunc
    except ida_hexrays.DecompilationFailure:
        _clear_hexrays_marker(export_dir)
        return None

# 获取当前反编译的文件名
def getSoName():
    return os.path.basename(ida_nalt.get_input_file_path() or "")

def ensure_dir(path):
    """确保目录存在"""
    os.makedirs(path, exist_ok=True)

def get_callers(func_ea):
    """获取调用当前函数的地址列表"""
    callers = []
    for ref in idautils.XrefsTo(func_ea, 0):
        if idc.is_code(idc.get_full_flags(ref.frm)):
            caller_func = ida_funcs.get_func(ref.frm)
            if caller_func:
                callers.append(caller_func.start_ea)
    return sorted(list(set(callers)))

def get_callees(func_ea):
    """获取当前函数调用的函数地址列表"""
    callees = []
    func = ida_funcs.get_func(func_ea)
    if not func:
        return callees
    
    for head in idautils.Heads(func.start_ea, func.end_ea):
        if idc.is_code(idc.get_full_flags(head)):
            for ref in idautils.XrefsFrom(head, 0):
                if ref.type in [ida_xref.fl_CF, ida_xref.fl_CN]:
                    callee_func = ida_funcs.get_func(ref.to)
                    if callee_func:
                        callees.append(callee_func.start_ea)
    return sorted(list(set(callees)))

def format_address_list(addr_list):
    """格式化地址列表为逗号分隔的十六进制字符串"""
    return ", ".join(hex(int(addr)) for addr in addr_list)

def export_strings(export_dir):
    """导出所有字符串"""
    strings_path = os.path.join(export_dir, "strings.txt")
    
    string_count = 0
    with open(strings_path, 'w', encoding='utf-8') as f:
        f.write("# Strings exported from IDA\n")
        f.write("# Format: address | length | type | string\n")
        f.write("#" + "=" * 80 + "\n\n")
        
        for s in idautils.Strings():
            try:
                string_content = str(s)
                str_type = "ASCII"
                if s.strtype == ida_nalt.STRTYPE_C_16:
                    str_type = "UTF-16"
                elif s.strtype == ida_nalt.STRTYPE_C_32:
                    str_type = "UTF-32"
                
                f.write("{} | {} | {} | {}\n".format(
                    hex(s.ea),
                    s.length,
                    str_type,
                    string_content.replace('\n', '\\n').replace('\r', '\\r')
                ))
                string_count += 1
            except Exception as e:
                continue
    
    print("[*] Strings Summary:")
    print("    Total strings exported: {}".format(string_count))

def export_imports(export_dir):
    """导出导入表"""
    imports_path = os.path.join(export_dir, "imports.txt")
    
    import_count = 0
    with open(imports_path, 'w', encoding='utf-8') as f:
        f.write("# Imports\n")
        f.write("# Format: func-addr:func-name\n")
        f.write("#" + "=" * 60 + "\n\n")
        
        nimps = ida_nalt.get_import_module_qty()
        for i in range(nimps):
            module_name = ida_nalt.get_import_module_name(i)
            if module_name:
                f.write(f"\n# Module: {module_name}\n")
            
            def imp_cb(ea, name, ordinal):
                nonlocal import_count
                if name:
                    f.write("{}:{}\n".format(hex(ea), name))
                else:
                    f.write("{}:ordinal_{}\n".format(hex(ea), ordinal))
                import_count += 1
                return True
            
            ida_nalt.enum_import_names(i, imp_cb)
    
    print("[*] Imports Summary:")
    print("    Total imports exported: {}".format(import_count))

def export_exports(export_dir):
    """导出导出表"""
    exports_path = os.path.join(export_dir, "exports.txt")
    
    export_count = 0
    with open(exports_path, 'w', encoding='utf-8') as f:
        f.write("# Exports\n")
        f.write("# Format: func-addr:func-name\n")
        f.write("#" + "=" * 60 + "\n\n")
        
        for i in range(ida_entry.get_entry_qty()):
            ordinal = ida_entry.get_entry_ordinal(i)
            ea = ida_entry.get_entry(ordinal)
            name = ida_entry.get_entry_name(ordinal)
            
            if name:
                f.write("{}:{}\n".format(hex(ea), name))
            else:
                f.write("{}:ordinal_{}\n".format(hex(ea), ordinal))
            export_count += 1
    
    print("[*] Exports Summary:")
    print("    Total exports exported: {}".format(export_count))

def _read_bytes(ea: int, size: int):
    try:
        return ida_bytes.get_bytes(ea, size)
    except Exception:
        return None

def export_memory(export_dir):
    """导出内存数据，按 1MB 分割，hexdump 格式"""
    memory_dir = os.path.join(export_dir, "memory")
    ensure_dir(memory_dir)
    
    CHUNK_SIZE = 1 * 1024 * 1024  # 1MB
    BYTES_PER_LINE = 16
    
    total_bytes = 0
    file_count = 0
    
    for seg_idx in range(ida_segment.get_segm_qty()):
        seg = ida_segment.getnseg(seg_idx)
        if seg is None:
            continue
        
        seg_start = seg.start_ea
        seg_end = seg.end_ea
        seg_name = ida_segment.get_segm_name(seg)
        
        print("[*] Processing segment: {} ({} - {})".format(
            seg_name, hex(seg_start), hex(seg_end)))
        
        current_addr = seg_start
        while current_addr < seg_end:
            chunk_end = min(current_addr + CHUNK_SIZE, seg_end)
            
            filename = "{:08X}--{:08X}.txt".format(current_addr, chunk_end)
            filepath = os.path.join(memory_dir, filename)
            chunk_len = int(chunk_end - current_addr)
            chunk_bytes = _read_bytes(int(current_addr), chunk_len)
            
            with open(filepath, 'w', encoding='utf-8') as f:
                f.write("# Memory dump: {} - {}\n".format(hex(current_addr), hex(chunk_end)))
                f.write("# Segment: {}\n".format(seg_name))
                f.write("#" + "=" * 76 + "\n\n")
                f.write("# Address        | Hex Bytes                                       | ASCII\n")
                f.write("#" + "-" * 76 + "\n")
                
                addr = current_addr
                while addr < chunk_end:
                    line_len = int(min(BYTES_PER_LINE, chunk_end - addr))
                    if chunk_bytes is not None:
                        start_off = int(addr - current_addr)
                        raw = chunk_bytes[start_off:start_off + line_len]
                        line_bytes = list(raw) if raw is not None else []
                    else:
                        raw = _read_bytes(int(addr), line_len)
                        if raw is None:
                            line_bytes = [0] * line_len
                        else:
                            line_bytes = list(raw)
                    
                    if not line_bytes:
                        addr += BYTES_PER_LINE
                        continue
                    
                    hex_part = ""
                    for i, b in enumerate(line_bytes):
                        hex_part += "{:02X} ".format(b)
                        if i == 7:
                            hex_part += " "
                    remaining = BYTES_PER_LINE - len(line_bytes)
                    if remaining > 0:
                        if len(line_bytes) <= 8:
                            hex_part += " "
                        hex_part += "   " * remaining
                    
                    ascii_part = ""
                    for b in line_bytes:
                        if 0x20 <= b <= 0x7E:
                            ascii_part += chr(b)
                        else:
                            ascii_part += "."
                    
                    f.write("{:016X} | {} | {}\n".format(addr, hex_part.ljust(49), ascii_part))
                    
                    addr += BYTES_PER_LINE
                    total_bytes += len(line_bytes)
            
            file_count += 1
            current_addr = chunk_end
    
    print("\n[*] Memory Export Summary:")
    print("    Total bytes exported: {} ({:.2f} MB)".format(total_bytes, total_bytes / (1024*1024)))
    print("    Files created: {}".format(file_count))

def get_decompilation_signature(cfunc, export_dir=None, func_ea=None):
    """从反编译结果中直接获取函数签名（包括C++原始函数名）"""
    try:
        # 方法1：直接从反编译文本中提取函数签名
        # 反编译文本的第一行通常是函数签名
        text = get_decompiled_text(cfunc, export_dir, func_ea)
        if text:
            first_line = text.splitlines()[0].strip()
            
            # 提取函数签名（直到第一个{或;）
            # 这通常是函数名部分
            signature_end = first_line.find('{')
            if signature_end == -1:
                signature_end = first_line.find(';')
            
            if signature_end != -1:
                signature = first_line[:signature_end].strip()
                
                # 进一步清理，移除可能的返回类型修饰
                # 查找函数名开始的位置
                # 通常函数名在最后一个空格之后
                last_space = signature.rfind(' ')
                if last_space != -1:
                    # 检查是否是复杂的返回类型（如 const * 等）
                    # 简单的处理：直接使用整个签名
                    # 但对于文件名，我们可能需要更简洁的版本
                    return signature
                return signature
        
        # 方法2：使用cfunc的显示名称
        return str(cfunc)
        
    except Exception as e:
        print(f"[!] Error getting decompilation signature: {e}")
        return None

def get_better_function_name(func_ea, cfunc=None, export_dir=None):
    """获取更好的函数名，优先使用反编译窗口显示的完整函数名"""
    # 如果提供了cfunc，首先尝试从中提取函数签名
    if cfunc:
        signature = get_decompilation_signature(cfunc, export_dir, func_ea)
        if signature:
            # 从签名中提取简化的函数名
            # 移除返回类型和参数列表
            simplified = simplify_signature(signature)
            if simplified:
                return simplified
    
    # 备选方案：使用IDA显示的名称
    try:
        # 获取IDA显示的名称（可能已经反修饰）
        display_name = ida_name.get_name(func_ea)
        if display_name and not display_name.startswith('sub_'):
            return display_name
    except:
        pass
    
    # 如果上述方法都失败，返回原始函数名
    orig_name = idc.get_func_name(func_ea)
    return orig_name or f"sub_{func_ea:X}"

def simplify_signature(signature):
    """简化函数签名，提取主要函数名"""
    if not signature:
        return None
    
    # 移除颜色代码
    signature = ida_lines.tag_remove(signature)
    
    # 常见的需要移除的模式
    patterns_to_remove = [
        r'^.*__fastcall\s+',  # __fastcall修饰符
        r'^.*__cdecl\s+',     # __cdecl修饰符
        r'^.*__thiscall\s+',  # __thiscall修饰符
        r'^.*__stdcall\s+',   # __stdcall修饰符
        r'^.*__usercall\s+',  # __usercall修饰符
        r'\s+__cdecl\s+',     # 中间的__cdecl
        r'\s+__fastcall\s+',  # 中间的__fastcall
        r'^.*\*+\s+',         # 返回类型中的指针
        r'^.*&\s+',           # 返回类型中的引用
    ]
    
    cleaned = signature
    for pattern in patterns_to_remove:
        cleaned = re.sub(pattern, '', cleaned)
    
    # 移除虚函数thunk标记（但保留函数名）
    # 处理格式：`virtual thunk to'class::method
    if '`' in cleaned and '\'' in cleaned:
        # 提取单引号后的部分
        parts = cleaned.split('\'', 1)
        if len(parts) > 1:
            cleaned = parts[1]
    
    # 提取函数名部分（直到第一个括号）
    paren_pos = cleaned.find('(')
    if paren_pos != -1:
        cleaned = cleaned[:paren_pos]
    
    # 清理空格和多余字符
    cleaned = cleaned.strip()

    if "operator" in cleaned:
        op_pos = cleaned.rfind("operator")
        if op_pos != -1:
            cleaned = cleaned[op_pos:].strip()
    
    if " " in cleaned:
        cleaned = cleaned.rsplit(" ", 1)[-1].strip()
    
    cleaned = cleaned.lstrip("*&").strip()
    
    # 如果结果太短或者包含异常字符，返回原始签名的一部分
    if len(cleaned) < 2 or ' ' in cleaned:
        # 尝试从原始签名中提取类名和方法名
        if '::' in signature:
            # 查找最后一个::后的方法名
            last_colon = signature.rfind('::')
            method_start = last_colon + 2
            # 查找方法名的结束位置（括号或空格）
            method_end = signature.find('(', method_start)
            if method_end == -1:
                method_end = signature.find(' ', method_start)
            if method_end == -1:
                method_end = len(signature)
            
            if method_end > method_start:
                method_name = signature[method_start:method_end].strip()
                # 获取类名
                class_start = signature.rfind(' ', 0, last_colon)
                if class_start == -1:
                    class_start = 0
                else:
                    class_start += 1
                
                class_name = signature[class_start:last_colon].strip()
                # 清理类名（移除模板参数）
                template_pos = class_name.find('<')
                if template_pos != -1:
                    class_name = class_name[:template_pos]
                
                cleaned = f"{class_name}::{method_name}"
    
    return cleaned if cleaned and len(cleaned) > 1 else None

def is_library_function(func_ea):
    """使用IDA的内置机制检查是否为库函数"""
    # 方法1: 检查函数标志中的FUNC_LIB位
    try:
        f = ida_funcs.get_func(func_ea)
    except Exception:
        f = None
    if f:
        flags = int(getattr(f, "flags", 0))
        lib_mask = int(getattr(idaapi, "FUNC_LIB", 0)) | int(getattr(idaapi, "FUNC_THUNK", 0))
        if (flags & lib_mask) != 0:
            return True

    flags = idc.get_func_attr(func_ea, idc.FUNCATTR_FLAGS)
    if flags != idc.BADADDR and (flags & idc.FUNC_LIB):
        return True
    
    # 方法2: 检查函数是否位于已知的库段
    seg = ida_segment.getseg(func_ea)
    if seg:
        seg_name = ida_segment.get_segm_name(seg).lower()
        
        # 检查是否是导入段、PLT段等
        library_segments = [
            '.plt', '.plt.got', '.plt.sec',
            '.got', '.got.plt',
            '.idata', '.idata$2', '.idata$3', '.idata$4', '.idata$5', '.idata$6',
            '.extern',
            '.dynsym', '.dynstr',
        ]
        
        for lib_seg in library_segments:
            if lib_seg in seg_name:
                return True
        
        # 检查段属性 - 使用可执行位检查
        try:
            # 尝试使用SEGPERM_EXEC
            SEGPERM_EXEC = ida_segment.SEGPERM_EXEC
        except AttributeError:
            # 如果SEGPERM_EXEC不存在，使用位掩码
            # 可执行位通常是1 << 2 = 4
            SEGPERM_EXEC = 4
        
        if (seg.perm & SEGPERM_EXEC) == 0:
            # 不可执行段中的函数很可能是数据或导入表
            return True
    
    # 方法3: 检查函数名是否以常见库前缀开头
    func_name = idc.get_func_name(func_ea)
    if not func_name:
        return False
    
    # 常见的库函数前缀
    library_prefixes = [
        '__imp_', '_imp__',
        '.plt.', '.got.',
        'nullsub_', 'j_', 'plt_',
        '??', '?', '@',  # C++异常处理等
        '_ZTV', '_ZTI', '_ZTS', '_ZTT',  # C++虚表相关
        '__cxa_', '__gxx_',  # C++ ABI函数
        '_GLOBAL_',
    ]
    
    for prefix in library_prefixes:
        if func_name.startswith(prefix):
            return True
    
    return False

def generate_filename(func_name, func_addr):
    """
    根据函数名和地址生成安全的文件名。
    使用反编译窗口显示的C++原始函数名。
    """
    if not func_name:
        return f"sub_{func_addr:X}@{hex(func_addr)}.c"
    
    # 清理函数名用于文件名
    # 替换非法字符
    illegal_chars = r'[\\/*?:"<>|]'
    safe_name = re.sub(illegal_chars, '_', func_name)
    
    # 替换::为.（保留层次结构）
    safe_name = safe_name.replace('::', '.')
    
    # 处理模板参数和函数参数
    safe_name = re.sub(r'<[^>]*>', '_T_', safe_name)
    safe_name = re.sub(r'\([^)]*\)', '_P_', safe_name)
    
    # 清理空格和多余字符
    safe_name = safe_name.replace(' ', '_')
    safe_name = re.sub(r'_+', '_', safe_name)  # 合并多个下划线
    
    # 限制长度
    if len(safe_name) > 80:
        # 保留关键部分
        if '.' in safe_name:
            # 对于有层次结构的名称，保留最后几个部分
            parts = safe_name.split('.')
            if len(parts) > 3:
                safe_name = '...' + '.'.join(parts[-3:])
        else:
            # 简单截断
            safe_name = safe_name[:40] + '...' + safe_name[-30:]
    
    # 确保不为空
    if not safe_name or safe_name.isspace():
        safe_name = f'unnamed_{func_addr:X}'
    
    # 组合成最终文件名
    return f"{safe_name}@{hex(func_addr)}.c"

def get_all_functions():
    """获取所有函数地址列表，排除明显的库函数"""
    functions = []
    
    print("[*] Collecting user functions...")
    
    for func_ea in idautils.Functions():
        # 跳过明显的库函数
        if is_library_function(func_ea):
            continue
        
        # 检查函数是否有效
        func = ida_funcs.get_func(func_ea)
        if not func:
            continue
        
        # 跳过太小的函数（可能不是真正的函数）
        if func.end_ea - func.start_ea < 4:
            continue
        
        functions.append(func_ea)
    
    print(f"[*] Found {len(functions)} user functions")
    return functions

def get_decompiled_text(cfunc, export_dir=None, func_ea=None):
    """从cfunc对象获取清理后的伪代码文本，使用IDA内置方法清理颜色代码"""
    try:
        if export_dir and func_ea is not None:
            _write_hexrays_marker(export_dir, func_ea, "pseudocode")

        # 使用IDA的tag_remove函数清理颜色代码
        pseudocode = cfunc.get_pseudocode()
        if pseudocode:
            clean_lines = []
            for item in pseudocode:
                try:
                    raw_line = item.line if hasattr(item, "line") else str(item)
                    clean_lines.append(ida_lines.tag_remove(raw_line) if raw_line else "")
                except Exception:
                    clean_lines.append("")
            return "\n".join(clean_lines)
        
        return ""
        
    except Exception as e:
        print(f"[!] Error getting decompiled text: {e}")
        return ""

def get_code_context(var_ea, var_name):
    """获取变量的代码使用上下文（尝试反编译）"""
    lines = []
    
    refs = list(idautils.DataRefsTo(var_ea))
    if not refs:
        return lines

    lines.append("")
    lines.append("[*] Usage Context:")
    lines.append("-" * 20)
    
    # 准备搜索模式 (Variable Extension Method)
    patterns = set()
    patterns.add(re.escape(var_name))
    
    # 1. 尝试反修饰名
    demangled = idc.demangle_name(var_name, idc.get_inf_attr(idc.INF_SHORT_DN))
    if demangled:
        patterns.add(re.escape(demangled))
        # 提取基础名称 (例如 Class::Member -> Member)
        if "::" in demangled:
            patterns.add(re.escape(demangled.split("::")[-1]))
            
    # 2. 尝试短名称
    try:
        short = ida_name.get_short_name(var_ea)
        if short and short != var_name:
            patterns.add(re.escape(short))
    except:
        pass
        
    # 3. 尝试去除特殊字符的名称
    clean_name = re.sub(r'[^a-zA-Z0-9_]', '_', var_name)
    if clean_name != var_name:
        patterns.add(re.escape(clean_name))
        
    # 构建正则
    # 使用单词边界，但要注意某些字符可能不是单词字符
    pattern_str = "|".join(patterns)
    try:
        # 宽松匹配，不强制单词边界，因为变量名可能包含特殊符号
        regex = re.compile(f"({pattern_str})") 
    except:
        regex = re.compile(re.escape(var_name))

    # 限制引用数量
    MAX_REFS = 10
    
    func_hits = {}
    processed_count = 0
    decompile_attempts = 0
    max_decompile_attempts = 3
    
    for ref in refs:
        if processed_count >= MAX_REFS:
            lines.append(f"    ... and {len(refs) - processed_count} more references.")
            break
            
        func = ida_funcs.get_func(ref)
        if not func:
            # 非函数引用，显示简单的反汇编
            disasm = idc.GetDisasm(ref)
            lines.append(f"    Address: {hex(ref)}")
            lines.append(f"    Disasm:  {disasm}")
            lines.append("")
            processed_count += 1
            continue
            
        func_start = func.start_ea
        # 避免同一个函数重复太多次 (每个函数最多显示2次引用)
        hits = func_hits.get(func_start, 0)
        if hits >= 2:
            continue
        func_hits[func_start] = hits + 1
        
        func_name = get_better_function_name(func_start)
        lines.append(f"    Function: {func_name} ({hex(func_start)})")
        lines.append(f"    Xref:     {hex(ref)}")
        
        # 尝试反编译
        success = False
        try:
            if (
                DECOMPILE_IN_CONTEXT
                and _EXPORT_DIR
                and hexrays_available()
                and decompile_attempts < max_decompile_attempts
                and not is_library_function(func_start)
            ):
                cfunc = safe_decompile(func_start, _EXPORT_DIR)
                if cfunc:
                    decompile_attempts += 1
                    try:
                        pseudocode = get_decompiled_text(cfunc, _EXPORT_DIR, func_start).split('\n')
                    finally:
                        _clear_hexrays_marker(_EXPORT_DIR)
                    
                    matches = []
                    for line_idx, line in enumerate(pseudocode):
                        # 使用正则匹配
                        if regex.search(line):
                            matches.append(line_idx)
                            
                    if matches:
                        lines.append("    Code:")
                        for match_idx in matches[:2]: # 最多显示2处
                            # 增加上下文行数 (-2 到 +3)
                            start = max(0, match_idx - 2)
                            end = min(len(pseudocode), match_idx + 3)
                            for l in range(start, end):
                                marker = " > " if l == match_idx else "   "
                                lines.append(f"    {marker}{pseudocode[l].strip()}")
                            if match_idx != matches[-1] and match_idx != matches[min(1, len(matches)-1)]:
                                lines.append("       ...")
                        success = True
        except ida_hexrays.DecompilationFailure:
            pass
        except Exception:
            pass
            
        if not success:
            # 反编译失败或未找到，显示反汇编
            disasm = idc.GetDisasm(ref)
            lines.append(f"    Disasm: {disasm}")
            
        lines.append("")
        processed_count += 1
        
    return lines

def export_global_vars(export_dir):
    """导出全局变量，按 Name@Address_Size.txt 格式保存"""
    vars_dir = os.path.join(export_dir, "global_vars")
    ensure_dir(vars_dir)
    
    print("[*] Exporting global variables...")
    
    count = 0
    exported_list = [] # For summary
    
    # 遍历所有段
    for seg_idx in range(ida_segment.get_segm_qty()):
        seg = ida_segment.getnseg(seg_idx)
        if not seg:
            continue
            
        seg_name = ida_segment.get_segm_name(seg)
        
        # 遍历段中的定义项
        for ea in idautils.Heads(seg.start_ea, seg.end_ea):
            flags = idc.get_full_flags(ea)
            
            # 必须是数据
            if not idc.is_data(flags):
                continue
            
            # 跳过字符串字面量（已有export_strings导出）
            if ida_bytes.is_strlit(flags):
                continue
                
            # 检查是否有名字
            name = ida_name.get_name(ea)
            if not name:
                continue
            
            # 获取大小
            size = ida_bytes.get_item_size(ea)
            
            # 生成内容
            lines = []
            
            # 1. 基本信息
            lines.append(f"Variable: {name}")
            lines.append(f"Address:  {hex(ea)}")
            lines.append(f"Segment:  {seg_name}")
            lines.append(f"Size:     {size} bytes")
            
            # 获取类型
            try:
                type_str = idc.get_type(ea)
                if type_str:
                    lines.append(f"Type:     {type_str}")
            except:
                pass
            
            lines.append("-" * 20)
            lines.append("")
            
            # 2. 定义处反汇编
            disasm = idc.GetDisasm(ea)
            lines.append(f"Definition:")
            lines.append(f"{seg_name}:{hex(ea)} {disasm}")
            
            # 注释
            cmt = idc.get_cmt(ea, 0)
            if cmt:
                lines.append(f"; {cmt}")
            rpt_cmt = idc.get_cmt(ea, 1)
            if rpt_cmt:
                lines.append(f"; {rpt_cmt}")
            lines.append("")
            
            # 3. 初始数据 (Hexdump)
            # 如果是已加载的数据段
            if idc.is_loaded(ea) and size > 0:
                lines.append("[*] Initial Data:")
                dump_size = min(size, 256) # 限制显示256字节
                data = ida_bytes.get_bytes(ea, dump_size)
                if data:
                    hex_str = " ".join([f"{b:02X}" for b in data])
                    ascii_str = "".join([chr(b) if 32 <= b <= 126 else "." for b in data])
                    
                    # 简单的格式化
                    lines.append(f"    Hex: {hex_str[:48]}...")
                    lines.append(f"    Str: {ascii_str[:16]}...")
                lines.append("")
            
            # 4. 代码使用上下文
            context_lines = get_code_context(ea, name)
            lines.extend(context_lines)
            
            # 5. 原始交叉引用列表 (保留作为参考)
            lines.append("[*] All References (Address only):")
            for ref in idautils.DataRefsTo(ea):
                func = ida_funcs.get_func(ref)
                if func:
                    func_name = get_better_function_name(func.start_ea)
                    offset = ref - func.start_ea
                    ref_str = f"{func_name}+{hex(offset)}"
                else:
                    ref_str = hex(ref)
                lines.append(f"    {seg_name}:{hex(ea)} DATA XREF: {ref_str}")
            
            # 生成文件名: Name@Address_Size.txt
            safe_name = re.sub(r'[\\/*?:"<>|]', '_', name)
            safe_name = safe_name.replace(' ', '_')
            
            if len(safe_name) > 100:
                safe_name = safe_name[:50] + "..." + safe_name[-40:]
            
            filename = f"{safe_name}@{hex(ea)}_{size}.txt"
            
            # 写入文件
            try:
                with open(os.path.join(vars_dir, filename), 'w', encoding='utf-8') as f:
                    f.write('\n'.join(lines))
                
                count += 1
                exported_list.append((hex(ea), name, size, filename))
                
                if count % 100 == 0:
                    print(f"    Exported {count} global variables...")
            except Exception as e:
                print(f"[!] Error exporting global var {name} at {hex(ea)}: {e}")
                
    # 写入索引文件
    index_path = os.path.join(vars_dir, "index.csv")
    try:
        with open(index_path, 'w', encoding='utf-8') as f:
            f.write("Address,Name,Size,Filename\n")
            for item in exported_list:
                f.write(f"{item[0]},{item[1]},{item[2]},{item[3]}\n")
    except Exception as e:
        print(f"[!] Error writing index file: {e}")
            
    print(f"[*] Global Variables Summary:")
    print(f"    Total exported: {count}")
    print(f"    Index saved to: {index_path}")

def export_decompiled_functions(export_dir):
    """导出反编译函数，跳过库函数，使用反编译窗口的原始函数名"""
    decompile_dir = os.path.join(export_dir, "decompile")
    ensure_dir(decompile_dir)
    
    exported_funcs = 0
    
    # 获取所有用户函数
    functions = get_all_functions()
    total_funcs = len(functions)
    
    if total_funcs == 0:
        print("[!] No user functions found to decompile!")
        return
    
    if not hexrays_available():
        print("[!] Hex-Rays decompiler is not available!")
        return

    try:
        ida_auto.auto_wait()
    except Exception:
        pass

    _consume_crash_marker_into_blacklist(export_dir)
    _load_hexrays_blacklist(export_dir)

    print(f"[*] Processing {total_funcs} user functions...")
    
    # 处理所有函数
    for i, func in enumerate(functions):
        try:
            if int(func) in _HEXRAYS_BLACKLIST or int(normalize_decompile_ea(int(func))) in _HEXRAYS_BLACKLIST:
                continue

            # 获取函数对象
            func_obj = ida_funcs.get_func(func)
            if not func_obj:
                continue
            
            # 尝试反编译
            try:
                cfunc = safe_decompile(func, export_dir)
                if cfunc is None:
                    continue

                try:
                    # 从反编译结果中获取函数名（使用反编译窗口显示的原始函数名）
                    func_name = get_better_function_name(func, cfunc, export_dir)

                    # 获取清理后的伪代码文本
                    pseudocode_text = get_decompiled_text(cfunc, export_dir, func)
                    if not pseudocode_text or not pseudocode_text.strip():
                        continue

                    # 获取调用关系
                    callers = get_callers(func)
                    callees = get_callees(func)

                    # 准备输出内容
                    output_lines = []
                    output_lines.append("/*")
                    output_lines.append(" * Function: {}".format(func_name))
                    output_lines.append(" * Address: {}".format(hex(func)))
                    output_lines.append(" * Callers: {}".format(format_address_list(callers) if callers else "none"))
                    output_lines.append(" * Callees: {}".format(format_address_list(callees) if callees else "none"))
                    output_lines.append(" */")
                    output_lines.append("")
                    output_lines.append(pseudocode_text)

                    # 生成文件名并保存
                    output_filename = generate_filename(func_name, func)
                    output_path = os.path.join(decompile_dir, output_filename)

                    with open(output_path, 'w', encoding='utf-8', errors='replace') as f:
                        f.write('\n'.join(output_lines))

                    exported_funcs += 1

                    # 每20个函数打印一次进度
                    if exported_funcs % 20 == 0:
                        print(f"[+] Exported {exported_funcs}/{total_funcs} functions...")
                finally:
                    _clear_hexrays_marker(export_dir)
                    
            except ida_hexrays.DecompilationFailure as e:
                # 跳过反编译失败但非关键的函数
                _clear_hexrays_marker(export_dir)
                pass
            except Exception as e:
                # 跳过其他非关键错误
                _clear_hexrays_marker(export_dir)
                pass
                
        except Exception as e:
            # 跳过一般异常
            pass
    
    print("\n[*] Decompilation Summary:")
    print(f"    User functions found: {total_funcs}")
    print(f"    Successfully exported: {exported_funcs}")
    print(f"    Failed or skipped: {total_funcs - exported_funcs}")

class myForm(QtWidgets.QDialog):
    def __init__(self, parent=None):
        super(myForm, self).__init__(parent)

    def selectDir(self):
        dir_path = QtWidgets.QFileDialog.getExistingDirectory(self, 'Select a directory')
        return dir_path

class traceNatives(plugin_t):
    flags = PLUGIN_PROC
    comment = "FuncExporter"
    help = ""
    wanted_name = "FuncExporter"
    wanted_hotkey = ""

    def init(self):
        print("FuncExport(v2.0) plugin has been loaded.")
        print("Original author: https://github.com/jitcor")
        return PLUGIN_OK
    
    def run(self, arg):
        global _EXPORT_DIR
        so_name = getSoName()
        form = myForm()
        dir_path = form.selectDir()
        
        if not dir_path:
            print("[!] No directory selected, export cancelled.")
            return
        
        # 创建导出目录
        save_path = os.path.join(dir_path, f"{so_name.split('.')[0]}_export")
        ensure_dir(save_path)
        _EXPORT_DIR = save_path
        _consume_crash_marker_into_blacklist(save_path)
        _load_hexrays_blacklist(save_path)
        
        print(f"[+] Export directory: {save_path}")
        print("")

        try:
            ida_auto.auto_wait()
        except Exception:
            pass
        
        # 检查Hex-Rays是否可用
        try:
            if not hexrays_available():
                print("[!] Hex-Rays decompiler is not available!")
                print("[!] Other data will still be exported, but no decompilation.")
                has_hexrays = False
            else:
                has_hexrays = True
                print("[+] Hex-Rays decompiler initialized")
        except Exception as e:
            print(f"[!] Error initializing Hex-Rays: {e}")
            has_hexrays = False
        print("")
        
        # 导出字符串
        print("[*] Exporting strings...")
        try:
            export_strings(save_path)
        except Exception as e:
            print(f"[!] Error exporting strings: {e}")
        print("")
        
        # 导出导入表
        print("[*] Exporting imports...")
        try:
            export_imports(save_path)
        except Exception as e:
            print(f"[!] Error exporting imports: {e}")
        print("")
        
        # 导出导出表
        print("[*] Exporting exports...")
        try:
            export_exports(save_path)
        except Exception as e:
            print(f"[!] Error exporting exports: {e}")
        print("")
        
        # 导出内存
        print("[*] Exporting memory...")
        try:
            export_memory(save_path)
        except Exception as e:
            print(f"[!] Error exporting memory: {e}")
        print("")
        
        # 导出全局变量
        try:
            export_global_vars(save_path)
        except Exception as e:
            print(f"[!] Error exporting global variables: {e}")
        print("")
        
        # 导出反编译函数（如果有Hex-Rays）
        if has_hexrays:
            print("[*] Exporting decompiled functions...")
            try:
                export_decompiled_functions(save_path)
            except Exception as e:
                print(f"[!] Error exporting decompiled functions: {e}")
        else:
            print("[!] Skipping decompilation (Hex-Rays not available)")
        
        print("")
        print("=" * 60)
        print("[+] Export completed!")
        print(f"    Output directory: {save_path}")
        print("=" * 60)

    def term(self):
        pass

def PLUGIN_ENTRY():
    return traceNatives()
