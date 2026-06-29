# 漏洞汇总

## 二进制程序列表

| 二进制 | 架构 | 类型 | 漏洞数 | 可利用 |
|--------|------|------|--------|--------|
| heapcreator | x86-64 (64-bit) | CTF 训练题 | 3 | ✅ 已验证 |

---

## 漏洞列表

### heapcreator

| ID | 类型 | 严重程度 | 文件 | 状态 |
|----|------|----------|------|------|
| VULN-001 | Heap Overflow (Off-by-One) | Critical | edit_heap | ✅ 已验证 |
| VULN-002 | Information Disclosure | High | show_heap | ✅ 已验证 |
| VULN-003 | GOT Overwrite | Critical | edit_heap | ✅ 已验证 |

---

## 文件结构

```
hitcontraning_lab13/
├── heapcreator           # 目标二进制 (64-bit)
├── heapcreator.c         # 源代码
├── libc.so.6             # 提供的 libc
├── exp.py                # 原始 exploit
├── exp_ai.py             # AI 增强版 exploit
├── vuln/                 # 漏洞详情目录
│   ├── VULN-001-heap-overflow.json
│   ├── VULN-002-info-disclosure.json
│   └── VULN-003-got-overwrite.json
└── report/               # 报告目录
    └── security_report.md
```

---

## 利用验证

### heapcreator exploit 测试

```bash
python3 exp_ai.py
```

**预期结果**:
```
[*] Starting Heap Overflow Exploit
[*] Created heap with size 24
[*] Created heap with size 16
[*] Edited heap 0
[*] Deleted heap 1
[*] Created heap with size 48
[+] free@libc: 0x7f...
[+] libc base: 0x7f...
[+] system@libc: 0x7f...
[+] Got shell!
```

---

## 使用说明

### 运行 exploit

```bash
cd hitcontraning_lab13

# 本地利用
python3 exp_ai.py

# 远程利用
python3 exp_ai.py -t <target_ip> -p <port>

# 调试模式
python3 exp_ai.py -d
```

### 查看漏洞详情

```bash
# 查看所有漏洞
cat vuln/*.json | jq .

# 查看特定漏洞
cat vuln/VULN-001-heap-overflow.json | jq .
```

### 查看报告

```bash
cat report/security_report.md
```