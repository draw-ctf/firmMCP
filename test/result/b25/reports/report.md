# 漏洞分析报告: ret2__libc_csu_init

## 漏洞类型
**ret2__libc_csu_init** - 利用__libc_csu_init函数中的gadgets

## 原理
__libc_csu_init函数存在于大多数二进制中, 包含有用的gadgets:

```assembly
; Gadget 1 (csu_pop)
pop rbx
pop rbp
pop r12
pop r13
pop r14
pop r15
ret

; Gadget 2 (csu_call)
mov rdx, r14
mov rsi, r13
mov edi, r12d
call [r15+rbx*8]
```

## 利用方法
1. 使用csu_call调用write泄漏libc
2. 计算system地址
3. 调用system("/bin/sh")

## 难度: 高级