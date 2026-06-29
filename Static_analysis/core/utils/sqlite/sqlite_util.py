#!/usr/bin/env python3
"""
SQLite数据库工具类
提供函数调用关系查询等功能
"""

import sqlite3
import os
from pathlib import Path
from typing import List, Dict, Optional


class SQLiteUtil:
    """SQLite数据库工具类"""

    def __init__(self, db_path: Optional[str] = None):
        if db_path is None:
            project_root = Path(__file__).parent.parent.parent.parent
            db_path = project_root / "data" / "facts.sqlite"

        self.db_path = str(db_path)
        if not os.path.exists(self.db_path):
            raise FileNotFoundError(f"数据库文件不存在: {self.db_path}")

    def get_connection(self) -> sqlite3.Connection:
        return sqlite3.connect(self.db_path)

    def get_callers_by_function_name(self, function_name: str) -> List[Dict]:
        conn = self.get_connection()
        cursor = conn.cursor()

        try:
            query = """
            SELECT 
                f_caller.fid as caller_fid,
                f_caller.name as caller_name,
                f_caller.start as caller_start,
                f_caller.end as caller_end,
                c.callsite_ea,
                c.kind
            FROM calls c
            JOIN functions f_caller ON c.caller_fid = f_caller.fid
            WHERE c.target_name = ? OR 
                  (c.target_fid IS NOT NULL AND c.target_fid IN 
                   (SELECT fid FROM functions WHERE name = ?))
            """

            cursor.execute(query, (function_name, function_name))
            results = cursor.fetchall()

            callers = []
            for row in results:
                caller = {
                    "caller_fid": row[0],
                    "caller_name": row[1],
                    "caller_start": row[2],
                    "caller_end": row[3],
                    "callsite_ea": row[4],
                    "call_kind": row[5],
                }
                callers.append(caller)

            return callers

        finally:
            conn.close()

    def get_callers_by_function_address(self, function_address: int) -> List[Dict]:
        conn = self.get_connection()
        cursor = conn.cursor()

        try:
            cursor.execute(
                "SELECT fid, name FROM functions WHERE start = ?", (function_address,)
            )
            function_info = cursor.fetchone()

            if not function_info:
                return []

            function_fid, function_name = function_info

            query = """
            SELECT 
                f_caller.fid as caller_fid,
                f_caller.name as caller_name,
                f_caller.start as caller_start,
                f_caller.end as caller_end,
                c.callsite_ea,
                c.kind
            FROM calls c
            JOIN functions f_caller ON c.caller_fid = f_caller.fid
            WHERE c.target_fid = ? OR c.target_name = ?
            """

            cursor.execute(query, (function_fid, function_name))
            results = cursor.fetchall()

            callers = []
            for row in results:
                caller = {
                    "caller_fid": row[0],
                    "caller_name": row[1],
                    "caller_start": row[2],
                    "caller_end": row[3],
                    "callsite_ea": row[4],
                    "call_kind": row[5],
                }
                callers.append(caller)

            return callers

        finally:
            conn.close()

    def get_callees_by_function_name(self, function_name: str) -> List[Dict]:
        conn = self.get_connection()
        cursor = conn.cursor()

        try:
            cursor.execute("SELECT fid FROM functions WHERE name = ?", (function_name,))
            function_info = cursor.fetchone()

            if not function_info:
                return []

            function_fid = function_info[0]

            query = """
            SELECT 
                c.target_fid,
                c.target_name,
                f_callee.name as callee_name,
                f_callee.start as callee_start,
                f_callee.end as callee_end,
                c.callsite_ea,
                c.kind
            FROM calls c
            LEFT JOIN functions f_callee ON c.target_fid = f_callee.fid
            WHERE c.caller_fid = ?
            """

            cursor.execute(query, (function_fid,))
            results = cursor.fetchall()

            callees = []
            for row in results:
                callee = {
                    "target_fid": row[0],
                    "target_name": row[1],
                    "callee_name": row[2],
                    "callee_start": row[3],
                    "callee_end": row[4],
                    "callsite_ea": row[5],
                    "call_kind": row[6],
                }
                callees.append(callee)

            return callees

        finally:
            conn.close()

    def get_function_by_name(self, function_name: str) -> Optional[Dict]:
        conn = self.get_connection()
        cursor = conn.cursor()

        try:
            cursor.execute(
                """
                SELECT fid, start, end, name, seg, flags 
                FROM functions 
                WHERE name = ?
            """,
                (function_name,),
            )

            result = cursor.fetchone()
            if result:
                return {
                    "fid": result[0],
                    "start": result[1],
                    "end": result[2],
                    "name": result[3],
                    "seg": result[4],
                    "flags": result[5],
                }
            return None

        finally:
            conn.close()

    def get_function_by_address(self, address: int) -> Optional[Dict]:
        conn = self.get_connection()
        cursor = conn.cursor()

        try:
            cursor.execute(
                """
                SELECT fid, start, end, name, seg, flags 
                FROM functions 
                WHERE start = ?
            """,
                (address,),
            )

            result = cursor.fetchone()
            if result:
                return {
                    "fid": result[0],
                    "start": result[1],
                    "end": result[2],
                    "name": result[3],
                    "seg": result[4],
                    "flags": result[5],
                }
            return None

        finally:
            conn.close()

    def search_functions_by_pattern(self, pattern: str) -> List[Dict]:
        conn = self.get_connection()
        cursor = conn.cursor()

        try:
            cursor.execute(
                """
                SELECT fid, start, end, name, seg, flags 
                FROM functions 
                WHERE name LIKE ?
            """,
                (f"%{pattern}%",),
            )

            results = cursor.fetchall()
            functions = []
            for row in results:
                functions.append(
                    {
                        "fid": row[0],
                        "start": row[1],
                        "end": row[2],
                        "name": row[3],
                        "seg": row[4],
                        "flags": row[5],
                    }
                )

            return functions

        finally:
            conn.close()

    def get_all_functions(self) -> List[Dict]:
        conn = self.get_connection()
        cursor = conn.cursor()

        try:
            cursor.execute(
                """
                SELECT fid, start, end, name, seg, flags 
                FROM functions 
                ORDER BY start
            """
            )

            results = cursor.fetchall()
            functions = []
            for row in results:
                functions.append(
                    {
                        "fid": row[0],
                        "start": row[1],
                        "end": row[2],
                        "name": row[3],
                        "seg": row[4],
                        "flags": row[5],
                    }
                )

            return functions

        finally:
            conn.close()

    def get_call_graph(self, max_depth: int = 3) -> Dict:
        conn = self.get_connection()
        cursor = conn.cursor()

        try:
            functions = self.get_all_functions()

            call_graph = {}
            for func in functions:
                call_graph[func["name"]] = {
                    "function_info": func,
                    "callees": self.get_callees_by_function_name(func["name"]),
                    "callers": self.get_callers_by_function_name(func["name"]),
                }

            return call_graph

        finally:
            conn.close()


def main():
    util = SQLiteUtil()

    print("SQLite工具类演示")
    print("=" * 60)

    all_functions = util.get_all_functions()
    print(f"数据库中共有 {len(all_functions)} 个函数")

    print("\n前5个函数:")
    for i, func in enumerate(all_functions[:5]):
        print(f"{i + 1}. {func['name']} (0x{func['start']:x}-0x{func['end']:x})")

    if all_functions:
        sample_function = all_functions[0]["name"]
        print(f"\n查询函数 '{sample_function}' 的调用关系:")

        callers = util.get_callers_by_function_name(sample_function)
        print(f"调用者数量: {len(callers)}")


if __name__ == "__main__":
    main()

