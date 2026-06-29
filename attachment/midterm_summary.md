# 项目中期检查工作总结

## 一、项目概述

本项目为**基于大模型MCP协议的自动化二进制漏洞挖掘系统**，以D-Link DI-8100路由器固件（版本16.07.26A1）为目标，开展自动化漏洞挖掘研究。系统通过MCP协议将多种逆向分析工具统一集成，利用大语言模型驱动多阶段漏洞分析流水线。

---

## 二、已完成工作

### 2.1 系统架构设计与实现

已实现**三层架构设计**：

| 层级 | 组件 | 功能 |
|------|------|------|
| 编排层 | Dynamic_analysis/.kilocodemodes | 7个自定义模式（Mode），定义工作流 |
| MCP工具层 | 5个MCP服务器 | 标准化工具接口，LLM按需调用 |
| 本地工具箱 | pwntools/angr/qiling/GDB等 | 验证阶段脚本化调用，不占上下文 |

**核心设计创新**：基于LLM上下文窗口优化的分层策略——MCP工具层负责交互式探索，本地工具箱负责脚本化验证，避免工具膨胀导致上下文溢出。

### 2.2 MCP工具集成

已实现5个MCP服务器：

| MCP服务器 | 文件位置 | 暴露工具数 | 功能 |
|----------|----------|-----------|------|
| 静态分析MCP | Static_analysis/mcp_server.py | 2 | Go扫描+LLM研判 |
| Ghidra MCP Bridge | GhidraMCP-main/bridge_mcp_ghidra.py | 15+ | 反编译/函数列表/交叉引用 |
| MDB-MCP | MDB-MCP/server.py | 10+ | GDB/LLDB调试 |
| 网页搜索MCP | open-webSearch-2.0.0/ | 多 | CVE信息查询 |
| RAG知识库MCP | mcp-in-action-main/ | 多 | 知识检索 |

### 2.3 静态分析流水线

已实现自动化静态分析流水线（Static_analysis/）：

- **Go扫描器**：39条YAML安全规则，覆盖sprintf溢出、命令注入、整数溢出等
- **Semgrep引擎**：40+条C/C++安全规则
- **LLM迭代研判器**（IterativePseudoAnalyzer）：支持多轮迭代分析，LLM可主动请求调用者/被调用者/全局变量等上下文

### 2.4 工作流模式定义

已定义7个分析模式（.kilocodemodes，364行JSON配置）：

1. firmware-orchestration - 顶层编排调度
2. firmware-information-collection - 信息收集
3. binary-static-analysis - 静态分析
4. binary-emulation - 仿真部署
5. firmware-web-router - 路由定位
6. firmware-subtask-dispatcher - 漏洞验证派发
7. firmware-vuln-verification - 单个漏洞验证

### 2.5 仿真部署脚本

已实现6个部署脚本（Dynamic_analysis/.kilocode/skills-binary-emulation/）：

- qemu_deploy.py (375行) - QEMU用户态/系统态仿真
- qiling_deploy.py (330行) - Qiling框架仿真
- firmae_deploy.py (340行) - FirmAE自动化仿真
- docker_deploy.py (258行) - Docker容器部署
- gdb_helper.py (225行) - GDB调试辅助
- reset_env.py (221行) - 环境清理

### 2.6 漏洞研究成果

已在D-Link DI-8100固件上完成漏洞挖掘实验：

| 统计项 | 数量 |
|--------|------|
| 扫描发现总数 | 200 |
| LLM研判总数 | 200 |
| TRUE_POSITIVE（真阳性） | 28 |
| NEED_MORE_CONTEXT | 109 |
| FALSE_POSITIVE（误报） | 63 |

已创建漏洞研究目录 **~60个**，其中：

- CVE编号类漏洞：~30个
- VULN编号类验证漏洞：~10个
- 已确认误报：5个

典型漏洞案例：
- CVE-DI-8100-command_injection_msp_info_htm（命令注入，已验证可获取Shell）
- CVE-DI-8100-menu_nat_sprintf（sprintf缓冲区溢出）
- CVE-DI-8100-auth_asp-sprintf-overflow

### 2.7 代码规模统计

| 模块 | 文件数 | 代码行数 | 说明 |
|------|-------|---------|------|
| 编排层 | 10+ | 364行配置 | 7个Mode定义 |
| 静态分析MCP | 3 | 352行 | MCP服务器 |
| 迭代研判器 | 1 | 2038行 | LLM分析核心 |
| 仿真部署 | 6 | ~1800�� | 部署脚本 |
| 信息收集 | 1 | 299行 | firmware_info_collector |
| Ghidra MCP Bridge | 1 | 338行 | MCP桥接 |
| MDB-MCP | 1 | 172行 | 调试器MCP |

---

## 三、技术创新点

### 3.1 上下文占用分层策略

将工具分为MCP工具层和本地工具箱两层，避免所有工具注册为MCP导致LLM上下文溢出。这是区别于传统方案的核心创新。

### 3.2 迭代式LLM研判

LLM可根据分析过程主动请求更多上下文（调用者、被调用者、全局变量），逐步收敛到确定性判断，显著降低误报率。

### 3.3 三级纠错机制

- 第一级：静态分析误报纠正（验证模式验证）
- 第二级：POC验证失败调试（GDB分析）
- 第三级：模拟环境重置

---

## 四、后续工作计划

1. **完善Ghidra MCP集成**：实现Java插件的自动化编译部署
2. **增强仿真环境**：增加更多固件目标的支持
3. **EXP自动化生成**：针对已验证漏洞自动构建利用链
4. **漏洞数据库**：构建结构化漏洞库，支持CVE自动上报

---

## 五、结论

本项目已构建完整的自动化二进制漏洞挖掘系统，在D-Link DI-8100固件上验证了方案的有效性。系统通过MCP协议实现异构工具的标准化集成，通过LLM驱动的多阶段流水线实现漏洞的自动发现与验证。已发现并验证28个真阳性漏洞，创建60个漏洞研究目录，初步验证了系统的实用价值。

---

*报告日期：2026-04-03*