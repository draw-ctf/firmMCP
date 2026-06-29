import argparse
import json
from core.store import Store
from analysis.backtrace import backtrace_callers, backtrace_callees
from analysis.context_pack import pack_paths_context

def _resolve_start(store: Store, start: str) -> int:
    # start can be a name, decimal fid, or hex address
    s = start.strip()
    if s.startswith("0x"):
        return int(s, 16)
    if s.isdigit():
        return int(s, 10)
    row = store.get_function_by_name(s)
    if row:
        return int(row["fid"])
    # try LIKE
    candidates = store.list_functions_like(f"%{s}%", limit=5)
    if candidates:
        return int(candidates[0]["fid"])
    raise SystemExit(f"Cannot resolve start function: {start}")

def main():
    ap = argparse.ArgumentParser(description="Backtrace and context pack from BinTrace Facts SQLite")
    ap.add_argument("--db", required=True, help="Path to facts.sqlite exported from IDA")
    ap.add_argument("--start", required=True, help="Function name, fid (decimal), or address (hex like 0x401000)")
    ap.add_argument("--depth", type=int, default=6)
    ap.add_argument("--max-paths", type=int, default=200)
    ap.add_argument("--mode", choices=["callers", "callees"], default="callers")
    ap.add_argument("--prefer", choices=["pseudo", "asm"], default="pseudo")
    ap.add_argument("--out", required=True, help="Output JSON path")
    args = ap.parse_args()

    store = Store(args.db)
    try:
        start_fid = _resolve_start(store, args.start)
        if args.mode == "callers":
            paths = backtrace_callers(store, start_fid, max_depth=args.depth, max_paths=args.max_paths)
        else:
            paths = backtrace_callees(store, start_fid, max_depth=args.depth, max_paths=args.max_paths)
        report = pack_paths_context(store, paths, prefer=args.prefer)
        report["start"] = {"input": args.start, "fid": start_fid}
        with open(args.out, "w", encoding="utf-8") as f:
            json.dump(report, f, ensure_ascii=False, indent=2)
        print(f"Wrote {args.out} (paths={len(paths)}, contexts={len(report['contexts'])})")
    finally:
        store.close()

if __name__ == "__main__":
    main()
