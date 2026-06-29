---

name: binary-static-analysis

description: 二进制静态分析技能。根据文件大小选择分析策略，识别危险函数，输出漏洞列表。

---

# Binary Static Analysis Skill

## Overview

此技能用于对二进制文件进行静态漏洞挖掘。

## 任务清单

1. 获取目标二进制文件信息 (大小、架构、格式)
2. 选择分析策略:
   - 小文件(≤100KB): IDA Pro/Ghidra/Binja MCP
   - 大文件(>100KB): static-analysis MCP
3. 识别危险函数 (strcpy, sprintf, system等)
4. 追踪用户输入数据流
5. 输出 vuln/*.jsonl
6. 完成任务后直接结束

## 分析策略

| 文件大小 | 分析工具 | 策略 |
|---------|---------|------|
| ≤100KB | IDA Pro/Ghidra/Binja MCP | 精细分析 |
| >100KB | static-analysis MCP | 自动化扫描 |

## 危险函数

- strcpy, strcat, sprintf - 缓冲区溢出
- system, exec - 命令执行
- malloc, free - 内存管理
- printf (用户输入) - 格式化字符串
