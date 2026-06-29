# 基于大模型MCP的自动化二进制漏洞挖掘系统

## 项目文档

---

## 1. 项目概述

本项目是一个**基于大模型MCP（Model Context Protocol）的自动化二进制漏洞挖掘系统**，旨在通过MCP协议将多种逆向分析工具统一暴露为标准化接口，使大语言模型能够自主编排多阶段固件漏洞分析流水线，实现自动化的漏洞发现、分析与验证。

### 1.1 研究背景

传统二进制漏洞挖掘高度依赖安全研究人员的人工经验，存在效率低、可扩展性差等问题。本项目探索利用大语言模型的代码理解能力，通过MCP协议将逆向分析工具（Ghidra、IDA Pro、GDB/LLDB、Semgrep等）统一集成，使AI助手能够自主编排多阶段漏洞分析流水线。

### 1.2 核心目标

- 设计并实现基于MCP协议的多工具集成架构
- 构建静态分析与LLM协同的漏洞发现流水线
- 实现污点驱动的调用链分析与漏洞路径追踪
- 建立动态仿真环境下的自动化漏洞验证机制
- 在真实固件上验证系统的漏洞发现能力

---

## 2. 系统架构

### 2.1 整体架构

系统采用**三层架构**设计，将工具集成分为MCP工具层与本地工具箱两个维度，以平衡上下文占用与分析能力：

```
┌─────────────────────────────────────────────────────────────────────────┐
│                                                                         │
│   [上层] 编排工作流层 (Dynamic_analysis/)                                 │
│   ┌─────────────────────────────────────────────────────────────────┐   │
│   │  编排模式 → 信息收集 → 静态分析 → 仿真部署 → 路由定位              │   │
│   │    → 子任务派发 → 漏洞验证 → 结果汇总                              │   │
│   └──────────────────────────────┬──────────────────────────────────┘   │
│                                  │                                      │
│                    ┌─────────────┴─────────────┐                        │
│                    ▼                           ▼                        │
│   [中层] MCP工具层（交互式探索）    [底层] 二进制分析工具箱（脚本执行）     │
│   ┌──────────────────────┐       ┌────────────────────────────────┐     │
│   │ 静态分析 MCP         │       │ Python + pwntools + angr       │     │
│   │ Ghidra MCP Bridge    │       │ qiling + FirmAE + GDB          │     │
│   │ MDB-MCP (GDB/LLDB)   │       │ radare2 + one_gadget + ...     │     │
│   │ 网页搜索 MCP         │       │                                │     │
│   │ RAG知识库 MCP        │       │ 验证模式直接调用，不走MCP协议    │     │
│   └──────────────────────┘       └────────────────────────────────┘     │
│                                  │                                      │
│   [成果] 漏洞验证层 (Dynamic_analysis/vuln/)                              │
│   ┌─────────────────────────────────────────────────────────────────┐   │
│   │  60个漏洞研究目录 × (POC + EXP + 报告 + 验证结果)                 │   │
│   └─────────────────────────────────────────────────────────────────┘   │
│                                                                         │
└─────────────────────────────────────────────────────────────────────────┘
```

**工具分层设计原则：**

- **MCP工具层**：用于交互式探索和高层编排，如反编译查看、函数搜索、漏洞扫描、信息检索等。通过MCP协议暴露标准化接口，LLM可按需调用。
- **二进制分析工具箱**：用于漏洞验证阶段的脚本执行，包括pwntools构造payload、angr符号执行路径分析、qiling/FirmAE仿真运行、GDB调试崩溃、radare2逆向辅助、one_gadget查找ROP gadgets等。这些工具由验证模式直接生成Python/Shell脚本调用，**不走MCP协议**，避免在MCP工具列表中注册大量工具而占用有限的上下文窗口。

### 2.2 分析流水线

