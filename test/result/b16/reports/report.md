# 漏洞分析报告: SROP

## 漏洞类型
**SROP** (Sigreturn Oriented Programming)

## 原理
当信号处理函数返回时, 内核从栈上的signal frame恢复所有寄存器。
通过构造假的signal frame, 可以控制所有寄存器并执行任意系统调用。

## 关键点
1. 找到syscall gadget
2. 设置eax = 119 (sigreturn)
3. 在栈上构造fake signal frame
4. 执行sigreturn后, 所有寄存器被设置

## Signal Frame结构
```python
frame = SigreturnFrame()
frame.eax = SYS_execve
frame.ebx = binsh_addr
frame.ecx = 0
frame.edx = 0
frame.eip = syscall_addr
```

## 难度: 专家级