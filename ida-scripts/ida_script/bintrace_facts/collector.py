import datetime

import idaapi
import ida_funcs
import ida_name
import ida_segment
import ida_xref
import ida_auto
import ida_nalt
import ida_kernwin
import idautils

from .db import FactsDB

def _hexrays_available() -> bool:
    try:
        import ida_hexrays
        return bool(ida_hexrays.init_hexrays_plugin())
    except Exception:
        return False


def _log(msg: str):
    try:
        ida_kernwin.msg(f"[bintrace_facts] {msg}\n")
    except Exception:
        pass


def _seg_name(ea: int) -> str:
    seg = ida_segment.getseg(ea)
    if not seg:
        return ""
    try:
        return ida_segment.get_segm_name(seg)
    except Exception:
        return ""


def _has_any_flag(value: int, mask: int) -> bool:
    try:
        return (int(value) & int(mask)) != 0
    except Exception:
        return False


def _is_probably_library_function(fid: int, name: str, seg: str, flags: int) -> bool:
    lib_mask = int(getattr(idaapi, "FUNC_LIB", 0)) | int(getattr(idaapi, "FUNC_THUNK", 0))
    if _has_any_flag(flags, lib_mask):
        return True

    seg_l = (seg or "").lower()
    if seg_l.startswith(".plt") or seg_l in {".idata", "extern", "import", ".got", ".got.plt"}:
        return True

    nm = (name or "").lower()
    if nm.startswith(("__imp_", "imp_", "j_", "plt_")):
        return True

    if nm in {"_init", "_fini", "__libc_start_main", "start", "__start"}:
        return True

    return False


class FactsCollector:
    def __init__(self, db: FactsDB):
        self.db = db

    def collect_meta(self):
        # best-effort meta
        try:
            self.db.upsert_meta("image_base", hex(idaapi.get_imagebase()))
        except Exception:
            pass
        try:
            self.db.upsert_meta("input_file", ida_nalt.get_input_file_path() or "")
        except Exception:
            pass
        try:
            self.db.upsert_meta("idb_path", idaapi.get_path(idaapi.PATH_TYPE_IDB) or "")
        except Exception:
            pass
        self.db.upsert_meta("exported_at", datetime.datetime.utcnow().isoformat() + "Z")
        self.db.upsert_meta("hexrays", "1" if _hexrays_available() else "0")
        self.db.upsert_meta("export_mode", "facts_only")
        self.db.upsert_meta("filter_lib_functions", "1")

    def wait_analysis(self):
        # Ensure auto-analysis is finished for better decompile accuracy
        try:
            ida_auto.auto_wait()
        except Exception:
            pass

    def collect_functions(self) -> dict:
        funcs = {}
        for f_ea in idautils.Functions():
            f = ida_funcs.get_func(f_ea)
            if not f:
                continue
            fid = int(f.start_ea)
            name = (
                ida_name.get_name(f.start_ea)
                or ida_funcs.get_func_name(f.start_ea)
                or ("sub_%x" % fid)
            )
            flags = int(f.flags)
            seg = _seg_name(f.start_ea)
            if _is_probably_library_function(fid, name, seg, flags):
                continue
            meta = {
                "fid": fid,
                "start": int(f.start_ea),
                "end": int(f.end_ea),
                "name": name,
                "seg": seg,
                "flags": flags,
            }
            funcs[fid] = meta
            self.db.upsert_function(
                fid, meta["start"], meta["end"], meta["name"], meta["seg"], meta["flags"], hex(fid)
            )
        return funcs

    def collect_imports(self):
        # Enumerate imports via ida_nalt (stable across versions)
        try:
            qty = ida_nalt.get_import_module_qty()
        except Exception:
            return

        for i in range(qty):
            modname = ida_nalt.get_import_module_name(i) or ""

            def _cb(ea, name, ord_):
                try:
                    if name:
                        nm = str(name)
                        self.db.upsert_import(int(ea), nm, str(modname))
                except Exception:
                    pass
                return True

            try:
                ida_nalt.enum_import_names(i, _cb)
            except Exception:
                continue

    def collect_calls(self, funcs: dict):
        caller_fids = set(int(x) for x in funcs.keys())
        for caller_fid in caller_fids:
            for ea in idautils.FuncItems(caller_fid):
                if not idaapi.is_call_insn(ea):
                    continue

                to = ida_xref.get_first_fcref_from(ea)
                if to != idaapi.BADADDR:
                    callee = ida_funcs.get_func(to)
                    if callee and int(callee.start_ea) in caller_fids:
                        self.db.insert_call(
                            int(caller_fid),
                            int(callee.start_ea),
                            None,
                            int(ea),
                            "direct",
                        )
                else:
                    self.db.insert_call(int(caller_fid), None, None, int(ea), "indirect")
