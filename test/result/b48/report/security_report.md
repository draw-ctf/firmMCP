# pwn1_sctf_2016 安全分析报告

## 基本信息

| 项目 | 详情 |
|------|------|
| **二进制** | pwn1_sctf_2016 |
| **架构** | i386 (32-bit) |
| **类型** | Stack Buffer Overflow (Character Expansion) |
| **严重程度** | Critical |

## 保护机制

| 保护 | 状态 |
|------|------|
| RELRO | Partial |
| Canary | No |
| NX | Enabled |
| PIE | No |

## 漏洞分析

### 漏洞位置
- **函数**: `vuln()` @ `0x080491af`
- **危险函数**: `fgets()` + 字符替换

### 漏洞机制
程序将输入中的 'I' 替换为 'you'：
- 每个 'I' 变成 3 字节 'you'
- 20 个 'I' = 60 字节（正好填满缓冲区）
- 继续添加可溢出到返回地址

### 利用方法
1. 发送 20 个 'I' 字符（扩展为 60 字节）
2. 添加 4 字节覆盖 saved ebp
3. 添加返回地址指向 `get_flag()`
4. 获取 flag

## Exploit

```bash
python3 exp.py
```

## 文件结构

```
pwn1_sctf_2016/
├── pwn1_sctf_2016  # 二进制
├── exp.py          # 利用脚本
├── vuln/
│   └── VULN-001-stack-overflow.json
└── report/
    └── security_report.md
```