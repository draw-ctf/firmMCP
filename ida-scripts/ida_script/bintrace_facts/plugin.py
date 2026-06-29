import os
import idaapi
import ida_kernwin

from .db import FactsDB
from .collector import FactsCollector

PLUGIN_NAME = "BinTrace Facts"
PLUGIN_HOTKEY = ""
PLUGIN_COMMENT = "Export program facts (functions/calls) to SQLite (facts only)"
PLUGIN_HELP = "Exports facts to SQLite for external analysis"


def _is_headless():
    """检测是否在无头模式下运行"""
    # 方法1: 环境变量（最可靠）
    if os.environ.get("BINTRACE_HEADLESS", "").lower() in ("1", "true", "yes"):
        return True
    
    # 方法2: 检测 IDA 是否有 GUI
    try:
        # idaq/idaq64 有 GUI，idat/idat64 无 GUI
        import ida_kernwin
        # 如果是文本模式，cvar.batch 可能为 True
        if hasattr(ida_kernwin, 'cvar') and hasattr(ida_kernwin.cvar, 'batch'):
            if ida_kernwin.cvar.batch:
                return True
    except:
        pass
    
    # 方法3: 检查是否能显示 UI
    try:
        import ida_idaapi
        if hasattr(ida_idaapi, 'is_idaq'):
            return not ida_idaapi.is_idaq()
    except:
        pass
    
    return False


def _log(msg):
    """统一日志输出"""
    ida_kernwin.msg(f"[bintrace_facts] {msg}\n")


def _ask_db_path(default_name="facts.sqlite"):
    """获取数据库路径，支持无头模式"""
    try:
        idb_path = idaapi.get_path(idaapi.PATH_TYPE_IDB) or ""
        base = os.path.dirname(idb_path) if idb_path else os.getcwd()
        suggested = os.path.join(base, default_name)
    except Exception:
        suggested = default_name

    if _is_headless():
        db_path = os.environ.get("BINTRACE_DB_PATH", suggested)
        _log(f"Headless mode: using db_path={db_path}")
        return db_path

    return ida_kernwin.ask_file(True, suggested, "Select output SQLite DB")


def _show_info(msg):
    """显示信息，支持无头模式"""
    if _is_headless():
        _log(msg.replace("\n", " | "))
    else:
        ida_kernwin.info(msg)


def _show_warning(msg):
    """显示警告，支持无头模式"""
    if _is_headless():
        _log(f"WARNING: {msg}")
    else:
        ida_kernwin.warning(msg)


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
            col.collect_calls(funcs)

            db.conn.commit()
            _show_info(
                f"Exported facts to:\n{db_path}\n"
                f"Functions: {len(funcs)}"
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
        if _is_headless():
            _log("Running in headless mode")
            _Actions.export_facts()
            return

        _Actions.export_facts()

    def term(self):
        pass


def PLUGIN_ENTRY():
    return BinTraceFactsPlugin()
