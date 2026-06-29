---

name: firmware-vuln-verification

description: 漏洞验证技能。接收漏洞上下文，编写POC，在模拟环境中验证漏洞可利用性，尝试获取shell。

---

# Firmware Vulnerability Verification Skill

## Overview

此技能用于验证单个漏洞的可利用性。

## 任务清单

1. 接收漏洞上下文 (来自dispatcher)
2. 编写POC脚本
3. 在模拟环境验证漏洞
4. 尝试获取shell (如可利用)
5. 输出验证结果
6. 完成任务后直接结束

## 验证流程

1. 解析输入上下文，提取漏洞信息
2. 定位到对应的处理函数
3. 识别认证检查 (如需要)
4. 追踪完整执行路径
5. 编写POC脚本:
   - 构造HTTP请求
   - 填充恶意payload
   - 处理认证(如需要)
6. 重置模拟环境
7. 启动模拟 (QEMU/Qiling)
8. 发送POC请求
9. 验证漏洞是否可利用

## Shell获取识别

- 栈溢出/堆溢出: 检查是否可控制返回地址
- 命令注入: 检查是否有system/popen等调用
- ROP链可行性: 检查是否可构建ROP链

## 输出格式

```json
{
  "vuln_id": "VULN-001",
  "status": "VERIFIED|FAILED|NEED_DEBUG",
  "poc_result": {...},
  "shell_access": {
    "possible": true,
    "method": "rop_chain",
    "exp_result": "..."
  }
}
```
