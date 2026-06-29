# 第三章 系统总体架构设计

## 3.1 系统总体架构设计

### 3.1.1 设计目标与约束

本系统面向嵌入式固件二进制漏洞自动化挖掘场景，以 **D-Link DI-8100 路由器固件（版本 16.07.26A1）** 为核心分析目标。系统设计遵循以下目标与约束：

1. **多工具异构集成**：将Ghidra反编译器、Go静态扫描器、Semgrep规则引擎、GDB/LLDB调试器、网页搜索、RAG知识库等形态各异的工具统一纳入可编排的工具链。
2. **LLM驱动的自主编排**：利用大语言模型（LLM）作为智能调度中枢，基于分析上下文动态选择工具与策略，而非执行预定义的静态流程。
3. **上下文窗口优化**：LLM的上下文窗口是有限资源，系统设计必须最小化工具描述信息对有效分析上下文的占用。
4. **固件漏洞分析全链路自动化**：从固件信息收集、静态扫描、LLM研判到仿真部署、路由定位、POC验证的全链路自动化。

### 3.1.2 三层架构定义

系统采用 **"编排层—MCP工具层—本地工具箱"** 三层架构设计。与传统的三层架构不同，本系统的分层依据是 **工具调用方式与上下文占用策略**，而非单纯的功能划分。

```
┌─────────────────────────────────────────────────────────────────────────┐
│                                                                         │
│   [上层] 编排层 (Dynamic_analysis/)                                      │
│   ┌─────────────────────────────────────────────────────────────────┐   │
│   │  firmware-orchestration (顶层编排)                                │   │
│   │    │                                                             │   │
│   │    ├──► firmware-information-collection (信息收集)               │   │
│   │    ├──► binary-static-analysis (静态分析)                        │   │
│   │    ├──► binary-emulation (仿真部署)                              │   │
│   │    ├──► firmware-web-router (路由定位)                           │   │
│   │    └──► firmware-subtask-dispatcher (漏洞验证派发)               │   │
│   │              └──► firmware-vuln-verification × N (逐个验证)      │   │
│   └─────────────────────────────────────────────────────────────────┘   │
│                                  │                                      │
│                    ┌─────────────┴─────────────┐                        │
│                    ▼                           ▼                        │
│   [中层] MCP工具层（交互式探索）    [底层] 本地工具箱（脚本执行）         │
│   ┌──────────────────────┐       ┌────────────────────────────────┐     │
│   │ 静态分析 MCP         │       │ Python + pwntools + angr       │     │
│   │ Ghidra MCP Bridge    │       │ qiling + FirmAE + GDB          │     │
│   │ MDB-MCP (GDB/LLDB)   │       │ radare2 + one_gadget + ...     │     │
│   │ 网页搜索 MCP         │       │                                │     │
│   │ RAG知识库 MCP        │       │ 验证模式直接调用，不走MCP协议    │     │
│   └──────────────────────┘       └────────────────────────────────┘     │
│                                  │                                      │
│   [成果] 漏洞验证层 (test/DI-8100/.../vuln/)                              │
│   ┌─────────────────────────────────────────────────────────────────┐   │
│   │  ~60个漏洞研究目录 × (POC + EXP + 报告 + 验证结果)               │   │
│   └─────────────────────────────────────────────────────────────────┘   │
│                                                                         │
└─────────────────────────────────────────────────────────────────────────┘
```

### 3.1.3 三层架构的科学性论证

#### （1）分层依据：工具调用方式与上下文占用策略

本系统的三层划分并非基于传统的功能职责分离，而是基于一个对LLM驱动系统至关重要的维度——**工具调用方式及其对LLM上下文窗口的占用**：

| 层级 | 工具调用方式 | 上下文占用特征 | 代表组件 |
|------|------------|--------------|---------|
| 编排层 | LLM自主决策派发子任务 | 工作流定义以模式（Mode）形式注入系统提示词 | firmware-orchestration、7个分析模式 |
| MCP工具层 | LLM通过MCP协议按需调用 | 工具描述注册在MCP工具列表中，占用上下文 | 静态分析MCP、Ghidra MCP、MDB-MCP |
| 本地工具箱 | 验证模式生成Python/Shell脚本直接调用 | **不注册为MCP工具，不占用上下文** | pwntools、angr、qiling、GDB、radare2 |

