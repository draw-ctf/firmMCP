# BinTrace Facts

将 IDA/IDA Pro 的二进制分析结果导出为 SQLite 数据库，并提供外部回溯分析工具。

## 概述

BinTrace Facts 是一个双组件系统：

1. **IDAPython 插件**：在 IDA Pro 内运行，将程序的"事实"（函数、调用边、可选的反编译代码）导出到 SQLite 数据库
2. **外部 CLI 工具**：基于导出的数据库，执行反向/正向回溯分析，生成适合 LLM 或人工分析使用的上下文包

## 目录结构

```
bintrace_facts_project_patched/
├── bintrace_facts.py          # IDA 插件入口文件
├── bintrace_facts/            # IDA 插件核心模块
│   ├── __init__.py            # 包标记
│   ├── plugin.py              # 插件 UI 和动作处理
│   ├── db.py                  # SQLite 数据库操作封装
│   ├── schema.py              # 数据库表结构定义
│   ├── collector.py           # 收集函数、调用、导入等信息
│   └── decompiler.py          # Hex-Rays 反编译器封装
├── core/
│   ├── __init__.py
│   └── store.py               # SQLite 数据库读取接口
├── analysis/
│   ├── __init__.py
│   ├── backtrace.py           # 回溯算法（向上/向下追踪调用路径）
│   └── context_pack.py        # 将路径转换为上下文块
├── apps/
│   ├── __init__.py
│   └── cli.py                 # 命令行工具入口
└── README.md
```

## 数据库架构

| 表名 | 描述 |
|------|------|
| `meta` | 元信息（IDB 路径、分析时间等） |
| `functions` | 所有函数（fid、起始/结束地址、名称、段、标志） |
| `imports` | 导入表（地址、名称、模块） |
| `calls` | 调用边（调用者、目标、调用点、类型） |
| `code_cache` | 可选的代码缓存（反编译伪代码 + 汇编） |

### 调用类型 (kind)

- `direct`：直接调用
- `indirect`：间接调用（目标地址为 NULL）
- `import_or_ext`：导入/外部函数调用

## 使用方法

### 第一步：安装 IDA 插件

将以下文件复制到 IDA 插件目录：

- `bintrace_facts.py`
- `bintrace_facts/` 目录

插件目录位置：
- Windows：`%IDAUSR%\plugins\bintrace_facts\`
- macOS/Linux：`~/.idapro/plugins/bintrace_facts/`

> 注意：IDA 默认只扫描 plugins 目录下的 `*.py` 文件（不递归扫描子目录），因此需要顶层入口文件 `bintrace_facts.py` 来暴露 `PLUGIN_ENTRY()`。

### 第二步：在 IDA 中导出数据

1. 打开 IDA，加载目标二进制文件
2. 等待自动分析完成
3. 菜单：`Edit → Plugins → BinTrace Facts`
4. 选择操作：
   - **Export facts to SQLite…**：导出函数、调用、导入等基本事实
   - **Build code cache for current function**：为当前光标所在函数缓存反编译代码（快速）
   - **Build code cache for all functions**：为所有函数缓存反编译代码（较慢）

### 第三步：运行外部分析

在普通 Python 环境中使用 CLI 工具：

```bash
python -m apps.cli --db /path/to/facts.sqlite --start memcpy --depth 6 --mode callers --prefer pseudo --out report.json
```

参数说明：

| 参数 | 说明 |
|------|------|
| `--db` | SQLite 数据库路径（由 IDA 导出） |
| `--start` | 起始函数名、fid（十进制）或地址（十六进制，如 0x401000） |
| `--depth` | 最大回溯深度，默认 6 |
| `--max-paths` | 最大路径数量，默认 200 |
| `--mode` | `callers`：向上回溯（找到调用者）；`callees`：向下回溯（找到被调用者） |
| `--prefer` | 首选代码类型：`pseudo`（反编译代码）或 `asm`（汇编） |
| `--out` | 输出 JSON 文件路径 |

## 输出格式

`report.json` 包含：

- `paths`：回溯路径数组，每条路径是从起点到终端的函数 fid 列表
- `contexts`：每个函数的上下文块，包含元信息、缓存的代码（伪代码或汇编）及其邻域信息

## 常见问题

### 反编译代码为空

如果 `code_cache.pseudo` 字段为空，最常见的原因：

1. **当前架构没有 Hex-Rays 反编译器**：例如只有 IDA Pro 但没有 ARM/MIPS/x64 的反编译器模块
2. **Hex-Rays 初始化失败**：许可证或安装问题
3. **特定函数反编译失败**：某些函数无法干净地反编译
4. **自动分析未完成**：等待 IDA 显示 "Auto-analysis complete"

插件会在反编译失败时在 Output 窗口输出调试信息。

## 示例

假设导出的数据库 `mybinary.sqlite` 包含函数 `main`，执行：

```bash
python -m apps.cli --db mybinary.sqlite --start main --depth 4 --mode callers --prefer pseudo --out analysis.json
```

这将生成从 `main` 向上回溯最多 4 层的所有调用路径及其上下文。