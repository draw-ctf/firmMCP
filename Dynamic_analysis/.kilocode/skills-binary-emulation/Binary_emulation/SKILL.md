---

name: binary-emulation

description: 二进制模拟运行技能。用于根据架构选择合适的模拟工具（QEMU/Qiling/FirmAE/Docker），部署固件运行环境。支持用户态、系统态和chroot三种模拟模式。

---

# Binary Emulation Skill

## Overview

此技能用于二进制模拟运行，根据架构选择合适的模拟工具，部署运行环境。

## Supported Tools

- Docker
- QEMU
- Qiling
- FirmAE

## Instructions

### 1. QEMU Emulation

QEMU是最老牌的多架构模拟工具，支持用户态、系统态和chroot三种模拟模式。

#### 安装

```bash
sudo apt-get install qemu
sudo apt-get install qemu-user qemu-user-static
```

#### 用户态模拟

```bash
qemu-mips -g 1234 ./target_binary
qemu-arm -g 1234 ./target_binary
```

#### Chroot模拟Shell

```bash
cp $(which qemu-arm-static) ./rootfs/bin/
sudo chroot ./rootfs /qemu-arm-static /bin/sh
```

### 2. Qiling Emulation

基于Unicorn的IoT固件模拟框架，支持指令级插桩。

#### 安装

```bash
pip3 install qiling
```

#### 物联网固件模拟

```python
import os, socket, sys, threading
from qiling import *

def patcher(ql, address):
    print(f"[*] Patching at: {hex(address)}")

def nvram_listener():
    sock = socket.socket(socket.AF_INET, socket.SOCK_STREAM)
    sock.bind(('127.0.0.1', 8888))
    sock.listen(5)
    while True:
        conn, addr = sock.accept()
        conn.sendall(b"HTTP/1.1 200 OK\r\n\r\nlan_ip=192.168.1.1")
        conn.close()

def my_sandbox(path, rootfs):
    ql = Qiling(path, rootfs, output="debug")
    ql.add_fs_mapper("/dev/urandom", "/dev/urandom")
    ql.hook_address(patcher, ql.loader.elf_entry)
    ql.run()

if __name__ == "__main__":
    nvram_thread = threading.Thread(target=nvram_listener, daemon=True)
    nvram_thread.start()
    my_sandbox(["rootfs/bin/httpd"], "rootfs")
```

### 3. FirmAE

FirmAE是自动化固件模拟和漏洞分析框架，支持Docker并行分析。

#### 安装 (Ubuntu 20.04)

```bash
git clone --recursive https://github.com/pr0v3rbs/FirmAE.git
cd FirmAE
./download.sh
sudo ./install.sh
sudo ./init.sh
```

#### 使用方法

```bash
# 检查模拟
sudo ./run.sh -c <brand> <firmware>

# 分析漏洞
sudo ./run.sh -a <brand> <firmware>

# 运行测试
sudo ./run.sh -r <brand> <firmware>
```

#### 调试模式

```bash
# 用户级调试 (socat/nc反向shell/telnet)
sudo ./run.sh -d <brand> <firmware>

# 内核级调试
sudo ./run.sh -b <brand> <firmware>
```

#### 仲裁配置

编辑 `firmae.config`:

```bash
FIRMAE_BOOT=true
FIRMAE_NETWORK=true
FIRMAE_NVRAM=true
FIRMAE_KERNEL=true
FIRMAE_ETC=true
```

#### Docker模式

```bash
# 初始化Docker
./docker-init.sh

# 并行检查模拟
./docker-helper.py -ec <brand> <firmware>

# 并行分析漏洞
./docker-helper.py -ea <brand> <firmware>

# Docker调试
./docker-helper.py -ed <firmware>
```

### 4. Docker Emulation

```bash
docker run -dit --name mips_emulator -p 1234:1234 debian:mips-sid
docker cp target_binary mips_emulator:/tmp/
docker exec -it mips_emulator gdbserver :1234 /tmp/target
```

## Arch Selection Guide

| Architecture | Docker | QEMU User | Qiling |
|-------------|--------|-----------|--------|
| MIPS | debian:mips-sid | qemu-mips | QL_MIPS32 |
| ARM | debian:arm64 | qemu-arm | QL_ARM |
| x86-64 | debian:bookworm | qemu-x86_64 | QL_X86 |
| SuperH | debian:sh4 | qemu-sh4 | QL_SH |

## Quick Commands

```bash
# QEMU用户态
python qemu_deploy.py ./binary --mode user --gdb 1234

# QEMU Chroot
python qemu_deploy.py ./rootfs --mode chroot --arch arm

# Qiling物联网模式
python qiling_deploy.py ./httpd --rootfs ./rootfs --iot

# FirmAE检查
python firmae_deploy.py firmware.bin --brand dlink --check

# FirmAE分析
python firmae_deploy.py firmware.bin --brand dlink --analyze

# FirmAE Docker
python firmae_deploy.py --docker --check --brand dlink firmware.bin

# 环境重置
python reset_env.py --all
```

## Scripts

| 脚本 | 功能 |
|------|------|
| qemu_deploy.py | QEMU用户态/chroot/系统模拟 |
| qiling_deploy.py | Qiling框架模拟 |
| firmae_deploy.py | FirmAE模拟分析 |
| docker_deploy.py | Docker容器部署 |
| reset_env.py | 环境重置清理 |
| gdb_helper.py | GDB调试辅助 |