这一分层策略的核心动机在于：**LLM的上下文窗口是有限资源**。若将pwntools、angr、qiling、GDB、radare2等所有工具都通过MCP协议暴露为工具列表，工具描述信息将大量消耗上下文窗口，导致系统提示词膨胀、有效分析上下文缩减、LLM在众多工具中选择困难增加误调用风险。因此，系统将工具分为两类：

- **MCP工具层**：用于交互式探索和高层编排，如反编译查看、函数搜索、漏洞扫描、信息检索等。这些工具调用频次适中，描述信息对上下文的占用可控。
- **本地工具箱**：用于漏洞验证阶段的脚本执行，包括pwntools构造payload、angr符号执行、qiling仿真运行、GDB调试崩溃等。这些工具种类多、调用密集、参数复杂，若注册为MCP工具将严重挤压上下文空间。

验证模式（firmware-vuln-verification）通过生成Python/Shell脚本直接调用工具箱中的工具，**不走MCP协议**，从而在保证分析能力的同时最大化LLM的有效上下文。

#### （2）与单一架构方案的对比

| 方案 | 优势 | 本系统中的适用场景 | 局限性 |
|------|------|------------------|--------|
| 全部走MCP协议 | 接口统一 | 适用于工具数量少、调用简单的场景 | 工具膨胀导致上下文溢出，LLM选择困难 |
| 全部脚本调用 | 无上下文占用 | 适用于自动化流水线 | 缺乏交互式探索能力，LLM无法按需查看反编译结果 |
| **MCP + 工具箱分层** | **兼顾交互探索与脚本化验证** | **本系统采用的方案** | 需要维护两套工具接入方式 |

本系统在D-Link DI-8100固件上的实验表明，分层策略有效：MCP工具层注册了5个MCP服务器（约20个工具），工具描述信息控制在合理范围内；而本地工具箱包含pwntools、angr、qiling、GDB、radare2、one_gadget、ROPgadget、binwalk、QEMU等十余种工具，由验证模式按需生成脚本调用，不额外占用上下文。

#### （3）编排层的模式（Mode）机制

编排层通过Kilo CLI的自定义模式（Custom Modes）机制实现。每个分析阶段定义为一个独立的模式，包含角色定义（`roleDefinition`）、触发条件（`whenToUse`）、执行指令（`customInstructions`）和工具权限（`groups`）。系统共定义了7个分析模式：

| 模式 | 核心职责 | groups权限 |
|------|---------|-----------|
| firmware-orchestration | 顶层编排调度，派发子任务 | read, edit, command, mcp |
| firmware-information-collection | 固件元数据收集 | read, edit, command |
| binary-static-analysis | 二进制静态分析 | read, edit, command, mcp |
| binary-emulation | 动态仿真环境部署 | read, edit, command |
| firmware-web-router | Web路由表定位 | read, edit, command, mcp |
| firmware-subtask-dispatcher | 漏洞验证子任务派发 | read, edit, command, mcp |
| firmware-vuln-verification | 单个漏洞验证 | read, edit, command, mcp |

顶层编排模式（firmware-orchestration）**不直接执行分析任务**，而是通过`new_task`工具派发子模式任务，收集结果后汇总。这一设计实现了关注点分离——编排逻辑与分析逻辑解耦，新增分析阶段仅需添加新模式，不影响编排流程。

#### （4）MCP协议在架构中的角色

MCP（Model Context Protocol）协议在本系统中充当 **"LLM与工具之间的标准化适配层"**。每个MCP Server通过`tools/list`端点暴露能力清单，每个工具定义包含`name`、`description`、`inputSchema`三个核心字段。LLM Agent基于工具描述的语义信息进行工具选择和参数推理，通过`tools/call`端点执行具体工具。

本系统的5个MCP服务器注册在`Dynamic_analysis/.kilocode/mcp.json`中：

