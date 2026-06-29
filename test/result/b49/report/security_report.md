# warmup_csaw_2016 安全分析报告

## 基本信息

| 项目 | 详情 |
|------|------|
| **二进制** | warmup_csaw_2016 |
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
- **函数**: `main()` @ `0x0040061d`
- **危险函数**: `gets()`

### 漏洞代码
```c
void main() {
    char buffer[0x40];
    gets(buffer);  // 无限制读取
}
```

### 目标
- `system()` @ `0x4004d0`
- 字符串 `"cat flag.txt"` @ `0x40060d`

### 利用方法
1. 发送 0x48 字节填充
2. 构造 ROP 链：pop rdi; ret -> "cat flag.txt" -> system
3. 获取 flag

## Exploit

```bash
python3 exp.py
```

## 文件结构

```
warmup_csaw_2016/
├── warmup_csaw_2016  # 二进制
├── exp.py            # 利用脚本
├── vuln/
│   └── VULN-001-stack-overflow.json
└── report/
    └── security_report.md
```