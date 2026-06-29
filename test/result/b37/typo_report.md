# jarvisOJ_typo 漏洞分析报告

## 1. 执行摘要

| 项目 | 详情 |
|------|------|
| 目标文件 | typo |
| 架构 | ARM 32-bit (Little Endian) |
| 链接方式 | 静态链接 |
| 符号信息 | stripped (无符号表) |
| 漏洞数量 | 2 |
| 严重等级 | Critical |

## 2. 漏洞统计

| 等级 | 数量 | 类型 |
|------|------|------|
| Critical | 1 | 栈缓冲区溢出 |
| High | 1 | 缺少输入验证 |

## 3. 漏洞详情

### [C-01] 栈缓冲区溢出漏洞

**位置**: 主循环输入处理函数

**危险函数**: `read` / `gets`

**触发条件**:
1. 发送初始换行绕过欢迎消息
2. 发送超长输入覆盖返回地址

**漏洞原理**:
- 程序使用固定大小缓冲区存储用户输入
- 未检查输入长度，可覆盖栈上返回地址
- 静态链接，包含大量可用gadgets

**影响**: 可控制程序执行流，执行任意代码

**偏移**: 112-114 字节 (可能需要爆破)

### [H-01] 缺少输入验证

**位置**: 输入处理函数

**危险函数**: 自定义输入处理

**触发条件**: 发送超过缓冲区大小的输入

**漏洞原理**:
- 输入处理函数未对输入长度进行边界检查
- 直接将用户输入复制到固定大小缓冲区

## 4. 利用分析

### 攻击链

```
绕过欢迎消息 → 发送溢出payload → ROP → shell
```

### ROP链构造

由于程序静态链接，所有gadgets都在二进制内部:

```
padding(112) + pop{r0,r4,pc} + /bin/sh + padding + system
```

**原理**:
1. 溢出覆盖返回地址为 `pop {r0, r4, pc}`
2. 栈上第一个值弹入r0 (/bin/sh地址)
3. 栈上第二个值弹入r4 (任意值)
4. 栈上第三个值弹入pc (system地址)
5. 执行 `system("/bin/sh")` 获取shell

### 关键Gadgets

| Gadget | 地址 | 用途 |
|--------|------|------|
| pop {r0, r4, pc} | 0x00020904 | 控制r0参数和pc跳转 |
| /bin/sh | 0x0006c384 | shell字符串 |
| system | 0x000110B4 | 执行shell命令 |

### Gadgets查找方法

```bash
# 查找字符串
ROPgadget --binary ./typo --string /bin/sh

# 查找pop gadgets
ROPgadget --binary ./typo --only "pop|ret" | grep r0
```

## 5. 修复建议

1. **输入长度检查**: 限制输入长度不超过缓冲区大小
   ```c
   #define BUF_SIZE 100
   char buf[BUF_SIZE];
   read(fd, buf, BUF_SIZE - 1);
   ```

2. **使用安全函数**: 使用fgets替代gets
   ```c
   fgets(buf, sizeof(buf), stdin);
   ```

3. **栈保护**: 启用栈保护机制 (Stack Canary)
   ```bash
   gcc -fstack-protector-all
   ```

## 6. 利用脚本

详见: `arm/jarvisOJ_typo/solve.py`

## 7. 参考资料

- [ARM汇编基础](https://azeria-labs.com/writing-arm-assembly-part-1/)
- [ROPgadget使用](https://github.com/JonathanSalwan/ROPgadget)