```json
{
  "mcpServers": {
    "static-analysis": {
      "command": "python3",
      "args": ["/mnt/c/draw/project/Static_analysis/mcp_server.py"],
      "alwaysAllow": ["scan_project"],
      "timeout": 3600
    },
    "ida-pro-mcp": {
      "transport": "sse",
      "url": "http://172.17.176.1:13337/sse"
    }
  }
}
```

MCP协议的引入使得新增工具接入时仅需实现一个MCP Server适配器，编排层的LLM Agent通过协议自动发现新工具能力，无需修改核心编排逻辑。

---

## 3.2 异构工具链的标准化集成设计

### 3.2.1 异构工具的分类与特征分析

本系统集成的工具在接口形态、运行模式、数据格式等方面存在显著异构性：

| 工具 | 所属层级 | 接口形态 | 运行模式 | 典型输出 |
|------|---------|---------|---------|---------|
| 静态分析MCP | MCP工具层 | Python MCP Server | 批处理 | JSONL（漏洞列表） |
| Ghidra MCP Bridge | MCP工具层 | Java插件+Python桥接 | 交互式 | 反编译C代码/函数列表 |
| MDB-MCP | MCP工具层 | Python MCP Server | 交互式会话 | GDB/LLDB命令输出 |
| 网页搜索MCP | MCP工具层 | TypeScript MCP Server | 批处理 | 搜索结果/网页内容 |
| RAG知识库MCP | MCP工具层 | Python MCP Server | 批处理 | 知识检索结果 |
| pwntools | 本地工具箱 | Python库 | 脚本调用 | Python对象 |
| angr | 本地工具箱 | Python库 | 脚本调用 | 符号执行路径/约束 |
| qiling/FirmAE | 本地工具箱 | Python库/CLI | 长时间运行 | 系统调用日志/状态 |
| GDB | 本地工具箱 | CLI+Python扩展 | 交互式会话 | 寄存器/栈/内存状态 |
| radare2 | 本地工具箱 | CLI+Python | 脚本调用 | 反汇编/Gadget列表 |

### 3.2.2 MCP Server适配器的标准化设计

本系统中每个MCP Server遵循统一的适配器设计模式，内部采用 **"协议层—业务层"** 两段式结构：

```
┌──────────────────────────────────┐
│         协议层 (Protocol)         │
│  FastMCP框架 / JSON-RPC 2.0      │
│  @mcp.tool() 装饰器注册           │
├──────────────────────────────────┤
│         业务层 (Business Logic)   │
│  具体分析逻辑 / 工具驱动封装       │
└──────────────────────────────────┘
```

- **协议层**：基于MCP Python SDK的`FastMCP`框架，通过`@mcp.tool()`装饰器将Python函数自动注册为MCP工具，处理JSON-RPC 2.0请求的序列化/反序列化。
- **业务层**：封装具体工具的调用逻辑，包括参数校验、格式转换、结果归一化等。

#### （1）静态分析MCP Server

文件位置：`Static_analysis/mcp_server.py`

该MCP Server暴露两个核心工具：

| 工具名 | 功能 | 输入参数 |
|-------|------|---------|
| `scan_project` | 全项目静态分析流水线（Go扫描+Semgrep+LLM研判） | target_dir, scan_preset, triage_top, enable_semgrep |
| `analyze_single_file` | 单文件指定危险函数的深度分析 | file_path, line_number, dangerous_func, project_root |

`scan_project`工具内部执行以下流水线：
1. 调用Go扫描器（39条YAML安全规则）扫描目标目录
2. 可选启用Semgrep引擎处理复杂规则
3. 过滤硬编码误报，按危险函数类型和严重度排序
4. 使用`IterativePseudoAnalyzer`对每个发现进行LLM迭代研判
5. 输出JSONL格式的漏洞列表

LLM研判器（`Static_analysis/core/analyzer/iterative_pseudo_analyzer.py`）实现了多轮迭代分析机制——LLM可根据信息不足主动请求更多上下文（调用者、被调用者、全局变量），逐步收敛到确定性判断。在D-Link DI-8100固件上的实验中，扫描200个发现经LLM研判后确认28个真阳性、63个误报、109个需更多上下文。

#### （2）Ghidra MCP Bridge

文件位置：`GhidraMCP-main/bridge_mcp_ghidra.py`

Ghidra的MCP集成采用 **Java插件+Python桥接** 的双端架构：

