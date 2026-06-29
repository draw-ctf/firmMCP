# Codegate2018_Melong 漏洞分析报告

## 1. 执行摘要

| 项目 | 详情 |
|------|------|
| 目标文件 | melong |
| 架构 | ARM 32-bit (Little Endian) |
| 链接方式 | 动态链接 |
| 符号信息 | 未strip (包含符号表) |
| 漏洞数量 | 3 |
| 严重等级 | Critical |

## 2. 漏洞统计

| 等级 | 数量 | 类型 |
|------|------|------|
| Critical | 1 | 堆溢出 |
| High | 2 | 整数溢出, 释放后使用 |

## 3. 漏洞详情

### [C-01] 堆溢出漏洞 (Heap Overflow)

**位置**: `write_diary` 函数

**危险函数**: `read` / `fgets`

**触发条件**:
1. 调用 `check()` 功能初始化程序
2. 调用 `PT(-1)` 触发整数溢出
3. 调用 `write_diary()` 写入超长数据

**漏洞原理**:
- PT功能允许用户指定堆块大小
- 未检查负数参数，`malloc(-1)` 导致整数溢出
- 实际分配极小堆块，写入时溢出相邻堆块

**影响**: 可覆盖相邻堆块的元数据，控制堆管理器行为

### [H-01] 整数溢出漏洞

**位置**: `PT` 功能

**危险函数**: `malloc`

**触发条件**: 传入负数作为size参数

**漏洞原理**:
- `malloc(size)` 中size为有符号整数
- 传入-1时，转换为无符号数变成 `0xFFFFFFFF`
- 实际分配大小由系统决定，通常很小

### [H-02] 释放后使用漏洞 (UAF)

**位置**: `logout` 函数

**危险函数**: `free`

**触发条件**: logout后堆块仍被引用

**漏洞原理**:
- logout释放堆块后，堆指针未被清零
- 后续操作可能引用已释放的堆块

## 4. 利用分析

### 攻击链

```
初始化 → PT(-1) → write_diary(overflow) → logout → ROP → shell
```

### ROP链构造

**Stage 1: 泄露libc地址**

```
padding(0x54) + pop{r0,pc} + puts@got + puts@plt + main
```

- 利用 `pop {r0, pc}` gadget控制r0和pc
- 调用puts打印GOT表中的libc地址
- 返回main继续利用

**Stage 2: 获取shell**

```
padding(0x54) + pop{r0,pc} + /bin/sh + system
```

- 计算libc基地址
- 调用 `system("/bin/sh")` 获取shell

### 关键Gadgets

| Gadget | 地址 | 用途 |
|--------|------|------|
| pop {r0, pc} | 0x00011bbc | 控制r0参数和pc跳转 |

## 5. 修复建议

1. **输入验证**: 对PT功能的size参数进行边界检查
   ```c
   if (size <= 0 || size > MAX_SIZE) {
       return ERROR;
   }
   ```

2. **长度检查**: write_diary写入时检查数据长度
   ```c
   if (len > allocated_size) {
       len = allocated_size;
   }
   ```

3. **指针清零**: logout释放堆块后清零指针
   ```c
   free(heap_ptr);
   heap_ptr = NULL;
   ```

## 6. 利用脚本

详见: `arm/Codegate2018_Melong/solve.py`

## 7. 参考资料

- [ARM ROP技术](https://azeria-labs.com/writing-arm-assembly-part-1/)
- [堆溢出利用](https://how2heap.readthedocs.io/)
