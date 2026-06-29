# 漏洞分析报告: note

## 漏洞类型
Heap Exploitation / Fake Frame (StarCTF 2018)

## 利用方法
堆利用技术, 可能涉及:
- tcache poisoning
- fastbin attack
- __free_hook覆盖

## 难度: 专家级