```
┌─────────────────┐     HTTP/REST     ┌──────────────────┐     JSON-RPC 2.0
│  Ghidra Plugin  │◄─────────────────►│ Python MCP Bridge │◄──────────────► LLM Agent
│  (Java端)       │                   │ (bridge_mcp_ghidra.py) │
│  HTTP服务器     │                   │ FastMCP框架       │
│  端口: 8080     │                   │ 端口: 8081(SSE)   │
└─────────────────┘                   └──────────────────┘
```

Java端（`GhidraMCPPlugin.java`）作为Ghidra插件运行，内置HTTP服务器，通过Ghidra Java API暴露反编译、函数列表、交叉引用等能力。Python端（`bridge_mcp_ghidra.py`）通过HTTP请求与Java端通信，同时作为MCP Server向LLM Agent提供标准化工具接口。

暴露的工具包括：

| 工具名 | 功能 |
|-------|------|
| `list_methods` / `list_functions` | 列出所有函数（分页） |
| `decompile_function` / `decompile_function_by_address` | 反编译指定函数 |
| `search_functions_by_name` | 按名称搜索函数 |
| `get_xrefs_to` / `get_xrefs_from` / `get_function_xrefs` | 交叉引用分析 |
| `list_strings` | 列出所有定义的字符串 |
| `list_segments` / `list_imports` / `list_exports` | 内存段/导入/导出 |
| `rename_function` / `rename_variable` / `rename_data` | 重命名 |
| `disassemble_function` | 获取汇编代码 |
| `set_decompiler_comment` / `set_disassembly_comment` | 设置注释 |

#### （3）MDB-MCP多调试器

文件位置：`MDB-MCP/server.py`

MDB-MCP支持GDB和LLDB两种调试器，通过`DebuggerFactory`工厂模式自动检测系统可用的调试器。暴露的工具包括：

| 工具名 | 功能 |
|-------|------|
| `gdb_start` / `lldb_start` | 启动调试会话 |
| `gdb_command` / `lldb_command` | 执行任意调试命令 |
| `debugger_status` | 获取调试器状态 |
| `debugger_list_sessions` | 列出活跃会话 |

#### （4）网页搜索MCP

文件位置：`open-webSearch-2.0.0/`

基于TypeScript实现的MCP Server，提供多引擎搜索和网页内容抓取能力。在漏洞分析流程中用于查询CVE信息、漏洞公告、利用技术参考等。

#### （5）RAG知识库MCP

文件位置：`mcp-in-action-main/`

基于Milvus向量数据库的RAG（Retrieval-Augmented Generation）知识库MCP Server，提供知识存储、检索和问答能力。

### 3.2.3 本地工具箱的集成设计

本地工具箱中的工具不通过MCP协议暴露，而是由`firmware-vuln-verification`模式在验证阶段生成Python/Shell脚本直接调用。工具箱的组成及其在漏洞验证中的用途：

| 工具 | 在漏洞验证中的用途 |
|------|-------------------|
| Python | POC/EXP脚本编写、自动化流程控制 |
| pwntools | 构造恶意payload、ROP链构建、ELF解析、shellcode生成 |
| angr | 符号执行路径分析、约束求解、自动探索漏洞路径 |
| qiling | 用户态/系统态仿真、IoT固件模拟、hook系统调用 |
| FirmAE | 自动化固件仿真环境部署、网络服务启动 |
| GDB | 崩溃分析、寄存器状态查看、断点调试、core dump分析 |
| radare2 | 二进制分析辅助、ROP gadget搜索、指令级分析 |
| one_gadget | 自动查找libc中的one_gadget（execve("/bin/sh")地址） |
| ROPgadget | 自动搜索ROP gadgets、辅助ROP链构造 |
| binwalk | 固件解包、文件系统提取、格式识别 |
| QEMU | 用户态/全系统仿真、MIPS/ARM跨架构执行 |

在`firmware-vuln-verification`模式中，工具箱的典型使用流程：

