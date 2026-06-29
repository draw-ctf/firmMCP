from typing import List, Dict, Any, Optional, Set, Tuple

def backtrace_callers(store, start_fid: int, max_depth: int = 6, max_paths: int = 200) -> List[List[int]]:
    """Return paths like [start, caller1, caller2, ...] (caller direction)."""
    paths: List[List[int]] = []
    stack: List[Tuple[int, List[int]]] = [(start_fid, [start_fid])]
    seen = 0

    while stack and len(paths) < max_paths:
        cur, path = stack.pop()
        if len(path) >= max_depth:
            paths.append(path)
            continue

        callers = store.get_callers(cur)
        # no callers -> terminal path
        if not callers:
            paths.append(path)
            continue

        expanded = False
        for e in callers:
            caller_fid = e["caller_fid"]
            if caller_fid in path:
                continue
            stack.append((caller_fid, path + [caller_fid]))
            expanded = True

        if not expanded:
            paths.append(path)

        seen += 1
        if seen > 100000:  # safety guard
            break

    return paths

def backtrace_callees(store, start_fid: int, max_depth: int = 6, max_paths: int = 200) -> List[List[int]]:
    """Return paths like [start, callee1, callee2, ...] (callee direction)."""
    paths: List[List[int]] = []
    stack: List[Tuple[int, List[int]]] = [(start_fid, [start_fid])]
    seen = 0

    while stack and len(paths) < max_paths:
        cur, path = stack.pop()
        if len(path) >= max_depth:
            paths.append(path)
            continue

        callees = store.get_callees(cur)
        real_callees = [e for e in callees if e.get("target_fid") is not None]
        if not real_callees:
            paths.append(path)
            continue

        expanded = False
        for e in real_callees:
            callee_fid = e["target_fid"]
            if callee_fid in path:
                continue
            stack.append((callee_fid, path + [callee_fid]))
            expanded = True

        if not expanded:
            paths.append(path)

        seen += 1
        if seen > 100000:
            break

    return paths
