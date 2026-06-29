# 2017-UIUCTF-pwn200-GoodLuck 格式化字符串漏洞分析报告

## 1. 执行摘要

| 项目 | 详情 |
|------|------|
| 目标程序 | goodluck |
| 架构 | amd64 (64位) |
| 漏洞类型 | 格式化字符串漏洞 - 栈数据泄露 |
| 安全保护 | Partial RELRO, Canary, NX, No PIE |
| 危害等级 | 中等 |
| 利用难度 | 简单 |

## 2. 漏洞概述

### 2.1 漏洞描述

程序将flag字符串存储在main函数的局部变量中(栈上)，然后读取用户输入并直接传递给`printf`函数。由于flag在栈上，可以通过格式化字符串直接泄露。

### 2.2 源代码分析

```c
#include <stdio.h>
int main() {
  char flag[100] = "flag{this_is_flag}";
  char input[512];
  read(0, input, 512);
  printf(input);  // 漏洞点
  printf("flag is on the stack");
  return 0;
}
```

### 2.3 漏洞成因

程序将敏感数据(flag)存储在栈上，同时存在格式化字符串漏洞，攻击者可以直接泄露栈上的flag。

## 3. 安全保护分析

| 保护机制 | 状态 | 影响 |
|---------|------|------|
| RELRO | Partial | GOT表可写 |
| Stack Canary | 启用 | 无法直接覆盖返回地址 |
| NX | 启用 | 无法执行栈上代码 |
| PIE | 未启用 | 程序地址固定 |

## 4. 漏洞利用分析

### 4.1 栈布局分析

```
+------------------+ <- 高地址
| 返回地址          |
+------------------+
| saved RBP        |
+------------------+
| canary           |
+------------------+
| ...              |
+------------------+
| flag[100]        | <- 偏移9
+------------------+
| input[512]       |
+------------------+ <- 低地址 (RSP)
```

### 4.2 利用策略

1. **分析栈布局**: 确定flag在栈上的偏移量
2. **构造payload**: 使用`%9$s`泄露栈上的字符串
3. **获取flag**: 发送payload并接收flag

### 4.3 关键偏移

| 偏移 | 内容 | 用途 |
|------|------|------|
| 9 | flag字符串 | 泄露flag |

### 4.4 64位程序格式化字符串

在64位程序中，前6个参数通过寄存器传递(RDI, RSI, RDX, RCX, R8, R9)，从第7个参数开始使用栈传递。格式化字符串本身通常在偏移6或更高。

## 5. 漏洞验证

### 5.1 PoC

```python
# 构造泄露payload
payload = "%9$s"

# 发送payload
sh.sendline(payload)

# 接收flag
flag = sh.recv()
```

### 5.2 预期结果

成功泄露flag字符串。

## 6. 影响范围

- 可以泄露栈上的敏感数据
- 可以泄露程序内存中的任意地址内容

## 7. 修复建议

### 7.1 代码修复

```c
// 修复前
printf(input);

// 修复后
printf("%s", input);
```

### 7.2 敏感数据处理

- 不要在栈上存储敏感数据
- 使用后立即清零敏感数据
- 从文件读取flag而非硬编码

### 7.3 编译选项

```bash
# 启用更多安全保护
gcc -Wl,-z,relro,-z,now -fstack-protector-strong -o goodluck goodluck.c
```

## 8. 参考资料

- [CWE-134: Use of Externally-Controlled Format String](https://cwe.mitre.org/data/definitions/134.html)
- [Format String Attack - OWASP](https://owasp.org/www-community/attacks/Format_string_attack)