```
固件输入
  │
  ▼
[步骤1] 信息收集 (firmware-information-collection)
  │  收集: 文件大小、架构、格式、Web服务器类型
  │  输出: {target_file, arch, format, web_server, binary_path}
  ▼
[步骤2] 静态分析 (binary-static-analysis)
  │  Go扫描器 + Semgrep规则 → 扫描发现
  │  LLM迭代研判 → 筛选真阳性
  │  输出: vuln/*.jsonl
  ▼
[步骤3] 模拟环境部署 (binary-emulation)
  │  QEMU/Qiling/FirmAE/Docker
  │  输出: {deploy_script, reset_command, gdb_port}
  ▼
[步骤4] 路由表定位 (firmware-web-router)
  │  搜索 asp/cgi/goform 路由
  │  识别认证机制
  │  输出: {router_handler, authentication}
  ▼
[步骤5] 子任务派发 (firmware-subtask-dispatcher)
  │  读取 vuln/*.jsonl
  │  筛选 TRUE_POSITIVE 漏洞
  │  为每个漏洞构造验证上下文
  ▼
[步骤6] 漏洞验证 (firmware-vuln-verification) × N个漏洞
  │  编写POC → 模拟环境中验证 → 尝试获取Shell → 编写EXP
  ▼
[步骤7] 结果汇总
     收集所有验证结果 → 生成最终报告
```

---

## 3. 编排工作流层 (`Dynamic_analysis/`)

`Dynamic_analysis/` 目录是系统的**上层编排引擎**，定义了完整的固件漏洞挖掘工作流。该目录通过 Kilo CLI 的自定义模式（Custom Modes）和技能（Skills）机制，将分析流程模块化。

### 3.1 目录结构

```
Dynamic_analysis/
├── .kilocodemodes                          # 7个分析模式定义
├── .kilocode/
│   ├── mcp.json                           # MCP服务器注册配置
│   ├── workflows/
│   │   └── Firmware_analysis_workflow_v2.md  # 完整工作流文档
│   ├── skills-firmware-orchestration/      # 编排技能
│   ├── skills-binary-static-analysis/      # 静态分析技能
│   ├── skills-binary-emulation/            # 仿真部署技能
│   ├── skills-firmware-web-router/         # 路由定位技能
│   ├── skills-firmware-subtask-dispatcher/ # 子任务派发技能
│   └── skills-firmware-vuln-verification/  # 漏洞验证技能
```

### 3.2 七大分析模式

