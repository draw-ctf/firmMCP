import sqlite3
from typing import Optional, Iterable

class Store:
    def __init__(self, db_path: str):
        self.db_path = db_path
        self.conn = sqlite3.connect(db_path)
        self.conn.row_factory = sqlite3.Row

    def close(self):
        self.conn.close()

    # --- functions ---
    def get_function(self, fid: int):
        cur = self.conn.execute("SELECT * FROM functions WHERE fid=?", (fid,))
        row = cur.fetchone()
        return dict(row) if row else None

    def get_function_by_name(self, name: str):
        cur = self.conn.execute("SELECT * FROM functions WHERE name=?", (name,))
        row = cur.fetchone()
        return dict(row) if row else None

    def list_functions_like(self, pattern: str, limit: int = 50):
        cur = self.conn.execute("SELECT * FROM functions WHERE name LIKE ? LIMIT ?", (pattern, limit))
        return [dict(r) for r in cur.fetchall()]

    # --- calls ---
    def get_callers(self, target_fid: int):
        cur = self.conn.execute(
            "SELECT caller_fid, callsite_ea, kind FROM calls WHERE target_fid=?",
            (target_fid,),
        )
        return [dict(r) for r in cur.fetchall()]

    def get_callees(self, caller_fid: int):
        cur = self.conn.execute(
            "SELECT target_fid, target_name, callsite_ea, kind FROM calls WHERE caller_fid=?",
            (caller_fid,),
        )
        return [dict(r) for r in cur.fetchall()]

    def find_calls_to_name(self, target_name: str):
        cur = self.conn.execute(
            "SELECT caller_fid, callsite_ea, kind FROM calls WHERE target_name=?",
            (target_name,),
        )
        return [dict(r) for r in cur.fetchall()]

    # --- code cache ---
    def get_code(self, fid: int):
        cur = self.conn.execute("SELECT pseudo, asm, updated_at FROM code_cache WHERE fid=?", (fid,))
        row = cur.fetchone()
        return dict(row) if row else {"pseudo": "", "asm": "", "updated_at": None}
