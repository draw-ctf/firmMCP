# CISCN 2019 n_1 安全分析报告

## 基本信息

| 项目 | 详情 |
|------|------|
| **二进制** | ciscn_2019_n_1 |
| **架构** | x86-64 (64-bit) |
| **类型** | Stack Buffer Overflow |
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
- **函数**: `func()` @ `0x00400676`
- **危险函数**: `gets()`

### 漏洞代码
```c
void func() {
    char buffer[0x30];
    gets(buffer);  // 无限制读取
    // ...
    if (float_value == 11.28125) {
        system("cat /flag");
    }
}
```

### 利用方法
1. 发送 0x38 字节填充
2. 覆盖返回地址为 `0x4007cc` (system("cat /flag"))
3. 获取 flag

## Exploit

```bash
python3 exp.py
```

## 文件结构

```
ciscn_2019_n_1/
├── ciscn_2019_n_1  # 二进制
├── exp.py          # 利用脚本
├── vuln/
│   └── VULN-001-stack-overflow.json
└── report/
    └── security_report.md
```