```
1. [pwntools] 解析目标ELF，获取基地址、符号表、PLT/GOT
       ↓
2. [angr] 符号执行追踪从入口到危险函数的路径，求解输入约束
       ↓
3. [pwntools] 根据约束构造payload：填充padding + 覆盖返回地址 + ROP链
       ↓
4. [qiling/FirmAE] 在仿真环境中加载固件，启动Web服务
       ↓
5. [Python] 发送构造好的HTTP请求 + payload到仿真环境
       ↓
6. [GDB] 如崩溃，附加调试分析寄存器状态、栈布局、崩溃点
       ↓
7. [radare2/one_gadget] 查找libc gadget，优化ROP链
       ↓
8. [pwntools] 编写最终EXP，验证shell获取
```

### 3.2.4 MCP工具与工具箱的协作模式

MCP工具层与本地工具箱在分析流水线中形成互补协作关系：

```
 ┌─── MCP工具（交互式探索）───┐     ┌─── 工具箱（脚本执行）────┐
 │                            │     │                          │
 │ Ghidra MCP → 查看伪代码    │     │ pwntools → 构造payload   │
 │ 静态分析MCP → 扫描漏洞     │────▶│ angr → 符号执行          │
 │ 网页搜索MCP → 查CVE信息    │     │ qiling → 仿真运行        │
 │ MDB-MCP → 交互式调试       │     │ GDB → 批量崩溃分析       │
 │                            │     │ Python → 自动化编排      │
 └────────────────────────────┘     └──────────────────────────┘
        ↑ 确定漏洞位置和类型              ↑ 验证漏洞可利用性
```

MCP工具负责"发现"阶段——确定漏洞的位置和类型；工具箱负责"验证"阶段——确认漏洞的可利用性。两个阶段通过`firmware-subtask-dispatcher`模式衔接：dispatcher读取静态分析输出的`vuln/*.jsonl`，为每个TRUE_POSITIVE漏洞构造验证上下文，然后串行派发`firmware-vuln-verification`子任务。

---

## 3.3 多阶段漏洞分析流水线模型

### 3.3.1 流水线的阶段定义

系统将固件漏洞挖掘过程形式化为8个有序阶段，由工作流文档`Firmware_analysis_workflow_v2.md`定义：

```
固件输入
  │
  ▼
[步骤1] 信息收集 (firmware-information-collection)
  │  收集: 文件大小、架构、格式、Web服务器类型
  │  工具: firmware_info_collector.py (纯Python, 解析ELF头)
  │  输出: {target_file, arch, format, web_server, binary_path}
  ▼
[步骤2] 静态分析 (binary-static-analysis)
  │  工具: Go扫描器(39条规则) + Semgrep + LLM迭代研判
  │  策略: 小文件(≤100KB)→Ghidra MCP精细分析; 大文件→static-analysis MCP
  │  输出: vuln/*.jsonl (TRUE_POSITIVE漏洞列表)
  ▼
[步骤3] 模拟环境部署 (binary-emulation)
  │  工具: QEMU/Qiling/FirmAE/Docker (6个部署脚本)
  │  输出: {deploy_script, reset_command, gdb_port}
  ▼
[步骤4] 路由表定位 (firmware-web-router)
  │  搜索 asp/cgi/goform 路由, 识别认证机制
  │  输出: {router_handler, route_type, authentication}
  ▼
[步骤5] 子任务派发 (firmware-subtask-dispatcher)
  │  读取 vuln/*.jsonl, 筛选 TRUE_POSITIVE
  │  注入上下文 (收集+emulation+router+vuln)
  │  串行派发 vuln-verification 子任务
  ▼
[步骤6] 漏洞验证 (firmware-vuln-verification) × N个漏洞
  │  编写POC → 模拟环境中验证 → 尝试获取Shell → 编写EXP
  ▼
[步骤7] 纠错处理
  │  静态分析误报纠正 / POC验证失败调试 / 仿真环境重置
  ▼
[步骤8] 结果汇总
     收集所有验证结果 → 生成最终报告
```

### 3.3.2 流水线的编排机制

流水线的编排由`firmware-orchestration`模式驱动。该模式是系统的顶层控制器，**不直接执行分析任务**，而是通过`new_task`工具派发子任务：

