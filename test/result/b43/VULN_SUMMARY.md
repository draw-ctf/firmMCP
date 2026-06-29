# 漏洞汇总

## 二进制程序列表

| 二进制 | 架构 | 类型 | 漏洞数 | 可利用 |
|--------|------|------|--------|--------|
| hacknote | i386 (32-bit) | CTF 训练题 | 4 | ✅ 已验证 |
| use_after_free | x86-64 (64-bit) | 演示程序 | 1 | 演示用 |

---

## 漏洞列表

### hacknote

| ID | 类型 | 严重程度 | 文件 | 状态 |
|----|------|----------|------|------|
| VULN-001 | Use-After-Free | Critical | del_note | ✅ 已验证 |
| VULN-002 | Dangling Pointer | High | print_note | ✅ 已验证 |
| VULN-003 | Heap Metadata | High | add_note | ✅ 已验证 |
| VULN-004 | Missing NULL Check | Medium | del_note | ✅ 已验证 |

### use_after_free

| ID | 类型 | 严重程度 | 文件 | 状态 |
|----|------|----------|------|------|
| VULN-005 | Use-After-Free | Critical | main | 演示程序 |

---

## 文件结构

```
hitcon-training-hacknote/
├── hacknote              # 目标二进制 (32-bit)
├── hacknote.c            # 源代码
├── use_after_free        # 演示二进制 (64-bit)
├── use_after_free.c      # 演示源代码
├── exp.py                # 原始 exploit
├── exp_ai.py             # AI 增强版 exploit
├── exp_uaf_demo.py       # UAF 演示分析脚本
├── vuln/                 # 漏洞详情目录
│   ├── VULN-001-uaf.json
│   ├── VULN-002-dangling-pointer.json
│   ├── VULN-003-heap-metadata.json
│   ├── VULN-004-missing-null-check.json
│   └── VULN-005-uaf-demo.json
└── report/               # 报告目录
    ├── security_report.md
    └── uaf_demo_report.md
```

---

## 利用验证

### hacknote exploit 测试结果

```
[*] Starting Use-After-Free Exploit
[*] Step 1: Allocating two notes...
[*] Step 2: Freeing both notes...
[*] Step 3: Allocating malicious note...
[*] Step 4: Triggering exploit...
[+] Exploit executed!
[+] Output: flag
{use_after_free}
```

**状态**: ✅ 成功获取 flag

---

## 使用说明

### 运行 exploit

```bash
cd hitcon-training-hacknote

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
cat vuln/VULN-001-uaf.json | jq .
```

### 查看报告

```bash
# 主报告
cat report/security_report.md

# UAF 演示报告
cat report/uaf_demo_report.md
```
