---

name: firmware-subtask-dispatcher

description: 漏洞验证子任务派发技能。读取漏洞jsonl文件，筛选TRUE_POSITIVE漏洞，为每个漏洞串行派发独立的验证子任务。

---

# Firmware Subtask Dispatcher Skill

## Overview

此技能用于将漏洞验证任务派发给下游模式。

## 任务清单

1. 读取 `vuln/*.jsonl` 文件
2. 筛选 `status = "TRUE_POSITIVE"` 的漏洞
3. 为每个漏洞构造验证上下文
4. 使用 `new_task` 工具串行派发 `firmware-vuln-verification` 子任务
5. 收集验证结果并汇总
6. 完成任务后直接结束

## 输入源

- `vuln/*.jsonl`: 静态分析输出的漏洞列表
- 筛选条件: `status = "TRUE_POSITIVE"`

## 输出格式

```json
{
  "total_vulns": 5,
  "verified": 3,
  "failed": 2,
  "results": [
    {"vuln_id": "VULN-001", "status": "VERIFIED", "poc_result": "..."},
    {"vuln_id": "VULN-002", "status": "FAILED", "reason": "..."}
  ]
}
```
