# 漏洞分析报告: GUESS

## 漏洞类型
Stack Smashing / Canary Leak

## 利用方法
通过栈溢出触发stack smashing detected错误,
利用错误消息泄漏地址信息。

## 难度: 高级