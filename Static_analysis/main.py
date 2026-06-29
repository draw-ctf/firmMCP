"""主程序层 - 迭代式伪代码危险函数识别系统 v2.2 (SQLite集成)"""

import os
import sys
import argparse
import json
from pathlib import Path
from typing import Any, Dict, List, Optional, Tuple

# 加载环境变量
from dotenv import load_dotenv
load_dotenv()

# 添加项目根目录到路径（优先插入）
ROOT_DIR = Path(__file__).resolve().parent
sys.path.insert(0, str(ROOT_DIR))

from core.clients.modelscope_llm_client import ModelScopeLLM
from core.clients.suanli_llm_client import SuanliLLM
from core.clients.aiping_llm_client import AipingLLM
from core.clients.zhipu_llm_client import ZhipuLLM
from core.utils.sqlite.sqlite_util import SQLiteUtil

# 导入重构后的模块
from core.analyzer.iterative_pseudo_analyzer import IterativePseudoAnalyzer
from core.report_generator.analysis_report_generator import AnalysisReportGenerator

# 导入工具模块
from core.models.data_models import GoFinding
from core.utils.scan_util import (
    get_default_go_scanner_exe,
    get_default_rules_dir,
    run_go_scan,
    run_semgrep_scan,
    merge_findings,
    compute_vulnerability_priority,
    group_findings_by_path,
)
from core.utils.result_util import (
    triage_batch_per_file,
    is_hardcoded_command_injection_finding,
    to_finding_dict,
    finalize_single_result,
    finalize_results,
    build_batch_prompt,
)
from core.utils.common_util import (
    read_text_file,
    severity_rank,
    extract_window,
    is_hardcoded_command_call,
)


def _init_llm(
    model: str,
    provider: str = "modelscope",
    llm_url: Optional[str] = None,
    api_key: Optional[str] = None,
    verify_ssl: bool = False,
) -> Any:
    print("\n[初始化] LLM客户端...")
    provider = str(provider or "").strip().lower()
    if model == "deepseek-ai/DeepSeek-R1-Distill-Qwen-32B":
        if provider in {"suanli"}:
            model = "free:QwQ-32B"
        elif provider in {"aiping"}:
            model = "DeepSeek-V3.2"
    elif model == "Qwen3-32B":
        if provider in {"aiping"}:
            model = "Qwen3-32B"
    
    if provider in {"modelscope", "ms"}:
        llm = ModelScopeLLM(
            api_key=api_key,
            model=model,
            temperature=0.2,
            max_tokens=4096,
            url=llm_url or "https://api-inference.modelscope.cn/v1/chat/completions",
            verify_ssl=verify_ssl,
        )
    elif provider in {"suanli"}:
        llm = SuanliLLM(
            api_key=api_key,
            model=model,
            temperature=0.2,
            max_tokens=4096,
            url=llm_url or "https://api.suanli.cn/v1/chat/completions",
            verify_ssl=verify_ssl,
        )
    elif provider in {"aiping"}:
        llm = AipingLLM(
            api_key=api_key,
            base_url=llm_url or "https://aiping.cn/api/v1",
            model=model,
            temperature=0.2,
            max_tokens=4096,
            enable_thinking=False,
        )
    elif provider in {"zhipu"}:
        # 当使用zhipu provider时，如果model是默认的deepseek模型，则使用智谱的模型
        if model == "deepseek-ai/DeepSeek-R1-Distill-Qwen-32B":
            model = "glm-4.7-flash"
        llm = ZhipuLLM(
            model=model,
            temperature=0.2,
            max_tokens=4096,
        )
    else:
        raise ValueError(f"unknown llm provider: {provider}")
    # print("  ✓ LLM初始化成功") # 避免GBK编码错误
    print("  [OK] LLM初始化成功")
    return llm


