# 二进制文件漏洞挖掘工作流

你正在帮助进行固件漏洞挖掘分析。按照以下步骤执行完整的工作流，**每个步骤均需派发子任务来完成**:

## 步骤1: 信息收集 (firmware-information-collection)

1. 首先，**派发子任务** → 使用 [firmware-information-collection模式](.kilocodemodes:24) 收集目标程序的基本信息
2. 运行二进制文件信息收集脚本获取: 文件大小、架构、格式、Web服务器类型
4. 识别二进制文件路径
5. 输出标准化上下文: {target_file, arch, format, web_server, binary_path}

## 步骤2: 静态分析 (binary-static-analysis)

1. **派发子任务** → 使用 [binary-static-analysis模式](.kilocodemodes:316) 进行静态分析
2. 根据文件大小选择分析策略:
   - 小文件 (≤100KB): 使用 [IDA Pro MCP](.kilocodemodes:316) / Ghidra MCP / Binja MCP 进行精细分析
   - 大文件 (>100KB): 使用 [static-analysis MCP](.kilocodemodes:316) 进行自动化扫描
2. 从main函数开始逐层分析
3. 识别危险函数调用 (strcpy, sprintf, system, exec等)
4. 追踪用户输入的数据流
5. 输出: vuln/*.jsonl (TRUE_POSITIVE漏洞列表)

## 步骤3: 模拟环境部署 (binary-emulation)

1. **派发子任务** → 使用 [binary-emulation模式](.kilocodemodes:2) 部署模拟环境
2. 根据架构选择模拟工具:
   - QEMU: 用户态/系统态模拟
   - Qiling: 动态插桩
   - FirmAE: 自动化分析
   - Docker: 容器化部署
3. 配置GDB调试端口
4. 提供重置命令 (reset_command)
5. 返回: {部署脚本, reset_command, gdb_port}

## 步骤4: 路由表定位 (firmware-web-router)

1. **派发子任务** → 使用 [firmware-web-router模式](.kilocodemodes:283) 定位Web路由表
2. 搜索关键词: asp, cgi, /goform
3. 定位.rodata/.data段指针数组
4. 解析路由表结构
5. 识别认证检查函数
6. 分析认证绕过点
7. 返回: {router_handler, route_type, authentication}

## 步骤5: 子任务派发 (firmware-subtask-dispatcher)

1. **派发子任务** → 使用 [firmware-subtask-dispatcher模式](.kilocodemodes:44) 读取vuln/*.jsonl
2. 筛选status = "TRUE_POSITIVE"的漏洞
3. 为每个漏洞构造独立的验证上下文:
   - 注入漏洞信息 (vuln_details)
   - 注入路由信息 (router, authentication)
   - 注入模拟环境信息 (emulation)
4. 串行派发 [firmware-vuln-verification子任务](.kilocodemodes:185) (使用new_task工具)
5. 收集每个子任务的验证结果
6. 汇总结果生成最终报告

## 步骤6: 漏洞验证 (firmware-vuln-verification) - 每个漏洞

**此步骤由firmware-subtask-dispatcher为每个TRUE_POSITIVE漏洞串行派发独立的子任务完成**:

1. 解析输入的漏洞上下文
2. 定位到对应的处理函数
3. 识别认证检查 (如需要)
4. 追踪完整执行路径 (使用angr符号执行或手动分析)
5. 编写POC脚本:
   - 构造HTTP请求
   - 填充恶意payload
   - 处理认证(如需要)
6. 重置模拟环境 (执行reset_command)
7. 启动模拟 (QEMU/Qiling)
8. 发送POC请求
9. 验证漏洞是否可利用
10. **Shell获取识别** (新增步骤):
    - 分析漏洞类型判断是否可能获取shell
    - 栈溢出/堆溢出: 检查是否可控制返回地址
    - 命令注入: 检查是否有system/popen等调用
    - ROP链可行性: 检查是否可构建ROP链
11. 如可获取shell，尝试编写exp:
    - 栈溢出: 构建ROP链调用system("/bin/sh")
    - 命令注入: 直接注入反弹shell命令
    - 其他: 根据具体情况构建exp
12. 在模拟环境中执行exp验证getshell

## 步骤7: 纠错处理

### 静态分析误报处理

1. 静态分析可能存在误报
2. 由vuln-verification验证每个漏洞
3. 验证成功 → 标记verified=true
4. 验证失败 → 标记verified=false + 原因

### POC验证失败处理

1. vuln-verification验证失败
2. 使用GDB调试分析失败原因
3. 根据原因选择处理方式:
   - POC构造错误 → 重构POC → 重新验证
   - 认证绕过失败 → 重新分析认证机制
   - 漏洞不可利用 → 标记为验证失败，终止

### 模拟运行失败处理

1. 模拟运行失败
2. 执行reset_command
3. 重新部署环境
4. 再次失败 → 标记环境问题，终止

## 步骤8: 结果汇总

**由firmware-orchestration模式收集所有子任务结果并汇总**:

1. 收集所有漏洞验证结果
2. 生成最终漏洞报告
3. 输出格式:
```json
{
  "total_vulns": 5,
  "verified": 3,
  "failed": 2,
  "results": [
    {"vuln_id": "VULN-001", "status": "VERIFIED", "poc_result": "...", "shell_access": {...}},
    {"vuln_id": "VULN-002", "status": "FAILED", "reason": "..."}
  ]
}
```

## 关键原则

1. **派发而非执行**: orchestration模式不执行具体任务，只派发子任务
2. **上下文注入**: 每个子任务接收完整上下文，避免重复收集
3. **极简数据传输**: 仅传递关键位置标识，节省token
4. **串行验证**: 漏洞验证串行执行，避免资源冲突
5. **Shell优先**: POC验证成功后，优先尝试获取shell
