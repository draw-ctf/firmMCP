from typing import Dict, Any, List, Optional

def pack_function_context(store, fid: int, prefer: str = "pseudo") -> Dict[str, Any]:
    meta = store.get_function(fid) or {"fid": fid, "name": None}
    code = store.get_code(fid)
    callers = store.get_callers(fid)
    callees = store.get_callees(fid)

    pseudo = code.get("pseudo") or ""
    asm = code.get("asm") or ""

    if prefer == "pseudo" and pseudo:
        chosen = pseudo
        chosen_kind = "pseudocode"
    elif asm:
        chosen = asm
        chosen_kind = "asm"
    else:
        chosen = ""
        chosen_kind = "none"

    return {
        "function": meta,
        "code": {"kind": chosen_kind, "text": chosen, "updated_at": code.get("updated_at")},
        "neighbors": {
            "callers": callers,  # includes callsite_ea and kind
            "callees": callees,
        },
    }

def pack_paths_context(store, paths: List[List[int]], prefer: str = "pseudo", max_funcs: int = 50) -> Dict[str, Any]:
    # Flatten unique fids in paths (cap for safety)
    uniq = []
    seen = set()
    for p in paths:
        for fid in p:
            if fid not in seen:
                seen.add(fid)
                uniq.append(fid)
            if len(uniq) >= max_funcs:
                break
        if len(uniq) >= max_funcs:
            break

    contexts = [pack_function_context(store, fid, prefer=prefer) for fid in uniq]
    return {"paths": paths, "contexts": contexts}
