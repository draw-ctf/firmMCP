# 静态代码安全分析系统 (Static Analysis)

基于 **Go 静态扫描 + LLM 迭代式分析** 的 C/C++ 危险函数识别系统，通过多轮上下文追溯与大语言模型判定，有效降低静态分析误报率。

---

## 架构总览

```
                           ┌──────────────────────┐
                           │   MCP Server Layer   │
                           │  (scan_project /     │
                           │   analyze_single_file)│
                           └──────────┬───────────┘
                                      │
                           ┌──────────▼───────────┐
                           │  Main Program Layer  │
                           │  (CLI Pipeline       │
                           │   Orchestration)     │
                           └──────────┬───────────┘
                                      │
                    ┌─────────────────┴─────────────────┐
                    │                                     │
           ┌────────▼────────┐                ┌──────────▼──────────┐
           │   Go Scanner    │                │   LLM Analyzer      │
           │  (svscan.exe)   │                │  (Iterative Loop)   │
           │  40+ YAML Rules │                │  Multi-provider     │
           └────────┬────────┘                └──────────┬──────────┘
                    │                                     │
                    │ findings                         verdict
                    │ (path, line, func, severity)       (TRUE/FALSE/NEED_MORE)
                    │                                     │
                    └──────────────┬──────────────────────┘
                                   │
                          ┌────────▼────────┐
                          │  Final Report   │
                          │  (JSON / JSONL) │
                          └─────────────────┘
```

---

## 工作流

### 完整流水线 (`pipeline` 模式)

```
目标代码目录
    │
    ▼
┌─────────────────────────────────────────────────┐
│  阶段一：Go 静态扫描                              │
│                                                  │
│  - 加载 scanners/rule/*.yaml 规则 (40+ 条)       │
│  - 模式匹配检测危险函数调用                        │
│  - 输出 findings: check_id, path, line,          │
│    dangerous_func, severity, score, code         │
└──────────────────────┬──────────────────────────┘
                       │
                       ▼
┌─────────────────────────────────────────────────┐
│  阶段二：过滤与排序                               │
│                                                  │
│  - 移除硬编码命令注入误报                         │
│  - 按漏洞优先级排序                               │
│    (命令注入 > 格式化 > UAF/Double Free           │
│     > 缓冲区溢出 > 扫描函数)                     │
│  - triage_top 截断数量                            │
└──────────────────────┬──────────────────────────┘
                       │
                       ▼
┌─────────────────────────────────────────────────┐
│  阶段三：LLM 迭代式裁决                           │
│                                                  │
│  裁决模式 (二选一):                               │
│  ┌──────────────┐  ┌────────────────────────┐   │
│  │ per_finding  │  │   batch_per_file       │   │
│  │ 逐条迭代分析  │  │  按文件批量后可选验证   │   │
│  └──────┬───────┘  └──────────┬─────────────┘   │
│         │                     │                  │
│         ▼                     ▼                  │
│  ┌──────────────────────────────────────────┐   │
│  │  迭代分析循环 (每个 finding):              │   │
│  │                                          │   │
│  │  1. 读取伪代码/源代码                     │   │
│  │  2. 定位危险函数调用点                    │   │
│  │  3. DynamicContextBuilder 构建初始上下文   │   │
│  │  4. 提取函数头部 Callers/Callees 元数据    │   │
│  │  5. 自动提取 guard hints / 安全提示       │   │
│  │  6. 发送引导式分析 Prompt 给 LLM          │   │
│  │  7. LLM 返回 verdict:                     │   │
│  │     ├─ TRUE_POSITIVE   → 确认漏洞        │   │
│  │     ├─ FALSE_POSITIVE  → 确认误报        │   │
│  │     └─ NEED_MORE_CONTEXT → 需要更多信息  │   │
│  │  8. 若 NEED_MORE_CONTEXT:                │   │
│  │     - 解析 need[] 请求                    │   │
│  │     - 查找 caller/callee/global_var       │   │
│  │     - 通过 SQLite 或文件系统获取上下文     │   │
│  │     - 扩展已有上下文或收集新上下文         │   │
│  │     - 回到步骤 6 继续迭代                 │   │
│  │  9. 达到 max_iterations 或收敛 → 结束     │   │
│  └──────────────────────────────────────────┘   │
└──────────────────────┬──────────────────────────┘
                       │
                       ▼
┌─────────────────────────────────────────────────┐
│  阶段四：结果输出                                 │
│                                                  │
│  - 输出 JSON 或 JSONL 格式                       │
│  - 包含 verdict, confidence, evidence, why       │
│  - 支持流式写入 (StreamingJSONWriter)            │
│  - 可过滤仅输出 TRUE_POSITIVE                    │
└─────────────────────────────────────────────────┘
```

