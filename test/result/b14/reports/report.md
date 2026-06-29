# 漏洞分析报告: ret2libc (train.cs.nctu.edu.tw)

## 漏洞类型
ret2libc with libc leak

## 利用方法
1. 泄漏libc地址
2. 计算system和/bin/sh地址
3. 调用system("/bin/sh")

## 难度: 中级
