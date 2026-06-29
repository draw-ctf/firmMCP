import idaapi
import ida_lines
import ida_kernwin
import idautils
from typing import Optional

def _tag_strip(s: str) -> str:
    try:
        return ida_lines.tag_remove(s)
    except Exception:
        return s

def get_asm(func_ea: int, max_lines: int = 2000) -> str:
    lines = []
    for ea in idautils.FuncItems(func_ea):
        if not idaapi.is_code(idaapi.get_full_flags(ea)):
            continue
        s = idaapi.generate_disasm_line(ea, 0) or ""
        s = _tag_strip(s)
        if s:
            lines.append(s)
        if len(lines) >= max_lines:
            break
    return "\n".join(lines)

def hexrays_available() -> bool:
    try:
        import ida_hexrays
        return bool(ida_hexrays.init_hexrays_plugin())
    except Exception:
        return False

def get_pseudocode(func_ea: int) -> Optional[str]:
    """Return pseudocode text or None.

    Common reasons for None:
      - Hex-Rays not installed / not licensed for this processor
      - DecompilationFailure for this specific function
      - Analysis not finished yet
    """
    try:
        import ida_hexrays
        
        # 详细诊断Hex-Rays状态
        if not ida_hexrays.init_hexrays_plugin():
            ida_kernwin.msg(f"[bintrace_facts] Hex-Rays init failed for function 0x{func_ea:x}\n")
            return None
        else:
            ida_kernwin.msg(f"[bintrace_facts] Hex-Rays available for function 0x{func_ea:x}\n")

        # 检查函数是否存在
        f = idaapi.get_func(func_ea)
        if not f:
            ida_kernwin.msg(f"[bintrace_facts] No function found at address 0x{func_ea:x}\n")
            return None

        try:
            cfunc = ida_hexrays.decompile(func_ea)
        except ida_hexrays.DecompilationFailure as e:
            ida_kernwin.msg(f"[bintrace_facts] DecompilationFailure at 0x{func_ea:x}: {e}\n")
            return None

        if not cfunc:
            ida_kernwin.msg(f"[bintrace_facts] Decompile returned None at 0x{func_ea:x}\n")
            return None

        # 提取伪代码
        out = []
        pseudocode_lines = cfunc.get_pseudocode()
        if not pseudocode_lines:
            ida_kernwin.msg(f"[bintrace_facts] No pseudocode lines at 0x{func_ea:x}\n")
            return None
            
        for sl in pseudocode_lines:
            line = _tag_strip(sl.line)
            if line:
                out.append(line)
        
        text = "\n".join(out).strip()
        if not text:
            ida_kernwin.msg(f"[bintrace_facts] Empty pseudocode after stripping at 0x{func_ea:x}\n")
            return None
            
        ida_kernwin.msg(f"[bintrace_facts] Successfully decompiled function 0x{func_ea:x} ({len(text)} characters)\n")
        return text
        
    except Exception as e:
        ida_kernwin.msg(f"[bintrace_facts] Unexpected error in get_pseudocode at 0x{func_ea:x}: {type(e).__name__}: {e}\n")
        return None