import os
import sys
import asyncio
import json
import io
import logging
from contextlib import redirect_stdout, redirect_stderr
from pathlib import Path
from typing import List, Optional, Dict, Any
from mcp.server.fastmcp import FastMCP

# 强制设置标准流编码为 UTF-8
def _force_utf8_stdio():
    for stream_name in ("stdout", "stderr"):
        stream = getattr(sys, stream_name, None)
        if stream is None:
            continue
        try:
            if hasattr(stream, "reconfigure"):
                stream.reconfigure(encoding="utf-8", errors="replace")
                continue
        except Exception:
            pass
        try:
            buffer = getattr(stream, "buffer", None)
            if buffer is not None:
                wrapped = io.TextIOWrapper(buffer, encoding="utf-8", errors="replace", line_buffering=True)
                setattr(sys, stream_name, wrapped)
        except Exception:
            pass


_force_utf8_stdio()

# 配置日志
logging.basicConfig(
    level=logging.INFO,
    format='%(asctime)s - %(name)s - %(levelname)s - %(message)s',
    handlers=[
        logging.StreamHandler(sys.stderr)
    ]
)
logger = logging.getLogger("mcp_server")

# 添加项目根目录到 Python 路径
ROOT_DIR = Path(__file__).resolve().parent
sys.path.insert(0, str(ROOT_DIR))

# 导入现有业务逻辑
from main import (
    _run_go_scan,
    _default_go_scanner_exe,
    _default_rules_dir,
    _init_llm,
    _init_sqlite,
    _build_analyzer,
    _is_hardcoded_command_injection_finding,
    _group_findings_by_path,
    _triage_batch_per_file,
    _finalize_single_result,
    StreamingJSONWriter,
    _vulnerability_priority,
    _severity_rank,
    GoFinding  # Import GoFinding from main where it is defined
)
from core.utils.scan_util import run_semgrep_scan, merge_findings
# from core.models.data_models import GoFinding # Remove incorrect import

# 初始化 MCP Server
mcp = FastMCP("StaticAnalysisMCP")

# 全局状态缓存 (用于保持 LLM 和 SQLite 连接)
class GlobalState:
    def __init__(self):
        self.llm = None
        self.sqlite_util = None
        self.analyzer = None
        self.pseudo_dir = None

state = GlobalState()

def get_or_init_resources(
    pseudo_dir: str, 
    db_path: Optional[str] = None,
    llm_provider: str = "aiping",
    model: str = "Qwen3-32B",
    api_key: Optional[str] = None
):
    """延迟初始化资源"""
    # 强制重新初始化如果目录变更
    if state.analyzer and state.pseudo_dir == pseudo_dir:
        return state.analyzer

    logger.info(f"Initializing resources for {pseudo_dir}...")
    
    # Init LLM
    if not state.llm:
        state.llm = _init_llm(
            model=model,
            provider=llm_provider,
            api_key=api_key,
            verify_ssl=False
        )
    
    # Init SQLite
    if not state.sqlite_util:
        state.sqlite_util = _init_sqlite(db_path)
        
    context_csv = None
    candidate = os.path.join(pseudo_dir, "context.csv")
    if os.path.exists(candidate):
        context_csv = candidate

    # Build Analyzer
    state.analyzer = _build_analyzer(
        pseudo_dir=pseudo_dir,
        llm=state.llm,
        sqlite_util=state.sqlite_util,
        context_csv=context_csv,
        max_iterations=5,
        full_context=False
    )
    state.pseudo_dir = pseudo_dir
    return state.analyzer

@mcp.tool()
async def scan_project(
    target_dir: str,
    output_file: str = "mcp_result.jsonl",
    llm_provider: str = "aiping",
    model: str = "Qwen3-32B",
    scan_preset: str = "balanced",
    triage_top: int = 0,
    enable_semgrep: bool = True,
) -> str:
    """
    对指定项目目录执行完整的静态分析流水线 (Go Scan + Semgrep + LLM Triage)。
    
    Args:
        target_dir: 待扫描的项目根目录绝对路径
        output_file: 结果输出路径 (支持 .json 或 .jsonl)
        llm_provider: LLM 提供商 (modelscope/suanli/aiping)
        model: LLM 模型名称
        scan_preset: 扫描强度预设 (quick/balanced)
        triage_top: 最多分析的高危漏洞数量 (0或不设置表示分析所有)
        enable_semgrep: 是否启用 semgrep 引擎处理复杂规则 (默认 True)
    """
    target_path = Path(target_dir).resolve()
    if not target_path.exists():
        return f"Error: Target directory {target_path} does not exist."

    with redirect_stdout(sys.stderr):
        with redirect_stderr(sys.stderr):
            return await _scan_project_impl(
                target_path=target_path,
                output_file=output_file,
                llm_provider=llm_provider,
                model=model,
                scan_preset=scan_preset,
                triage_top=triage_top,
                enable_semgrep=enable_semgrep,
            )


