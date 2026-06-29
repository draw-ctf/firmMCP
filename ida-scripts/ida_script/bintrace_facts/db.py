import sqlite3
from .schema import SCHEMA_SQL

class FactsDB:
    def __init__(self, db_path: str):
        self.db_path = db_path
        self.conn = sqlite3.connect(db_path)
        self.conn.execute("PRAGMA journal_mode=WAL;")
        self.conn.executescript(SCHEMA_SQL)
        self.conn.commit()

    def close(self):
        try:
            self.conn.commit()
        finally:
            self.conn.close()

    def upsert_meta(self, key: str, value: str):
        self.conn.execute(
            "INSERT INTO meta(key,value) VALUES(?,?) "
            "ON CONFLICT(key) DO UPDATE SET value=excluded.value",
            (key, value),
        )

    def upsert_function(self, fid: int, start: int, end: int, name: str, seg: str, flags: int, address: str):
        self.conn.execute(
            "INSERT INTO functions(fid,start,end,name,seg,flags,address) VALUES(?,?,?,?,?,?,?) "
            "ON CONFLICT(fid) DO UPDATE SET start=excluded.start,end=excluded.end,name=excluded.name,seg=excluded.seg,flags=excluded.flags,address=excluded.address",
            (fid, start, end, name, seg, flags, address),
        )

    def upsert_import(self, ea: int, name: str, module: str):
        self.conn.execute(
            "INSERT INTO imports(ea,name,module) VALUES(?,?,?) "
            "ON CONFLICT(ea) DO UPDATE SET name=excluded.name,module=excluded.module",
            (ea, name, module),
        )

    def insert_call(self, caller_fid: int, target_fid, target_name, callsite_ea: int, kind: str):
        self.conn.execute(
            "INSERT INTO calls(caller_fid,target_fid,target_name,callsite_ea,kind) VALUES(?,?,?,?,?)",
            (caller_fid, target_fid, target_name, callsite_ea, kind),
        )