```
firmware-orchestration (编排调度)
  │
  ├──► [派发] firmware-information-collection
  │      → 收集固件元数据
  │
  ├──► [派发] binary-static-analysis
  │      → 扫描发现漏洞 → vuln/*.jsonl
  │
  ├──► [派发] binary-emulation
  │      → 部署仿真环境，返回部署脚本
  │
  ├──► [派发] firmware-web-router
  │      → 定位路由表和认证机制
  │
  └──► [派发] firmware-subtask-dispatcher
         → 读取 jsonl
         → 注入上下文 (收集+emulation+router+vuln)
         → 串行派发 vuln-verification
```

每个子任务接收完整的上下文注入，独立执行后返回结果。上下文流转遵循 **"极简数据传输"** 原则——仅传递关键位置标识（如函数地址、路由地址），不传递完整数据以节省token。例如，路由定位的输出为：

```json
{
  "router_handler": "0x0043f658",
  "route_type": "asp|cgi|/goform",
  "authentication": {
    "session_check_addr": "0x0044e740",
    "hardcoded_creds": ["admin:admin"],
    "auth_bypass": ["uri: /goform/xxx"]
  }
}
```

### 3.3.3 阶段间的数据传递

阶段间通过结构化的上下文对象传递数据。`firmware-subtask-dispatcher`为每个漏洞构造独立的验证上下文：

```json
{
  "task_type": "vuln_verification",
  "vuln_id": "VULN-001",
  "target": {
    "binary": "jhttpd",
    "file_path": "DI_8100-16.07.26A1/jhttpd"
  },
  "router": {
    "handler_addr": "0x0043f658",
    "route_type": "/goform"
  },
  "authentication": {
    "session_check_addr": "0x0044e740",
    "hardcoded_creds": ["admin:admin"]
  },
  "emulation": {
    "arch": "mips",
    "tool": "qiling",
    "reset_command": "pkill -9 qiling; rm -rf /tmp/qiling",
    "gdb_port": 9999
  },
  "vuln_details": {
    "id": "VULN-001",
    "file": "arp_st_asp.c",
    "function_addr": "0x0043f658",
    "type": "buffer_overflow",
    "dangerous_func": "strcpy",
    "evidence": "调用strcpy未检查长度"
  }
}
```

上下文注入遵循三层结构：
- **目标信息**（target）：二进制文件路径和名称
- **环境信息**（router + authentication + emulation）：路由地址、认证凭据、仿真环境配置
- **漏洞信息**（vuln_details）：漏洞类型、危险函数、证据

### 3.3.4 漏洞验证子流程

`firmware-vuln-verification`模式接收单个漏洞上下文后执行以下子流程：

1. 解析输入上下文，提取漏洞信息
2. 根据`router.handler_addr`定位到对应的处理函数进行分析
3. 识别认证检查（如需要）
4. 追踪完整执行路径（使用angr符号执行或手动分析）
5. 编写POC脚本：构造HTTP请求、填充恶意payload、处理认证
6. 重置模拟环境
7. 启动模拟（QEMU/Qiling）
8. 发送POC请求
9. 验证漏洞是否可利用
10. **Shell获取识别**：分析漏洞类型判断是否可能获取shell
    - 栈溢出/堆溢出：检查是否可控制返回地址
    - 命令注入：检查是否有system/popen等调用
    - ROP链可行性：检查是否可构建ROP链
11. 如可获取shell，尝试编写exp（ROP链/命令注入反弹shell）
12. 在模拟环境中执行exp验证getshell

### 3.3.5 三级纠错机制

系统实现了三级纠错机制，提高漏洞验证的鲁棒性：

```
第一级: 静态分析误报纠正
  静态分析发现 → vuln-verification验证 → 标记 verified=true/false
  
第二级: POC验证失败调试
  POC验证失败 → GDB调试 → 分析原因 → 重构POC → 重新验证
  
第三级: 模拟运行失败重置
  模拟运行失败 → reset_command → 重新部署 → 再次失败则终止
```

纠错决策由LLM Agent基于分析上下文做出。例如，当POC验证失败时，验证模式会调用MDB-MCP的`gdb_command`工具进行崩溃分析，获取寄存器状态和栈回溯，然后由LLM判断失败原因（payload构造错误、认证绕过失败、或漏洞不可利用），并选择相应的处理策略。