def _init_sqlite(db_path: Optional[str]) -> Optional[SQLiteUtil]:
    print("\n[初始化] SQLite工具...")
    sqlite_util = None
    try:
        sqlite_util = SQLiteUtil(db_path=db_path) if db_path else SQLiteUtil()
        # print("  ✓ SQLite初始化成功") # 避免GBK编码错误
        print("  [OK] SQLite初始化成功")
    except Exception as e:
        # print(f"  ⚠ SQLite初始化失败: {e}") # 避免GBK编码错误
        print(f"  [WARN] SQLite初始化失败: {e}")
        print("  将继续运行，但无法查询调用关系")
    return sqlite_util


def _build_analyzer(
    pseudo_dir: str,
    llm: Any,
    sqlite_util: Optional[SQLiteUtil],
    context_csv: Optional[str],
    max_iterations: int,
    full_context: bool = False,
    full_context_max_chars: int = 260000,
) -> IterativePseudoAnalyzer:
    return IterativePseudoAnalyzer(
        pseudo_dir=pseudo_dir,
        llm_client=llm,
        sqlite_util=sqlite_util,
        context_csv_path=context_csv,
        max_iterations=max_iterations,
        full_context=bool(full_context),
        full_context_max_chars=int(full_context_max_chars) if full_context_max_chars is not None else 260000,
    )


# 使用 common_util 中的 is_hardcoded_command_call 函数


def main():
    pass


def _format_triage_prompt(file_path: str, entries: List[str]) -> str:
    body = "\n\n".join(entries)
    return f"""
你是一位严谨的安全审计专家。你将收到同一个文件中的多个“疑似危险点”片段（每个点给出行号与局部上下文）。

任务：
1) 逐个点位判断是否真实存在漏洞：TRUE_POSITIVE / FALSE_POSITIVE / NEED_MORE_CONTEXT
2) 必须基于提供的上下文逐字引用证据，不要编造不存在的检查/约束
3) 无罪推定：若无逐字证据链证明可利用漏洞，不得输出 TRUE_POSITIVE
4) TRUE_POSITIVE 仅当你能逐字引用证据同时证明：“外部可控输入 -> 关键参数 -> 危险调用点”，且缺少有效防护
5) evidence 字段必须逐字引用 context 中的行（不要写“推断/可能/猜测”到 evidence）
6) NEED_MORE_CONTEXT：若无法确认关键参数可控/边界/可达/防护，请返回 NEED_MORE_CONTEXT，并在 need 中提出最多 3 个“具体可检索”的实体（caller/callee/global_var/宏/结构体/赋值点等）
7) confidence 必须从集合 {0.1, 0.3, 0.6, 0.85, 0.95} 中选择，并与 verdict 对齐（NEED_MORE_CONTEXT<=0.3，TRUE_POSITIVE>=0.85）
8) system/popen/exec* 优先评估命令/参数注入；free/delete 评估 UAF/Double Free 证据；格式化与拷贝类评估长度/边界与约束

文件：{file_path}

点位列表（每个点位的 context 已含行号）：
{body}

严格只输出一个 JSON 对象（不要其他文字），格式如下：
{{
  "file": "{file_path}",
  "items": [
    {{
      "path": "...",
      "line": 123,
      "check_id": "...",
      "dangerous_func": "...",
      "verdict": "TRUE_POSITIVE|FALSE_POSITIVE|NEED_MORE_CONTEXT",
      "confidence": 0.1|0.3|0.6|0.85|0.95,
      "vulnerability_type": "command_injection|buffer_overflow|format_string|uaf|double_free|other|null",
      "why": "简短原因",
      "evidence": ["逐字引用的关键行（来自context）"],
      "need": [
        {{"type":"caller|callee|global_var","name":"...","reason":"..."}}
      ]
    }}
  ]
}}
""".strip()

