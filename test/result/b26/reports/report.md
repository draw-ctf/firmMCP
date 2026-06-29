# 漏洞分析报告: over

## 漏洞类型
Stack Pivot / Fake Frame

## 利用方法
1. 泄漏libc地址
2. 在bss构建fake stack
3. 使用leave; ret进行栈迁移
4. 在新栈上执行ROP链

## 难度: 高级