### 单文件分析 (`analyze` 模式)

直接对指定文件的指定危险函数执行上述阶段三的迭代分析，跳过 Go Scan 阶段。

---

## 项目结构

```
Static_analysis/
├── main.py                              # 主程序入口 (CLI Pipeline)
├── mcp_server.py                        # MCP Server (Model Context Protocol)
├── requirements.txt                     # Python 依赖
├── .env                                 # 环境变量 (API Keys)
├── facts.sqlite                         # 函数调用关系数据库
│
├── core/                                # 核心分析模块
│   ├── analyzer/
│   │   └── iterative_pseudo_analyzer.py # 迭代式分析器 (核心逻辑)
│   ├── clients/                         # LLM 客户端适配器
│   │   ├── modelscope_llm_client.py     # ModelScope
│   │   ├── suanli_llm_client.py         # 算力
│   │   ├── aiping_llm_client.py         # 爱评
│   │   └── zhipu_llm_client.py          # 智谱
│   ├── context_builder/
│   │   └── dynamic_context_builder.py   # 动态上下文构建器
│   ├── guided_questions/
│   │   └── guided_question_analyzer.py  # 引导式提问分析器
│   ├── models/
│   │   ├── data_models.py               # 数据模型 (GoFinding, AnalysisContext, ...)
│   │   └── enums.py                     # 枚举定义 (Verdict, ContextRequestType)
│   ├── report_generator/
│   │   └── analysis_report_generator.py # 报告生成器
│   └── utils/
│       ├── scan_util.py                 # 扫描工具函数
│       ├── result_util.py               # 结果处理工具
│       ├── common_util.py               # 通用工具函数
│       ├── sqlite/
│       │   └── sqlite_util.py           # SQLite 查询工具
│       └── zhipu_util.py               # 智谱 API 工具
│
├── scanners/                            # 扫描器
│   ├── go_scanner/                      # Go 静态扫描器
│   │   ├── svscan.exe                   # Windows 可执行文件
│   │   ├── svscan                       # Linux 可执行文件
│   │   ├── main.go                      # 扫描器源码
│   │   ├── main_test.go
│   │   ├── go.mod
│   │   └── go.sum
│   └── rule/                            # 安全规则 (39 条)
│       ├── command-injection.yaml
│       ├── format-string-bugs.yaml
│       ├── use-after-free.yaml
│       ├── double-free.yaml
│       ├── write-into-stack-buffer.yaml
│       ├── off-by-one.yaml
│       ├── integer-wraparound.yaml
│       ├── insecure-api-*.yaml          # (10+ 不安全 API 规则)
│       └── ...                          # 共 39 条规则
│
└── data/                                # 数据存储
    └── facts.sqlite                     # 函数调用关系数据库
```

---

## 快速开始

### 1. 安装依赖

```bash
pip install -r requirements.txt
```

### 2. 配置环境变量

编辑 `.env` 文件，配置至少一个 LLM 提供商的 API Key：

```bash
# ModelScope
MODELSCOPE_API_KEY=your_key

# 算力平台
SUANLI_API_KEY=your_key
SUANLI_MODEL=free:QwQ-32B

# 爱评平台
AIPING_API_KEY=your_key
AIPING_BASE_URL=https://aiping.cn/api/v1
AIPING_MODEL=Qwen3-32B

# 智谱平台
ZHIPUAI_API_KEY=your_key
```

### 3. 运行分析

#### 完整流水线

```bash
# 基本用法 - 扫描整个项目
python main.py pipeline --scan-target /path/to/project --output results.json

# 限制分析数量 (高危优先)
python main.py pipeline --scan-target /path/to/project --triage-top 20

# 指定 LLM 提供商和模型
python main.py pipeline \
  --scan-target /path/to/project \
  --llm-provider aiping \
  --model Qwen3-32B \
  --output results.jsonl

# 批量裁决 + 迭代验证
python main.py pipeline \
  --scan-target /path/to/project \
  --triage-mode batch_per_file \
  --verify \
  --verify-top 30

# 仅输出 TRUE_POSITIVE 结果
python main.py pipeline \
  --scan-target /path/to/project \
  --only-true \
  --output true_positives.json
```

