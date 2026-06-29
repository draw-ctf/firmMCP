---

name: firmware-orchestration

description: 漏洞挖掘任务编排技能。协调整个固件分析工作流，派发子任务并收集结果。

---

# Firmware Orchestration Skill

## Overview

此技能用于编排整个固件漏洞挖掘工作流。

## 任务清单

1. 协调整个固件分析工作流
2. 派发子任务给各子模式
3. 收集子任务返回的脚本/命令
4. 汇总结果生成最终报告
5. 完成任务后直接结束

## 工作流

[步骤1] firmware-information-collection → 收集基本信息
[步骤2] binary-static-analysis → 输出vuln/*.jsonl
[步骤3] binary-emulation → 返回部署脚本
[步骤4] firmware-web-router → 返回路由表+认证
[步骤5] firmware-subtask-dispatcher → 派发漏洞验证
[步骤6] 汇总结果

## 核心原则

1. 派发子任务 - 不直接执行，调用子模式
2. 注入上下文 - 将信息收集结果作为输入
3. 收集脚本 - 子任务返回脚本/命令，不实际运行
