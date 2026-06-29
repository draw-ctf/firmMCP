# ASIS CTF 2016 b00ks 漏洞汇总

## 二进制程序信息

| 项目 | 详情 |
|------|------|
| **二进制** | b00ks |
| **架构** | x86-64 (64-bit) |
| **保护** | Full RELRO, NX, PIE, No Canary |
| **漏洞数** | 3 |

---

## 漏洞列表

| ID | 类型 | 严重程度 | 状态 |
|----|------|----------|------|
| VULN-001 | Off-by-One Null Byte | Critical | ✅ 已验证 |
| VULN-002 | Information Disclosure | High | ✅ 已验证 |
| VULN-003 | Arbitrary Write | Critical | ✅ 已验证 |

---

## 文件结构

```
Asis_2016_b00ks/
├── b00ks              # 目标二进制
├── exp_books.py       # 原始 exploit
├── exp_ai.py          # AI 增强版 exploit
├── vuln/
│   ├── VULN-001-off-by-one.json
│   ├── VULN-002-info-disclosure.json
│   └── VULN-003-arbitrary-write.json
└── report/
    └── security_report.md
```

---

## 利用方法

```bash
cd Asis_2016_b00ks

# 本地利用
python3 exp_ai.py

# 远程利用
python3 exp_ai.py -t <ip> -p <port>

# 调试模式
python3 exp_ai.py -d
```

---

## 攻击链

1. 创建 32 字节 author name (触发 off-by-one)
2. 创建 book 1 和 book 2 (大块)
3. 泄露 book 1 地址
4. 伪造 book 结构
5. 泄露 libc 地址
6. 覆盖 __free_hook
7. 触发 shell