#### 单文件分析

```bash
# 分析指定文件中的危险函数
python main.py analyze \
  --pseudo-dir /path/to/project \
  --filename main.c \
  --functions system popen

# 指定目标行号
python main.py analyze \
  --pseudo-dir /path/to/project \
  --filename explore@0x401208.c \
  --functions read \
  --target-line 15

# 提供 SQLite 数据库以查询调用关系
python main.py analyze \
  --pseudo-dir /path/to/project \
  --filename main.c \
  --functions strcpy \
  --db-path facts.sqlite
```

---

## 命令行参数

### `pipeline` 子命令

| 参数 | 说明 | 默认值 |
|------|------|--------|
| `--scan-target` | 扫描目标目录/文件 (必填) | - |
| `--pseudo-dir` | 伪代码/源代码目录 | 同 scan-target |
| `--rules-dir` | 规则目录 | 自动探测 |
| `--scanner` | Go 扫描器路径 | 自动探测 svscan.exe |
| `--scan-preset` | 扫描预设: `quick` / `balanced` | `balanced` |
| `--scan-severity` | 最小告警级别: INFO/WARNING/ERROR | - |
| `--scan-min-score` | 仅输出 score >= N 的 finding | 30 |
| `--scan-workers` | 并发 worker 数 (0=默认) | 0 |
| `--llm-provider` | LLM 提供商: modelscope/suanli/aiping/zhipu | `modelscope` |
| `--llm-url` | LLM 接口地址 (可选) | 按 provider 默认 |
| `--llm-api-key` | LLM API KEY (可选) | 从 .env 读取 |
| `--model` | LLM 模型名 | `Qwen3-32B` |
| `--max-iterations` | 最大迭代次数 | 5 |
| `--full-context` | 全量提交上下文给模型 | false |
| `--triage-top` | 最多裁决的 finding 数量 | 100 |
| `--triage-mode` | 裁决模式: `per_finding` / `batch_per_file` | `per_finding` |
| `--batch-window` | 批量裁决上下文窗口行数 | 8 |
| `--batch-max-sites` | 批量裁决单次最多点位数 | 12 |
| `--verify` | 对批量裁决可疑点再跑迭代验证 | false |
| `--verify-top` | 最多迭代验证多少个可疑点 | 30 |
| `--output-mode` | 输出模式: `final_only` / `full` | `final_only` |
| `--only-true` | 仅输出 TRUE_POSITIVE | false |
| `--output` | 输出 JSON/JSONL 文件路径 | - |

### `analyze` 子命令

| 参数 | 说明 | 默认值 |
|------|------|--------|
| `--pseudo-dir` | 伪代码/源代码目录 (必填) | - |
| `--filename` | 目标文件名 (必填) | - |
| `--functions` | 危险函数列表 (必填) | - |
| `--target-line` | 目标行号 (可选) | - |
| `--context-csv` | context.csv 路径 | - |
| `--db-path` | SQLite 数据库路径 | - |
| `--model` | LLM 模型 | DeepSeek-R1-Distill-Qwen-32B |
| `--max-iterations` | 最大迭代次数 | 5 |
| `--full-context` | 全量提交上下文 | false |
| `--output` | 输出 JSON 文件路径 | - |

---

## 安全规则

系统内置 **39 条** 安全检测规则，覆盖常见 C/C++ 安全问题：

### 高危

| 规则文件 | 漏洞类型 | 危险函数 |
|----------|----------|----------|
| `command-injection.yaml` | 命令注入 | `system`, `popen`, `exec*`, `posix_spawn` |
| `format-string-bugs.yaml` | 格式化字符串 | `printf`, `sprintf`, `fprintf`, `snprintf` |
| `use-after-free.yaml` | 释放后使用 | `free`, `delete` |
| `double-free.yaml` | 双重释放 | `free` |
| `write-into-stack-buffer.yaml` | 栈缓冲区溢出 | `strcpy`, `strcat`, `memcpy` |

### 中危

| 规则文件 | 漏洞类型 |
|----------|----------|
| `incorrect-use-of-free.yaml` | 错误的 free 使用 |
| `unchecked-ret-malloc-calloc-realloc.yaml` | 未检查分配返回值 |
| `off-by-one.yaml` | Off-by-One 错误 |
| `integer-wraparound.yaml` | 整数溢出/回绕 |
| `mismatched-memory-management.yaml` | 内存管理不匹配 |
| `high-entropy-assignment.yaml` | 高熵赋值 (潜在密钥泄露) |

