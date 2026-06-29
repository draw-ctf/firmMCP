# firmMCP

`firmMCP` 是一个面向二进制分析、调试自动化和漏洞研究的 MCP 工具集仓库。仓库里收集了若干可独立使用的 MCP 服务、分析脚本、测试样本和实验数据，目标是把逆向分析工具、调试器、静态扫描器和检索组件组织成可复用的研究工作台。

## 仓库内容

当前仓库已经上传的主要模块如下：

- `Static_analysis/`
  面向二进制与代码扫描的静态分析模块，包含规则、扫描器、MCP 服务端和 LLM 协同分析逻辑。
- `GhidraMCP/`
  Ghidra MCP Bridge，对外提供反编译、函数浏览、交叉引用等能力。
- `MDB-MCP/`
  面向 `gdb` / `lldb` 的调试 MCP 服务，便于把调试会话接入自动化流程。
- `mcp-in-action/`
  RAG / Milvus 相关示例代码与服务实现。
- `open-webSearch-2.0.0/`
  多引擎网页搜索 MCP 服务。
- `bintrace_facts_project_patched/`
  二进制事实导出与分析相关的补丁版脚本。
- `ida-scripts/`
  IDA 辅助脚本与导出逻辑。
- `test/`
  测试样本、分析产物、漏洞报告、导出结果和实验数据。
- `test_data/`
  固件测试输入样本。

## 目录结构

```text
firmMCP/
├── GhidraMCP/
├── MDB-MCP/
├── Static_analysis/
├── bintrace_facts_project_patched/
├── ida-scripts/
├── mcp-in-action/
├── open-webSearch-2.0.0/
├── test/
├── test_data/
├── install.sh
└── README.md
```

## 使用方式

先克隆仓库：

```bash
git clone git@github.com:draw-ctf/firmMCP.git
cd firmMCP
```

然后按模块进入对应目录查看其依赖和启动方式：

- Python 项目通常查看 `requirements.txt` 或 `pyproject.toml`
- Node/TypeScript 项目通常查看 `package.json`
- 每个子目录如有自己的 `README.md`，应以子目录说明为准

## 当前仓库状态说明

这不是完整的本地研究工作区镜像，而是清理后的可公开版本。为避免把本地敏感材料和大体积运行产物一并上传，仓库做了如下处理：

- 已排除 `.env`、证书、私钥、数据库、本地缓存和运行卷
- `MDB-MCP/` 已作为普通目录并入，不再保留嵌套 Git 元数据
- 根目录 `.gitignore` 已针对当前仓库结构做过清理

## 未纳入仓库的目录

以下目录目前仍未上传，原因是包含本地敏感信息、认证材料、解包结果或体积较大的中间数据：

- `Dynamic_analysis/`
- `attachment/`

## 备注

`test/` 与 `test_data/` 中包含样本二进制、导出结果、漏洞报告、固件压缩包和实验数据，适合复现实验或做回归验证，但不应默认视为生产可部署内容。