async def _scan_project_impl(
    target_path: Path,
    output_file: str,
    llm_provider: str,
    model: str,
    scan_preset: str,
    triage_top: int = 0,
    enable_semgrep: bool = True,
) -> str:

    # 1. 执行 Go Scan
    scanner = _default_go_scanner_exe()
    rules_dir = _default_rules_dir()
    
    if not scanner or not rules_dir:
        return "Error: Scanner executable or rules directory not found."

    logger.info(f"Starting Go Scan on {target_path}...")
    try:
        findings = _run_go_scan(
            scanner_path=scanner,
            target=str(target_path),
            rules_dir=rules_dir,
            preset=scan_preset,
            severity="INFO",
            exclude="",
            min_score=30,
            workers=0
        )
    except Exception as e:
        return f"Error during Go Scan: {str(e)}"

    logger.info(f"Go Scan complete. Found {len(findings)} findings.")

    # semgrep 扫描复杂规则
    if enable_semgrep:
        try:
            logger.info("Running semgrep scan on complex rules...")
            semgrep_findings = run_semgrep_scan(
                target=str(target_path),
                rules_dir=rules_dir,
            )
            logger.info(f"Semgrep scan complete. Found {len(semgrep_findings)} findings.")
            findings = merge_findings(findings, semgrep_findings)
            logger.info(f"After merge: {len(findings)} total findings.")
        except Exception as e:
            logger.warning(f"Semgrep scan failed, continuing with Go results: {e}")

    # 过滤和排序
    findings = [f for f in findings if not _is_hardcoded_command_injection_finding(f)]
    findings = [f for f in findings if f.path and f.line > 0 and f.dangerous_func]
    
    # 使用 main.py 中的排序逻辑
    findings.sort(
        key=lambda f: (
            -_vulnerability_priority(f),
            -int(getattr(f, "score", 0) or 0),
            -_severity_rank(f.severity),
            f.path,
            f.line,
        )
    )
    
    if triage_top > 0:
        findings = findings[:triage_top]
        
    logger.info(f"Scan complete. Found {len(findings)} candidates for LLM triage.")

    if not findings:
        return "No findings to analyze."

    # 2. 初始化 LLM 分析器
    try:
        analyzer = get_or_init_resources(
            pseudo_dir=str(target_path),
            llm_provider=llm_provider,
            model=model
        )
    except Exception as e:
        return f"Error initializing LLM resources: {str(e)}"

    # 3. 准备输出 Writer
    writer_metadata = {
        "scan_target": str(target_path),
        "scanner": scanner,
        "findings_count": len(findings)
    }
    json_writer = None
    try:
        json_writer = StreamingJSONWriter(
            filepath=output_file,
            metadata=writer_metadata,
            output_mode="final_only"
        )
    except Exception as e:
        return f"Error creating output file: {str(e)}"

    # 4. 执行逐个分析
    analyzed_count = 0
    true_positive_count = 0
    
    for idx, f in enumerate(findings, 1):
        logger.info(f"Analyzing {idx}/{len(findings)}: {f.dangerous_func} at {f.path}:{f.line}")
        
        try:
            analysis = analyzer.analyze(
                filename=f.path,
                dangerous_functions=[f.dangerous_func],
                target_line=f.line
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
            
            if json_writer:
                json_writer.append(result_item)
            
            analyzed_count += 1
            if analysis.get("verdict") == "TRUE_POSITIVE":
                true_positive_count += 1
                
        except Exception as e:
            logger.error(f"Failed to analyze finding {idx}: {e}")
            continue

    return f"Analysis complete. Processed {analyzed_count} findings. Found {true_positive_count} TRUE_POSITIVEs. Results saved to {output_file}"

@mcp.tool()
async def analyze_single_file(
    file_path: str,
    line_number: int,
    dangerous_func: str,
    project_root: str,
    llm_provider: str = "aiping",
    model: str = "Qwen3-32B"
) -> str:
    """
    对单个文件中的指定函数调用点进行深度分析。
    
    Args:
        file_path: 目标文件绝对路径
        line_number: 目标行号
        dangerous_func: 危险函数名称 (如 system, strcpy)
        project_root: 项目根目录 (用于上下文索引)
        llm_provider: LLM 提供商
        model: LLM 模型名称
    """
    with redirect_stdout(sys.stderr):
        with redirect_stderr(sys.stderr):
            try:
                analyzer = get_or_init_resources(
                    pseudo_dir=project_root,
                    llm_provider=llm_provider,
                    model=model
                )
                
                analysis = analyzer.analyze(
                    filename=file_path,
                    dangerous_functions=[dangerous_func],
                    target_line=line_number
                )
                
                verdict = analysis.get("verdict", "UNKNOWN")
                confidence = analysis.get("confidence", 0.0)
                why = analysis.get("why", "")
                
                return json.dumps({
                    "verdict": verdict,
                    "confidence": confidence,
                    "why": why,
                    "full_analysis": analysis
                }, ensure_ascii=False, indent=2)
            except Exception as e:
                return f"Error analyzing file: {str(e)}"

if __name__ == "__main__":
    mcp.run()
