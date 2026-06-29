# 漏洞分析报告: SEH_Chain_VC6.exe

## 漏洞类型
**SEH Exploitation** (Windows)

## 原理
Windows异常处理机制(SEH)允许程序注册异常处理函数。
通过溢出覆盖SEH链, 可以控制异常处理时的执行流程。

## SEH结构
```
[Next SEH (4 bytes)][Handler (4 bytes)]
```

## 利用步骤
1. 找到SEH条目的偏移
2. 找到pop-pop-ret gadget
3. 构造payload: padding + short_jump + handler + shellcode
4. 触发异常

## Payload结构
```
[padding][short jump (4B)][handler addr (4B)][shellcode]
```

## 难度: 高级