class StreamingJSONWriter:
    def __init__(self, filepath, metadata, output_mode="final_only", only_true=False):
        self.filepath = filepath
        self.metadata = metadata
        self.output_mode = output_mode
        self.only_true = only_true
        self.first_item = True
        self.is_jsonl = str(filepath).lower().endswith('.jsonl')
        
        # Initial write
        with open(self.filepath, "w", encoding="utf-8") as f:
            if self.is_jsonl:
                # Write metadata as the first line (special type)
                meta_obj = {"type": "metadata", **self.metadata}
                f.write(json.dumps(meta_obj, ensure_ascii=False) + "\n")
            else:
                f.write("{\n")
                for k, v in self.metadata.items():
                    f.write(f'  "{k}": {json.dumps(v, ensure_ascii=False)},\n')
                f.write('  "results": [\n')
                f.write('  ]\n}') # Initial valid close

    def append(self, triage_result):
        item_to_write = None
        
        if self.output_mode == "final_only":
            item = finalize_single_result(triage_result)
            if item:
                if self.only_true and str(item.get("verdict")).upper() != "TRUE_POSITIVE":
                    return
                item_to_write = item
        else:
            # Full mode
            if self.only_true:
                analysis = triage_result.get("analysis") or {}
                verdict = str(analysis.get("verdict") or "").strip().upper()
                if verdict != "TRUE_POSITIVE":
                    return
            item_to_write = triage_result

        if not item_to_write:
            return

        # Append to file
        try:
            if self.is_jsonl:
                with open(self.filepath, "a", encoding="utf-8") as f:
                    f.write(json.dumps(item_to_write, ensure_ascii=False) + "\n")
            else:
                with open(self.filepath, "r+", encoding="utf-8") as f:
                    # Seek to end
                    f.seek(0, 2)
                    pos = f.tell()
                    
                    # Search backwards for the closing structure "  ]\n}"
                    # It's safer to read a chunk from the end.
                    chunk_size = 50
                    if pos < chunk_size:
                        f.seek(0)
                    else:
                        f.seek(pos - chunk_size)
                    
                    tail = f.read()
                    last_bracket_idx = tail.rfind(']')
                    
                    if last_bracket_idx != -1:
                        # Calculate absolute position of ']'
                        truncate_pos = (pos if pos < chunk_size else pos - chunk_size) + last_bracket_idx
                        f.seek(truncate_pos)
                        
                        if not self.first_item:
                            f.write(",\n")
                        
                        # Write the item
                        # Indent with 4 spaces for array items
                        json_str = json.dumps(item_to_write, ensure_ascii=False, indent=2)
                        # Adjust indentation
                        indented_json_str = json_str.replace("\n", "\n    ")
                        f.write("    " + indented_json_str)
                        
                        # Write closing tags
                        f.write("\n  ]\n}")
                        f.truncate()
                        
                        self.first_item = False
        except Exception as e:
            print(f"Warning: Failed to append to JSON output: {e}")