### 低危

| 规则文件 | 漏洞类型 |
|----------|----------|
| `insecure-api-gets.yaml` | 不安全 API (`gets`) |
| `insecure-api-strcpy-stpcpy-strcat.yaml` | 不安全字符串操作 |
| `insecure-api-scanf-etc.yaml` | 不安全输入函数 |
| `insecure-api-rand-srand.yaml` | 不安全随机数 |
| `insecure-api-atoi-atol-atof.yaml` | 不安全数值转换 |
| `unsafe-strlen.yaml` | 长度计算风险 |

完整规则列表见 [`scanners/rule/`](scanners/rule/) 目录。

---

## 判定协议

LLM 分析器采用严格的三态判定标准：

| Verdict | 含义 | 条件 |
|---------|------|------|
| `TRUE_POSITIVE` | 确认漏洞 | 必须逐字引用证据证明完整的漏洞路径 (Source → Sink)，且缺少有效防护 |
| `FALSE_POSITIVE` | 确认误报 | 必须逐字引用证据证明参数不可控或存在有效防护 |
| `NEED_MORE_CONTEXT` | 需要更多信息 | 无法确认关键参数的可控性、边界、可达性或防护 |

置信度从集合 `{0.1, 0.3, 0.6, 0.85, 0.95}` 中选择，与 verdict 对齐：
- `NEED_MORE_CONTEXT` → confidence ≤ 0.3
- `TRUE_POSITIVE` → confidence ≥ 0.85

---

## MCP 服务器

项目提供 Model Context Protocol (MCP) 服务器接口，可集成到支持 MCP 的 AI 工具中。

```bash
python mcp_server.py
```

### 可用工具

| 工具 | 说明 |
|------|------|
| `scan_project` | 对项目目录执行完整流水线 (Go Scan + LLM Triage) |
| `analyze_single_file` | 对单个文件中的指定函数调用点进行深度分析 |

### MCP 调用示例

```python
# 扫描项目
result = await scan_project(
    target_dir="/path/to/project",
    output_file="results.jsonl",
    llm_provider="aiping",
    model="Qwen3-32B",
    scan_preset="balanced",
    triage_top=20
)

# 单文件分析
result = await analyze_single_file(
    file_path="/path/to/main.c",
    line_number=123,
    dangerous_func="strcpy",
    project_root="/path/to/project"
)
```

---

## LLM 提供商

| 提供商 | 配置项 | 默认模型 |
|--------|--------|----------|
| ModelScope | `MODELSCOPE_API_KEY` | `deepseek-ai/DeepSeek-R1-Distill-Qwen-32B` |
| 算力 (Suanli) | `SUANLI_API_KEY` | `free:QwQ-32B` |
| 爱评 (Aiping) | `AIPING_API_KEY` | `Qwen3-32B` |
| 智谱 (Zhipu) | `ZHIPUAI_API_KEY` | `glm-4.7-flash` |

---

## 数据模型

### GoFinding (扫描发现)

```python
@dataclass(frozen=True)
class GoFinding:
    check_id: str        # 规则 ID
    path: str           # 文件路径
    line: int           # 行号
    severity: str       # 严重程度
    message: str        # 漏洞描述
    code: str           # 源代码片段
    dangerous_func: str # 危险函数名
    score: int          # 置信度分数
```

### LLMAnalysisResponse (LLM 分析响应)

```python
class LLMAnalysisResponse(BaseModel):
    verdict: Verdict                          # TRUE_POSITIVE / FALSE_POSITIVE / NEED_MORE_CONTEXT
    confidence: float                         # 置信度
    guided_analysis: Dict[str, str]           # 引导式分析结果
    why: str                                  # 判定理由
    vulnerability_type: Optional[str]         # 漏洞类型
    evidence: Dict[str, List[str]]            # 逐字证据引用
    vulnerability_path: List[str]             # 漏洞传播路径
    need: List[ContextRequest]                # 额外上下文请求
    recommendation: Optional[str]             # 修复建议
```

---

## 性能优化

| 策略 | 说明 |
|------|------|
| Go 并发扫描 | `--scan-workers` 参数控制并发度 |
| 优先级队列 | 高危漏洞优先分析 |
| 批量裁决 | `batch_per_file` 模式减少 LLM 调用次数 |
| 流式写入 | `StreamingJSONWriter` 支持 JSONL 实时输出 |
| 上下文缓存 | SQLite 缓存函数调用关系 |
