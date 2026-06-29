import os
import idaapi
import ida_kernwin

from .db import FactsDB
from .collector import FactsCollector
from .decompiler import hexrays_available

PLUGIN_NAME = "BinTrace Facts"
PLUGIN_HOTKEY = ""
PLUGIN_COMMENT = "Export program facts (functions/calls) to SQLite"
PLUGIN_HELP = "Exports facts to SQLite for external analysis"

def _ask_db_path(default_name="facts.sqlite"):
    try:
        idb_path = idaapi.get_path(idaapi.PATH_TYPE_IDB) or ""
        base = os.path.dirname(idb_path) if idb_path else os.getcwd()
        suggested = os.path.join(base, default_name)
    except Exception:
        suggested = default_name

    return ida_kernwin.ask_file(True, suggested, "Select output SQLite DB")

def _ask_cache_mode():
    # 0: none, 1: current, 2: all
    return ida_kernwin.ask_buttons(
        "No (facts only)",
        "Yes (current function)",
        "Yes (ALL functions, slow)",
        0,
        "Also build code cache (pseudocode/asm)?"
    )

class _Actions:
    @staticmethod
    def export_facts():
        db_path = _ask_db_path()
        if not db_path:
            return

        db = FactsDB(db_path)
        try:
            col = FactsCollector(db)
            col.wait_analysis()
            col.collect_meta()
            funcs = col.collect_functions()
            col.collect_imports()
            col.collect_calls(funcs)

            # Optional: build code cache
            cache_choice = _ask_cache_mode()
            prefer_pseudo = hexrays_available()
            if not prefer_pseudo:
                ida_kernwin.msg("[bintrace_facts] Hex-Rays not available; pseudocode cache will be empty.\n")
            also_asm = True

            if cache_choice == 1:
                f = idaapi.get_func(idaapi.get_screen_ea())
                if f:
                    col.build_code_cache_for_fids([int(f.start_ea)], prefer_pseudo=prefer_pseudo, also_asm=also_asm)
            elif cache_choice == 2:
                col.build_code_cache_all(funcs, prefer_pseudo=prefer_pseudo, also_asm=also_asm)

            db.conn.commit()
            ida_kernwin.info(
                f"Exported facts to:\n{db_path}\n"
                f"Functions: {len(funcs)}\n"
                f"Hex-Rays available: {'YES' if hexrays_available() else 'NO'}\n"
                f"Tip: if pseudocode is empty, check you have a Hex-Rays decompiler for this architecture."
            )
        finally:
            db.close()

    @staticmethod
    def cache_current():
        db_path = _ask_db_path()
        if not db_path:
            return
        f = idaapi.get_func(idaapi.get_screen_ea())
        if not f:
            ida_kernwin.warning("No function at current address.")
            return

        db = FactsDB(db_path)
        try:
            col = FactsCollector(db)
            col.wait_analysis()
            col.collect_meta()
            col.collect_functions()  # ensure function exists in DB
            prefer_pseudo = hexrays_available()
            if not prefer_pseudo:
                ida_kernwin.msg("[bintrace_facts] Hex-Rays not available; pseudocode cache will be empty.\n")
            col.build_code_cache_for_fids([int(f.start_ea)], prefer_pseudo=prefer_pseudo, also_asm=True)
            db.conn.commit()
            ida_kernwin.info(
                f"Cached code for function 0x{int(f.start_ea):x} into:\n{db_path}\n"
                f"Hex-Rays available: {'YES' if hexrays_available() else 'NO'}"
            )
        finally:
            db.close()

    @staticmethod
    def cache_all():
        db_path = _ask_db_path()
        if not db_path:
            return

        db = FactsDB(db_path)
        try:
            col = FactsCollector(db)
            col.wait_analysis()
            col.collect_meta()
            funcs = col.collect_functions()
            prefer_pseudo = hexrays_available()
            if not prefer_pseudo:
                ida_kernwin.msg("[bintrace_facts] Hex-Rays not available; pseudocode cache will be empty.\n")
            col.build_code_cache_all(funcs, prefer_pseudo=prefer_pseudo, also_asm=True)
            db.conn.commit()
            ida_kernwin.info(
                f"Cached code for ALL functions into:\n{db_path}\n"
                f"Functions: {len(funcs)}\n"
                f"Hex-Rays available: {'YES' if hexrays_available() else 'NO'}"
            )
        finally:
            db.close()

class BinTraceFactsPlugin(idaapi.plugin_t):
    flags = idaapi.PLUGIN_KEEP
    comment = PLUGIN_COMMENT
    help = PLUGIN_HELP
    wanted_name = PLUGIN_NAME
    wanted_hotkey = PLUGIN_HOTKEY

    def init(self):
        return idaapi.PLUGIN_OK

    def run(self, arg):
        choice = ida_kernwin.ask_buttons(
            "Export facts to SQLite…",
            "Build code cache for current function",
            "Build code cache for all functions…",
            0,
            "BinTrace Facts - Choose an action:"
        )

        if choice == -1:
            return
        elif choice == 0:
            _Actions.export_facts()
        elif choice == 1:
            _Actions.cache_current()
        elif choice == 2:
            _Actions.cache_all()

    def term(self):
        pass

def PLUGIN_ENTRY():
    return BinTraceFactsPlugin()
