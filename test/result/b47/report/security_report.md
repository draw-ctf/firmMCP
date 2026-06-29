# pwn1 安全分析报告

## 基本信息

| 项目 | 详情 |
|------|------|
| **二进制** | pwn1 |
| **架构** | x86-64 (64-bit) |
| **类型** | Stack Buffer Overflow |
| **严重程度** | Critical |

## 保护机制

| 保护 | 状态 |
|------|------|
| RELRO | Partial |
| Canary | No |
| NX | Enabled (RWX segments) |
| PIE | No |

## 漏洞分析

### 漏洞位置
- **函数**: `main()` @ `0x00401142`
- **危险函数**: `gets()`
- **目标函数**: `fun()` @ `0x00401186`

### 漏洞代码
```c
void main() {
    char buffer[0xf];
    gets(buffer);  // 无限制读取
    puts(buffer);
}

void fun() {
    system("/bin/sh");  // 目标!
}
```

### 利用方法
1. 发送 0x17 字节填充
2. 添加 ret gadget 用于栈对齐
3. 覆盖返回地址为 `fun()` @ `0x401186`
4. 获取 shell

## Exploit 验证

```
uid=1000(draw) gid=1000(draw) ...
```

## Exploit

```bash
python3 exp.py
```

## 文件结构

```
pwn1/
├── pwn1            # 二进制
├── exp.py          # 利用脚本
├── vuln/
│   └── VULN-001-stack-overflow.json
└── report/
    └── security_report.md
```