def main():
    parser = argparse.ArgumentParser(
        description="迭代式伪代码危险函数识别系统 v2.2 (SQLite集成)",
        formatter_class=argparse.RawDescriptionHelpFormatter,
        epilog="""
示例:
  python main.py analyze --pseudo-dir ./pseudo --filename main.c --functions strcpy
  python main.py analyze --pseudo-dir ./pseudo --filename explore@0x401208.c --functions read --target-line 15
  python main.py pipeline --scan-target ../demo --triage-top 20
        """
    )
    sub = parser.add_subparsers(dest="cmd", required=True)

    analyze_p = sub.add_parser("analyze", help="对单个文件/函数做迭代式分析")
    analyze_p.add_argument("--pseudo-dir", required=True, help="伪代码/源代码目录")
    analyze_p.add_argument("--filename", required=True, help="目标文件名")
    analyze_p.add_argument("--functions", required=True, nargs="+", help="危险函数列表")
    analyze_p.add_argument("--target-line", type=int, help="目标行号(可选)")
    analyze_p.add_argument("--context-csv", help="context.csv路径")
    analyze_p.add_argument("--db-path", help="SQLite数据库路径")
    analyze_p.add_argument("--output", help="输出JSON文件路径")
    analyze_p.add_argument("--model", default="deepseek-ai/DeepSeek-R1-Distill-Qwen-32B", help="LLM模型")
    analyze_p.add_argument("--max-iterations", type=int, default=5, help="最大迭代次数")
    analyze_p.add_argument("--full-context", action="store_true", help="全量提交提示词与上下文给模型")
    analyze_p.add_argument("--full-context-max-chars", type=int, default=260000, help="全量上下文最大字符数")

    pipe_p = sub.add_parser("pipeline", help="Go扫描 + LLM裁决的一体化流水线")
    pipe_p.add_argument("--scan-target", required=True, help="扫描目标目录/文件")
    pipe_p.add_argument("--rules-dir", help="规则目录(默认自动探测)")
    pipe_p.add_argument("--scanner", help="Go扫描器路径(默认自动探测 svscan.exe)")
    pipe_p.add_argument("--scan-preset", default="balanced", help="Go扫描预设: quick/balanced/空")
    pipe_p.add_argument("--scan-severity", help="Go扫描最小告警级别: INFO/WARNING/ERROR")
    pipe_p.add_argument("--scan-exclude", help="Go扫描排除规则关键词(逗号分隔)")
    pipe_p.add_argument("--scan-min-score", type=int, default=30, help="Go扫描仅输出 score >= N")
    pipe_p.add_argument("--scan-workers", type=int, default=0, help="Go扫描并发 worker 数(0表示默认)")
    pipe_p.add_argument("--no-semgrep", action="store_true", help="禁用semgrep引擎(仅使用Go扫描器，复杂规则精度降低)")
    pipe_p.add_argument("--pseudo-dir", help="伪代码/源代码目录(默认=scan-target)")
    pipe_p.add_argument("--context-csv", help="context.csv路径")
    pipe_p.add_argument("--db-path", help="SQLite数据库路径")
    pipe_p.add_argument(
        "--llm-provider",
        default="modelscope",
        choices=["modelscope", "suanli", "aiping", "zhipu"],
        help="LLM提供方: modelscope/suanli/aiping/zhipu",
    )
    pipe_p.add_argument(
        "--llm-url",
        default="",
        help="LLM接口地址(可选；默认按provider选择 /v1/chat/completions)",
    )
    pipe_p.add_argument(
        "--llm-api-key",
        default="",
        help="LLM API KEY(可选；推荐用环境变量，如 SUANLI_API_KEY / AIPING_API_KEY)",
    )
    pipe_p.add_argument(
        "--llm-verify-ssl",
        action="store_true",
        help="启用SSL证书校验(默认关闭，兼容自签名/抓包环境)",
    )
    pipe_p.add_argument("--model", default="Qwen3-32B", help="LLM模型名")
    pipe_p.add_argument("--max-iterations", type=int, default=5, help="最大迭代次数")
    pipe_p.add_argument("--full-context", action="store_true", help="全量提交提示词与上下文给模型")
    pipe_p.add_argument("--full-context-max-chars", type=int, default=260000, help="全量上下文最大字符数")
    pipe_p.add_argument("--triage-top", type=int, default=100, help="最多裁决多少条finding")
    pipe_p.add_argument(
        "--triage-mode",
        default="per_finding",
        choices=["per_finding", "batch_per_file"],
        help="裁决模式: per_finding逐条迭代 / batch_per_file按文件批量",
    )
    pipe_p.add_argument("--batch-window", type=int, default=8, help="批量裁决时每个点位上下文窗口行数")
    pipe_p.add_argument("--batch-max-sites", type=int, default=12, help="批量裁决时单次最多包含点位数")
    pipe_p.add_argument("--verify", action="store_true", help="对批量裁决的可疑点再跑迭代验证")
    pipe_p.add_argument("--verify-top", type=int, default=30, help="最多迭代验证多少个可疑点")
    pipe_p.add_argument("--only-dangerous-func", nargs="+", help="仅裁决指定危险函数(可多个)")
    pipe_p.add_argument(
        "--output-mode",
        default="final_only",
        choices=["final_only", "full"],
        help="输出模式: final_only仅最终裁决 / full包含完整过程",
    )
    pipe_p.add_argument("--only-true", action="store_true", help="仅输出 TRUE_POSITIVE 的结果")
    pipe_p.add_argument("--output", help="输出JSON文件路径")
    
    args = parser.parse_args()
    
    if args.cmd == "analyze":
        if not os.path.exists(args.pseudo_dir):
            print(f"错误: 目录不存在 {args.pseudo_dir}")
            return

        try:
            llm = _init_llm(
                args.model,
                provider=getattr(args, "llm_provider", "modelscope"),
                llm_url=(getattr(args, "llm_url", "") or "").strip() or None,
                api_key=(getattr(args, "llm_api_key", "") or "").strip() or None,
                verify_ssl=bool(getattr(args, "llm_verify_ssl", False)),
            )
        except Exception as e:
            print(f"  [ERROR] LLM初始化失败: {e}")
            return

        sqlite_util = _init_sqlite(args.db_path)
        analyzer = _build_analyzer(
            pseudo_dir=args.pseudo_dir,
            llm=llm,
            sqlite_util=sqlite_util,
            context_csv=args.context_csv,
            max_iterations=args.max_iterations,
            full_context=bool(getattr(args, "full_context", False)),
            full_context_max_chars=int(getattr(args, "full_context_max_chars", 260000) or 260000),
        )

        result = analyzer.analyze(
            filename=args.filename,
            dangerous_functions=args.functions,
            target_line=args.target_line,
        )

        AnalysisReportGenerator.print_analysis_report(result)
        if args.output:
            AnalysisReportGenerator.save_analysis_report(result, args.output)
        print("\n分析完成")
        return

    if args.cmd == "pipeline":
        scan_target = os.path.abspath(args.scan_target)
        pseudo_dir = os.path.abspath(args.pseudo_dir or scan_target)
        if not os.path.exists(pseudo_dir):
            print(f"错误: 目录不存在 {pseudo_dir}")
            return

        scanner = args.scanner or get_default_go_scanner_exe()
        if not scanner:
            print("错误: 未找到Go扫描器，请通过 --scanner 指定 svscan.exe 路径")
            return

        rules_dir = args.rules_dir or get_default_rules_dir()
        if not rules_dir:
            print("错误: 未找到规则目录，请通过 --rules-dir 指定")
            return

        try:
            findings = _run_go_scan(
                scanner_path=scanner,
                target=scan_target,
                rules_dir=rules_dir,
                preset=(args.scan_preset or "").strip(),
                severity=(args.scan_severity or "").strip(),
                exclude=(args.scan_exclude or "").strip(),
                min_score=args.scan_min_score,
                workers=args.scan_workers,
            )
        except Exception as e:
            print(f"错误: Go扫描失败: {e}")
            return

        print(f"\n[Go扫描完成] finding数量: {len(findings)}")

        # semgrep 扫描复杂规则
        if not getattr(args, "no_semgrep", False):
            try:
                print("\n[semgrep] 扫描复杂规则...")
                semgrep_findings = run_semgrep_scan(
                    target=scan_target,
                    rules_dir=rules_dir,
                )
                print(f"[semgrep完成] finding数量: {len(semgrep_findings)}")
                findings = merge_findings(findings, semgrep_findings)
                print(f"[合并完成] 总finding数量: {len(findings)}")
            except FileNotFoundError as e:
                print(f"  [WARN] semgrep跳过: {e}")
            except Exception as e:
                print(f"  [WARN] semgrep执行失败，继续使用Go扫描结果: {e}")
        else:
            print("\n[semgrep] 已禁用，仅使用Go扫描结果")

        if args.only_dangerous_func:
            allowed = {s.strip() for s in args.only_dangerous_func if s.strip()}
            findings = [f for f in findings if f.dangerous_func in allowed]

        findings = [f for f in findings if not is_hardcoded_command_injection_finding(f)]

        do_verify = bool(args.verify) or (
            args.triage_mode == "batch_per_file" and args.output_mode == "final_only"
        )

        findings = [f for f in findings if f.path and f.line > 0]
        if args.triage_mode == "per_finding" or do_verify:
            findings = [f for f in findings if f.dangerous_func]
        findings.sort(
            key=lambda f: (
                -compute_vulnerability_priority(f),
                -int(getattr(f, "score", 0) or 0),
                -severity_rank(f.severity),
                f.path,
                f.line,
                f.check_id,
            )
        )
        if args.triage_top and int(args.triage_top) > 0:
            findings = findings[: int(args.triage_top)]

        print(f"\n[扫描完成] finding数量: {len(findings)}")
        if not findings:
            final = {
                "scan_target": scan_target,
                "findings": [],
                "triage": [],
            }
            if args.output:
                with open(args.output, "w", encoding="utf-8") as f:
                    json.dump(final, f, ensure_ascii=False, indent=2)
            return

        try:
            llm = _init_llm(
                args.model,
                provider=getattr(args, "llm_provider", "modelscope"),
                llm_url=(getattr(args, "llm_url", "") or "").strip() or None,
                api_key=(getattr(args, "llm_api_key", "") or "").strip() or None,
                verify_ssl=bool(getattr(args, "llm_verify_ssl", False)),
            )
        except Exception as e:
            print(f"  [ERROR] LLM初始化失败: {e}")
            return

        sqlite_util = _init_sqlite(args.db_path)
        analyzer = _build_analyzer(
            pseudo_dir=pseudo_dir,
            llm=llm,
            sqlite_util=sqlite_util,
            context_csv=args.context_csv,
            max_iterations=args.max_iterations,
            full_context=bool(getattr(args, "full_context", False)),
            full_context_max_chars=int(getattr(args, "full_context_max_chars", 260000) or 260000),
        )

        # Initialize streaming writer
        json_writer = None
        if args.output:
            writer_metadata = {
                "scan_target": scan_target,
                "pseudo_dir": pseudo_dir,
                "scanner": scanner,
                "findings_count": len(findings),
            }
            try:
                json_writer = StreamingJSONWriter(
                    filepath=args.output,
                    metadata=writer_metadata,
                    output_mode=getattr(args, "output_mode", "final_only"),
                    only_true=getattr(args, "only_true", False)
                )
            except Exception as e:
                print(f"Warning: Failed to initialize streaming writer: {e}")

        triage_results: List[Dict[str, Any]] = []
        
        # 并发模式已移除，现在始终使用串行模式
        if args.triage_mode == "batch_per_file":
            grouped = group_findings_by_path(findings)
            triage_results = triage_batch_per_file(
                llm=llm,
                grouped=grouped,
                window=int(args.batch_window),
                max_sites=int(args.batch_max_sites),
            )

            if do_verify:
                suspicious: List[Dict[str, Any]] = []
                for r in triage_results:
                    ba = r.get("batch_analysis") or {}
                    verdict = str(ba.get("verdict") or "").strip().upper()
                    if verdict in {"TRUE_POSITIVE", "NEED_MORE_CONTEXT"}:
                        suspicious.append(r)

                vt = int(args.verify_top)
                if vt > 0:
                    suspicious.sort(
                        key=lambda r: (
                            -compute_vulnerability_priority(
                                GoFinding(
                                    check_id=str((r.get("finding") or {}).get("check_id") or ""),
                                    path=str((r.get("finding") or {}).get("path") or ""),
                                    line=int((r.get("finding") or {}).get("line") or 0),
                                    severity=str((r.get("finding") or {}).get("severity") or ""),
                                    message=str((r.get("finding") or {}).get("message") or ""),
                                    code=str((r.get("finding") or {}).get("code") or ""),
                                    dangerous_func=str((r.get("finding") or {}).get("dangerous_func") or ""),
                                    score=int((r.get("finding") or {}).get("score") or 0),
                                )
                            ),
                            -int(((r.get("finding") or {}).get("score") or 0)),
                            -severity_rank(((r.get("finding") or {}).get("severity") or "")),
                            str((r.get("finding") or {}).get("path") or ""),
                            int((r.get("finding") or {}).get("line") or 0),
                            str((r.get("finding") or {}).get("check_id") or ""),
                        )
                    )
                    suspicious = suspicious[:vt]
                for idx, r in enumerate(suspicious, 1):
                    f = r["finding"]
                    print(
                        f"\n[迭代验证 {idx}/{len(suspicious)}] {f['path']}:{f['line']} {f['dangerous_func']} ({f['check_id']})"
                    )
                    analysis = analyzer.analyze(
                        filename=f["path"],
                        dangerous_functions=[f["dangerous_func"]],
                        target_line=int(f["line"] or 0),
                    )
                    r["analysis"] = analysis
                    # Note: Streaming updates for batch verification is complex as it modifies existing records.
                    # We skip streaming here to avoid duplication or complexity.
        else:
            for idx, f in enumerate(findings, 1):
                print(f"\n[裁决 {idx}/{len(findings)}] {f.path}:{f.line} {f.dangerous_func} ({f.check_id})")
                analysis = analyzer.analyze(
                    filename=f.path,
                    dangerous_functions=[f.dangerous_func],
                    target_line=f.line,
                )
                result_item = {
                    "finding": {
                        "check_id": f.check_id,
                        "path": f.path,
                        "line": f.line,
                        "severity": f.severity,
                        "score": int(getattr(f, "score", 0) or 0),
                        "message": f.message,
                        "code": f.code,
                        "dangerous_func": f.dangerous_func,
                    },
                    "analysis": analysis,
                }
                triage_results.append(result_item)
                
                if json_writer:
                    json_writer.append(result_item)

        final = {
            "scan_target": scan_target,
            "pseudo_dir": pseudo_dir,
            "scanner": scanner,
            "findings_count": len(findings),
            "triage_count": len(triage_results),
            "results": triage_results,
        }

        if args.output:
            if str(args.output).lower().endswith(".jsonl"):
                # JSONL 模式：流式追加已完成，无需再次覆写，仅打印提示
                print(f"\n[OK] 已保存(JSONL流式): {args.output}")
            else:
                # 标准 JSON 模式：覆写文件以确保最终格式（如 verdict_counts）完整且美观
                with open(args.output, "w", encoding="utf-8") as f:
                    if args.output_mode == "final_only":
                        final_results, verdict_counts = finalize_results(triage_results)
                        
                        if getattr(args, "only_true", False):
                            final_results = [r for r in final_results if str(r.get("verdict")).upper() == "TRUE_POSITIVE"]
                        
                        minimal = {
                            "scan_target": scan_target,
                            "pseudo_dir": pseudo_dir,
                            "scanner": scanner,
                            "findings_count": len(findings),
                            "triage_count": len(triage_results),
                            "verdict_counts": verdict_counts,
                            "results": final_results,
                        }
                        json.dump(minimal, f, ensure_ascii=False, indent=2)
                    else:
                        if getattr(args, "only_true", False):
                            filtered_triage = []
                            for r in final["results"]:
                                analysis = r.get("analysis") or {}
                                batch = r.get("batch_analysis") or {}
                                final_src = analysis if isinstance(analysis, dict) and analysis.get("verdict") else batch
                                verdict = str(final_src.get("verdict") or "").strip().upper()
                                if verdict == "TRUE_POSITIVE":
                                    filtered_triage.append(r)
                            final["results"] = filtered_triage
                            final["triage_count"] = len(filtered_triage)

                        json.dump(final, f, ensure_ascii=False, indent=2)
                print(f"\n[OK] 已保存: {args.output}")
        else:
            print("\n[OK] 流水线完成(未写入文件)")
        return


if __name__ == "__main__":
    main()