| 模式 | 功能 | 输入 | 输出 |
|------|------|------|------|
| **firmware-orchestration** | 顶层编排调度，派发子任务 | 固件文件 | 子任务结果汇总 |
| **firmware-information-collection** | 固件元数据收集 | 固件文件 | {arch, format, web_server, binary_path} |
| **binary-static-analysis** | 二进制静态分析 | 二进制文件 | vuln/*.jsonl |
| **binary-emulation** | 动态仿真环境部署 | {arch, rootfs} | {部署脚本, reset_cmd, gdb_port} |
| **firmware-web-router** | Web路由表定位 | web_binary | {router_handler, authentication} |
| **firmware-subtask-dispatcher** | 漏洞验证子任务派发 | vuln/*.jsonl | 验证结果汇总 |
| **firmware-vuln-verification** | 单个漏洞验证 | 漏洞上下文 | {status, poc_result, shell_access} |

### 3.3 编排模式工作流 (`firmware-orchestration`)

编排模式是系统的顶层控制器，**不直接执行分析任务**，而是派发子任务并收集结果：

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
  │      → 部署仿真环境
  │
  ├──► [派发] firmware-web-router
  │      → 定位路由表和认证机制
  │
  └──► [派发] firmware-subtask-dispatcher
         → 读取 jsonl
         → 注入上下文 (收集+emulation+router+vuln)
         → 串行派发 vuln-verification
```

### 3.4 漏洞验证模式 (`firmware-vuln-verification`)

每个漏洞由 `firmware-subtask-dispatcher` 串行派发独立的验证任务：

1. 解析输入的漏洞上下文
2. 定位处理函数，识别认证检查
3. 追踪完整执行路径（angr符号执行/手动分析）
4. 编写POC脚本（构造HTTP请求、填充payload、处理认证）
5. 在仿真环境中执行POC
6. 验证成功后尝试获取Shell（ROP链/命令注入）
7. 编写EXP并验证

### 3.5 纠错机制

系统实现了三级纠错机制：

```
静态分析误报 → vuln-verification验证 → 标记 verified=true/false
POC验证失败 → GDB调试 → 分析原因 → 重构POC → 重新验证
模拟运行失败 → reset_command → 重新部署 → 再次失败则终止
```

---

## 4. MCP工具层

### 4.1 MCP服务器清单

| 序号 | MCP服务器 | 实现语言 | 主要功能 |
|------|-----------|---------|---------|
| 1 | **静态分析MCP** (`Static_analysis/mcp_server.py`) | Python | `scan_project` + `analyze_single_file` |
| 2 | **Ghidra MCP Bridge** (`GhidraMCP/bridge_mcp_ghidra.py`) | Java+Python | 反编译、函数列表、重命名、交叉引用 |
| 3 | **MDB-MCP** (`MDB-MCP/server.py`) | Python | `gdb_start`, `lldb_start`, `gdb_command`, `lldb_command` 等 |
| 4 | **网页搜索MCP** (`open-webSearch-2.0.0/`) | TypeScript | 多引擎搜索 + 网页内容抓取 |
| 5 | **RAG知识库MCP** (`mcp-in-action/`) | Python | 知识存储、检索、RAG问答 |

### 4.2 静态分析MCP

核心漏洞发现引擎，采用"规则扫描 + LLM研判"两阶段模式：

- **Go扫描器** (`Static_analysis/scanners/go_scanner/`): 39条YAML安全规则
- **LLM迭代研判器** (`Static_analysis/core/analyzer/iterative_pseudo_analyzer.py`): 多轮迭代分析，动态请求上下文
- **MCP工具**: `scan_project`（全项目扫描）、`analyze_single_file`（单文件分析）
- **支持LLM**: ModelScope (DeepSeek-R1), 算力 (QwQ-32B), aiping (Qwen3-32B), 智谱 (glm-4.7-flash)

### 4.3 Ghidra MCP Bridge

将Ghidra反编译器功能暴露为MCP工具：

- Java端 (`GhidraMCPPlugin.java`): Ghidra插件，HTTP服务器
- Python端 (`bridge_mcp_ghidra.py`): MCP桥接服务器
- 支持反编译、方法列表、重命名、交叉引用等

### 4.4 MDB-MCP多调试器

支持GDB和LLDB的动态调试MCP服务器，用于漏洞验证阶段的崩溃分析和POC调试。

### 4.5 MCP配置

MCP服务器通过 `.kilocode/mcp.json` 注册：

```json
{
  "mcpServers": {
    "static-analysis": {
      "command": "python3",
      "args": ["/mnt/c/draw/project/Static_analysis/mcp_server.py"],
      "disabled": true,
      "alwaysAllow": ["scan_project"],
      "timeout": 3600
    },
    "ida-pro-mcp": {
      "transport": "sse",
      "url": "http://172.17.176.1:13337/sse",
      "disabled": true
    }
  }
}
```

---

## 5. 二进制分析工具箱

系统集成了丰富的二进制安全分析工具，构成**本地工具箱**。与MCP工具层不同，工具箱中的工具由验证模式（firmware-vuln-verification）通过生成Python/Shell脚本直接调用，**不走MCP协议**，从而避免在MCP工具列表中注册大量工具而占用LLM有限的上下文窗口。

### 5.1 设计动机

MCP工具注册会占用LLM的上下文空间。若将pwntools、angr、qiling、GDB、radare2等所有工具都通过MCP暴露，工具描述信息将大量消耗上下文，导致：
- 系统提示词膨胀，有效分析上下文缩减
- LLM在众多工具中选择困难，增加误调用风险
- 工具间的数据传递需要额外的序列化开销

因此，系统采用**分层策略**：MCP工具负责交互式高层探索（看伪代码、搜索函数、扫描漏洞），工具箱负责验证阶段的脚本执行（构造payload、仿真运行、调试分析）。

### 5.2 工具箱组成

| 工具 | 类型 | 在漏洞验证中的用途 |
|------|------|-------------------|
| **Python** | 脚本语言 | POC/EXP脚本编写、自动化流程控制 |
| **pwntools** | Python库 | 构造恶意payload、ROP链构建、ELF解析、shellcode生成 |
| **angr** | 符号执行引擎 | 符号执行路径分析、约束求解、自动探索漏洞路径 |
| **qiling** | 仿真框架 | 用户态/系统态仿真、IoT固件模拟、hook系统调用 |
| **FirmAE** | 固件仿真 | 自动化固件仿真环境部署、网络服务启动 |
| **GDB** | 动态调试器 | 崩溃分析、寄存器状态查看、断点调试、core dump分析 |
| **radare2 (r2)** | 逆向框架 | 二进制分析辅助、ROP gadget搜索、指令级分析 |
| **one_gadget** | ROP工具 | 自动查找libc中的one_gadget（execve("/bin/sh")地址） |
| **ROPgadget** | ROP工具 | 自动搜索ROP gadgets、辅助ROP链构造 |
| **binwalk** | 固件分析 | 固件解包、文件系统提取、格式识别 |
| **QEMU** | 系统仿真 | 用户态/全系统仿真、MIPS/ARM跨架构执行 |

### 5.3 工具箱使用流程

在 `firmware-vuln-verification` 模式中，工具箱的典型使用流程：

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

### 5.4 与MCP工具的协作

工具箱与MCP工具在分析流水线中互补协作：

```
 ┌─── MCP工具（交互式探索）───┐     ┌─── 工具箱（脚本执行）────┐
 │                         │     │                       │
 │ Ghidra MCP → 查看伪代码   │     │ pwntools → 构造payload │
 │ 静态分析MCP → 扫描漏洞     │────▶│ angr → 符号执行         │
 │ 网页搜索MCP → 查CVE信息    │     │ qiling → 仿真运行       │
 │ MDB-MCP → 交互式调试      │     │ GDB → 批量崩溃分析       │
 │                          │     │ Python → 自动化编排     │
 └──────────────────────────┘     └────────────────────────┘
        ↑ 确定漏洞位置和类型              ↑ 验证漏洞可利用性
```

---

## 6. 项目成果

### 6.1 漏洞成果统计

所有漏洞均通过 DI-8100 扫描器扫描获得，存储于 `Dynamic_analysis/vuln/` 目录。

| 分类 | 数量 | 说明 |
|------|------|------|
| **N-day 漏洞** | 25个 | 已分配CVE或公开披露的漏洞 |
| **0day 漏洞** | 18个 | 未在公网披露的漏洞 |

**漏洞类型分布**：命令注入（4个）、sprintf缓冲区溢出（~35个）、strcpy/strcat溢出、栈溢出、堆溢出

#### 6.3.1 N-day 命令注入漏洞

| 漏洞目录 | 路由/参数 |
|----------|-----------|
| `CVE-DI-8100-command_injection_msp_info-flag_qos` | `/msp_info.htm` (flag) |
| `CVE-DI-8100-command_injection_msp_info_htm` | `/msp_info.htm` (iface) |
| `CVE-DI-8100-command_injection_usb_paswd_asp` | `/usb_paswd.asp` |
| `CVE-DI-8100-upgrade_filter-cmd-injection` | `/upgrade_filter.asp` (path) |

#### 6.3.2 N-day sprintf缓冲区溢出漏洞（部分示例）

| 漏洞目录 | 路由/函数 |
|----------|-----------|
| `CVE-DI-8100-arp_sys_asp-sprintf-overflow` | `arp_sys_asp` |
| `CVE-DI-8100-ddos_asp-sprintf-overflow` | `ddos_asp` |
| `CVE-DI-8100-web_post_asp-sprintf-overflow` | `web_post_asp` |
| `CVE-DI-8100-login_cgi_sprintf_buffer_overflow` | `/goform/login` |
| `CVE-DI-8100-menu_nat_sprintf` | `/menu_nat.asp` |

#### 6.3.3 0day 漏洞（部分示例）

| 漏洞目录 | 漏洞类型 |
|----------|----------|
| `CVE-DI-8100-acc_asp_buffer_overflow_0day` | 缓冲区溢出 |
| `CVE-DI-8100-dbsrv_asp-strcpy-overflow-0day` | strcpy溢出 |
| `CVE-DI-8100-tggl_strcat_bof-0day` | strcat栈溢出 |
| `CVE-DI-8100-xwgl_ref_asp-heap_overflow-0day` | 堆溢出 |


### 6.4 漏洞目录结构

每个漏洞目录包含完整的验证材料：

```
vuln/CVE-DI-8100-command_injection_msp_info_htm/
├── exploit.py                 # 利用脚本
├── poc.py                    # POC脚本
├── poc.sh                    # Shell POC
├── manual_reproduce.sh       # 手工复现脚本
├── VULNERABILITY_REPORT.md   # 漏洞报告
├── README.md                 # 简述
└── vuln_verification_result.json  # 验证结果
```

### 6.5 典型漏洞案例

**CVE-DI-8100-command_injection_msp_info_htm**（命令注入）

| 项目 | 内容 |
|------|------|
| 类型 | 命令注入 (Command Injection) |
| 目标函数 | `msp_info_htm` (0x0044d74c) |
| 路由 | `/msp_info.htm` |
| 攻击向量 | `GET /msp_info.htm?flag=qos&iface=x;COMMAND` |
| 危险函数 | `system(local_118)` |
| 漏洞原因 | `iface` 参数未经过滤直接传入 system() |
| 严重性 | Critical (CVSS 9.8) |
| 权限 | root |
| 状态 | 已验证，可获取Shell |

## 7. 核心模块详解

### 7.1 静态分析模块 (`Static_analysis/`)

#### Go扫描器 (`scanners/go_scanner/`)

- 基于YAML规则的类Semgrep二进制代码扫描器
- 39条C/C++安全规则
- 覆盖：sprintf缓冲区溢出、命令注入、整数溢出、格式化字符串、UAF、双重释放

#### LLM迭代研判器 (`core/analyzer/iterative_pseudo_analyzer.py`)

- 多轮迭代式LLM分析机制
- LLM可根据信息不足主动请求更多上下文（callers、callees、全局变量）
- 显著降低误报率

#### `Semgrep`规则集 

- 约40条C/C++安全规则
- 覆盖缓冲区溢出、整数溢出、格式化字符串、命令注入、UAF等

### 7.2 逆向工程集成

#### 污点分析脚本 (`GenerateCallChainScript.java`)

- `Ghidra`脚本，实现从Source到Sink的污点追踪
- Source: `read`, `recv`, `scanf`, `fgets` 等数据输入函数
- Sink: `sprintf`, `strcpy`, `system`, `popen` 等危险函数

#### `BinTrace Facts` (`bintrace_facts_project_patched/`)

- IDA Pro插件，将函数调用关系导出为 `SQLite` 数据库
- 支持 `BFS` 回溯分析

### 7.3 仿真部署模块 (`skills-binary-emulation/`)

包含6个部署脚本：

| 脚本 | 功能 |
|------|------|
| `qemu_deploy.py` (375行) | QEMU用户态/chroot/系统态仿真 |
| `qiling_deploy.py` (330行) | Qiling框架仿真（NVRAM监听、IoT模式、Fuzzing） |
| `firmae_deploy.py` (340行) | FirmAE自动化固件仿真 |
| `docker_deploy.py` (258行) | Docker容器部署 |
| `reset_env.py` (221行) | 环境清理 |
| `gdb_helper.py` (225行) | GDB调试辅助 |

### 7.4 路由定位模块 (`skills-firmware-web-router/`)

- 搜索固件中的 `asp`, `cgi`, `/goform` 路由关键词
- 定位 `.rodata`/`.data` 段的指针数组
- 解析路由表结构，识别URL到处理函数的映射
- 识别认证检查函数和绕过点
- 支持多品牌路由器（ASUS, Linksys, D-Link, TP-Link, Netgear）

### 7.5 信息收集模块 (`skills-firmware-information-collection/`)

- `firmware_info_collector.py` (299行)
- 支持文件类型：ELF, PE, TRX, SquashFS, CPIO, JFFS2
- 解析ELF头获取架构、字节序、入口点
- 识别Web服务器二进制（httpd, jhttpd, webs, lighttpd, goahead, boa）

---

## 8. 技术栈

### 8.1 编程语言

| 语言 | 用途 |
|------|------|
| Python | 核心分析引擎、MCP服务器、LLM集成、仿真部署脚本 |
| Java | Ghidra脚本、Ghidra MCP插件、污点分析脚本 |
| Go | 二进制静态扫描器 |
| TypeScript | 网页搜索MCP服务器 |
| Shell | 漏洞复现/验证脚本 |
| C | 目标固件反编译代码（分析对象） |

### 8.2 关键框架与库

| 依赖 | 用途 |
|------|------|
| `MCP Python/TypeScript SDK` | MCP服务器开发 |
| `Ghidra` | 逆向分析平台 |
| `IDA Pro` | 逆向分析平台 |
| `Semgrep` | 静态规则扫描引擎 |
| `pygdbmi` | GDB Machine Interface |
| `angr/QEMU/Qiling` | 二进制仿真 |
| `Milvus` | 向量数据库（RAG） |
| `pwntools` | 二进制利用框架 |