### 3.3.6 静态分析的策略选择

静态分析阶段根据文件大小采用不同的分析策略：

```
┌─────────────────┐
│  获取文件大小    │
└────────┬────────┘
         │
    ┌────┴────┐
    │         │
    ▼         ▼
 ≤100KB     >100KB
    │         │
    ▼         ▼
┌────────┐ ┌────────────┐
│Ghidra  │ │static-     │
│MCP精细 │ │analysis MCP│
│分析    │ │自动化扫描  │
└────────┘ └────────────┘
```

- **小文件（≤100KB）**：使用Ghidra MCP / IDA Pro MCP进行从main函数开始的逐层精细分析
- **大文件（>100KB）**：使用static-analysis MCP（Go扫描器+Semgrep+LLM研判）进行自动化扫描

这一策略选择基于实际经验：对于D-Link DI-8100的`jhttpd`二进制（数MB大小），直接使用Ghidra MCP逐函数分析会导致LLM上下文耗尽；而static-analysis MCP通过Go扫描器预过滤、LLM迭代研判聚焦的方式，有效解决了大文件分析的上下文管理问题。

### 3.3.7 并行与串行执行策略

流水线中不同阶段采用不同的执行策略：

- **信息收集、静态分析、仿真部署、路由定位**：可并行执行（无强依赖），由编排模式按需调度
- **漏洞验证**：串行执行。每个漏洞由`firmware-subtask-dispatcher`派发独立的`firmware-vuln-verification`子任务，任务间串行执行以避免仿真环境资源冲突

串行验证策略的依据：仿真环境（QEMU/Qiling）在同一时刻只能运行一个固件实例，多个POC并行发送会导致端口冲突和状态混乱。系统通过`reset_command`机制在每次验证前重置仿真环境，确保验证结果的可靠性。

---

## 3.4 本章小结

本章完成了系统总体架构的设计工作，主要贡献如下：

1. **提出了"编排层—MCP工具层—本地工具箱"三层架构**。该架构的分层依据并非传统的功能职责分离，而是工具调用方式与LLM上下文占用策略。MCP工具层负责交互式高层探索（反编译、扫描、搜索），本地工具箱负责验证阶段的脚本化分析（构造payload、仿真运行、调试崩溃）。这一设计在保证分析能力的同时，避免了将所有工具注册为MCP工具而占用LLM有限的上下文窗口。

2. **设计了异构工具链的标准化集成方案**。系统集成了5个MCP服务器（静态分析MCP、Ghidra MCP Bridge、MDB-MCP、网页搜索MCP、RAG知识库MCP）和十余种本地工具箱工具（pwntools、angr、qiling、GDB、radare2等）。MCP Server采用基于FastMCP框架的标准化适配器设计，通过`@mcp.tool()`装饰器将Python函数自动注册为MCP工具。Ghidra MCP采用Java插件+Python桥接的双端架构，实现了Ghidra反编译能力的MCP标准化暴露。

3. **构建了基于Kilo CLI模式机制的多阶段漏洞分析流水线模型**。系统通过7个自定义模式定义了从固件信息收集、静态分析、仿真部署、路由定位到漏洞验证的完整工作流。顶层编排模式（firmware-orchestration）通过派发子任务驱动流水线流转，子任务接收完整的上下文注入独立执行。漏洞验证采用串行执行策略避免仿真环境资源冲突，并实现了静态分析误报纠正、POC验证失败调试、仿真环境重置三级纠错机制。

4. **实现了迭代式LLM漏洞研判机制**。静态分析MCP Server中的`IterativePseudoAnalyzer`支持多轮迭代分析——LLM可根据信息不足主动请求更多上下文（调用者、被调用者、全局变量），逐步收敛到确定性判断。在D-Link DI-8100固件上的实验中，扫描200个发现经LLM研判后确认28个真阳性、63个误报、109个需更多上下文，显著降低了误报率。

三层架构与MCP协议的结合，使得本系统在保持工具层高度灵活性的同时，通过上下文占用分层策略实现了LLM有限上下文窗口的高效利用——这是本系统区别于传统自动化漏洞分析框架的核心创新点。
