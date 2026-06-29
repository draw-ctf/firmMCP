import datetime

import idaapi
import ida_funcs
import ida_name
import ida_segment
import ida_xref
import ida_auto
import ida_nalt
import idautils

from .db import FactsDB
from .decompiler import get_asm, get_pseudocode, hexrays_available

def _seg_name(ea: int) -> str:
    seg = ida_segment.getseg(ea)
    if not seg:
        return ""
    try:
        return ida_segment.get_segm_name(seg)
    except Exception:
        return ""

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
        self.db.upsert_meta("hexrays", "1" if hexrays_available() else "0")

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
            name = ida_name.get_name(f.start_ea) or ida_funcs.get_func_name(f.start_ea) or ("sub_%x" % fid)
            flags = int(f.flags)
            seg = _seg_name(f.start_ea)
            meta = {"fid": fid, "start": int(f.start_ea), "end": int(f.end_ea), "name": name, "seg": seg, "flags": flags}
            funcs[fid] = meta
            self.db.upsert_function(fid, meta["start"], meta["end"], meta["name"], meta["seg"], meta["flags"])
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
                        self.db.upsert_import(int(ea), str(name), str(modname))
                except Exception:
                    pass
                return True
            try:
                ida_nalt.enum_import_names(i, _cb)
            except Exception:
                continue

    def collect_calls(self, funcs: dict):
        # Direct calls via fcref_from; indirect calls recorded explicitly.
        for caller_fid in funcs.keys():
            for ea in idautils.FuncItems(caller_fid):
                if not idaapi.is_call_insn(ea):
                    continue

                to = ida_xref.get_first_fcref_from(ea)
                if to != idaapi.BADADDR:
                    callee = ida_funcs.get_func(to)
                    if callee:
                        self.db.insert_call(int(caller_fid), int(callee.start_ea), None, int(ea), "direct")
                    else:
                        nm = ida_name.get_name(to) or hex(int(to))
                        self.db.insert_call(int(caller_fid), None, nm, int(ea), "import_or_ext")
                else:
                    self.db.insert_call(int(caller_fid), None, None, int(ea), "indirect")

    def build_code_cache_for_fids(self, fids, prefer_pseudo: bool = True, also_asm: bool = True):
        now = datetime.datetime.utcnow().isoformat() + "Z"
        for fid in fids:
            pseudo = None
            if prefer_pseudo:
                pseudo = get_pseudocode(fid)
            asm = get_asm(fid) if also_asm else None
            # IMPORTANT: store NULL when missing, not empty string (easier to reason about)
            self.db.upsert_code_cache(int(fid), pseudo, asm, now)

    def build_code_cache_all(self, funcs: dict, prefer_pseudo: bool = True, also_asm: bool = True):
        self.build_code_cache_for_fids(list(funcs.keys()), prefer_pseudo=prefer_pseudo, also_asm=also_asm)
