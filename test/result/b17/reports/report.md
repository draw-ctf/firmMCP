# 漏洞分析报告: smallest

## 漏洞类型
SROP (360春秋杯 2016)

## 特点
- 极小的二进制文件
- 只有syscall gadget
- 使用SROP完成利用

## 利用步骤
1. 泄漏栈地址
2. 构造read的signal frame
3. 构造execve的signal frame
4. 获取shell

## 难度: 专家级