#!/usr/bin/env python3
"""
Qiling模拟环境部署脚本
支持多架构固件模拟，提供虚拟文件系统、NVRAM监听等高级功能
"""

import os
import sys
import json
import subprocess
import argparse
import threading
import socket
import time
from pathlib import Path

# Qiling架构映射
QL_ARCH_MAP = {
    'mips': ('MIPS', 32, 'big'),
    'mipsel': ('MIPS', 32, 'little'),
    'arm': ('ARM', 32, 'little'),
    'aarch64': ('ARM', 64, 'little'),
    'x86_64': ('X86', 64, 'little'),
    'i386': ('X86', 32, 'little'),
    'sh4': ('SH4', 32, 'little'),
    'ppc': ('PPC', 32, 'big'),
}


def check_qiling_installed():
    """检查Qiling是否安装"""
    try:
        import qiling
        return True
    except ImportError:
        return False


def install_qiling():
    """安装Qiling及依赖"""
    packages = [
        'qiling',
        'keystone-engine',
        'capstone',
        'unicorn'
    ]
    
    for pkg in packages:
        print(f"安装 {pkg}...")
        subprocess.run([sys.executable, '-m', 'pip', 'install', pkg])


def get_architecture_info(binary_path):
    """从二进制文件获取架构信息"""
    try:
        result = subprocess.run(
            ['file', binary_path],
            capture_output=True,
            text=True
        )
        output = result.stdout.lower()
        
        arch_map = {
            'mips': 'mips',
            'mipsel': 'mipsel',
            'arm': 'arm',
            'aarch64': 'aarch64',
            'x86-64': 'x86_64',
            'i386': 'i386',
            'superh': 'sh4',
            'powerpc': 'ppc',
        }
        
        for key, arch in arch_map.items():
            if key in output:
                endian = 'little' if 'little endian' in output else 'big'
                return arch, endian
        
        return None, None
    except Exception as e:
        print(f"Error getting architecture: {e}")
        return None, None


def create_nvram_listener(port=8888):
    """创建NVRAM监听器 (模拟路由器的NVRAM配置服务)"""
    def nvram_server():
        sock = socket.socket(socket.AF_INET, socket.SOCK_STREAM)
        sock.setsockopt(socket.SOL_SOCKET, socket.SO_REUSEADDR, 1)
        
        try:
            sock.bind(('127.0.0.1', port))
            sock.listen(5)
            print(f"[NVRAM] 监听端口 {port}")
            
            while True:
                conn, addr = sock.accept()
                print(f"[NVRAM] 连接来自 {addr}")
                
                # 返回默认配置
                response = b"HTTP/1.1 200 OK\r\nContent-Type: text/plain\r\n\r\nlan_ip=192.168.1.1"
                conn.sendall(response)
                conn.close()
        except Exception as e:
            print(f"[NVRAM] 错误: {e}")
        finally:
            sock.close()
    
    thread = threading.Thread(target=nvram_server, daemon=True)
    thread.start()
    return thread


def run_qiling(binary_path, rootfs=None, gdb_port=None, verbose=1, 
               timeout=0, hooks=None, fs_map=None, patcher_func=None,
               nvram_port=None, console=False):
    """
    运行Qiling模拟
    
    Args:
        binary_path: 目标二进制路径
        rootfs: 根文件系统路径
        gdb_port: GDB调试端口
        verbose: 输出级别
        timeout: 超时时间(秒)
        hooks: hook配置
        fs_map: 文件系统映射
        patcher_func: patch函数
        nvram_port: NVRAM监听端口
        console: 启用控制台
    """
    if not check_qiling_installed():
        print("Qiling未安装")
        print("安装命令: pip install qiling")
        return False
    
    from qiling import Qiling
    from qiling.const import QL_VERBOSE
    
    arch, endian = get_architecture_info(binary_path)
    if not arch:
        print("无法识别二进制架构")
        # 尝试从文件名推断
        if 'mips' in binary_path.lower():
            arch, endian = 'mips', 'big'
        elif 'arm' in binary_path.lower():
            arch, endian = 'arm', 'little'
        else:
            return False
    
    if arch not in QL_ARCH_MAP:
        print(f"不支持的架构: {arch}")
        return False
    
    ql_arch, ql_bits, ql_endian = QL_ARCH_MAP[arch]
    
    # 确定endian
    if endian == 'little':
        from qiling.const import QL_ENDIAN
        ql_endian = QL_ENDIAN.EL
    
    # 启动NVRAM监听
    if nvram_port:
        create_nvram_listener(nvram_port)
    
    # 构建Qiling实例
    ql = Qiling(
        [binary_path],
        rootfs if rootfs else '.',
        verbose=QL_VERBOSE.DEBUG if verbose > 1 else QL_VERBOSE.DEFAULT
    )
    
    # 设置GDB调试
    if gdb_port:
        ql.debugger = f"tcp:127.0.0.1:{gdb_port}"
        print(f"GDB调试监听: tcp:127.0.0.1:{gdb_port}")
    
    # 虚拟文件系统映射
    if fs_map:
        for host_path, guest_path in fs_map.items():
            ql.add_fs_mapper(guest_path, host_path)
            print(f"映射: {guest_path} -> {host_path}")
    else:
        # 默认映射
        ql.add_fs_mapper("/dev/urandom", "/dev/urandom")
        ql.add_fs_mapper("/dev/null", "/dev/null")
    
    # 设置patcher
    if patcher_func:
        ql.hook_address(patcher_func, ql.loader.elf_entry)
    
    # 设置hooks
    if hooks:
        for hook_type, hook_fn in hooks.items():
            if hook_type == 'code':
                ql.hook_code(hook_fn)
            elif hook_type == 'mem_read':
                ql.hook_mem_read(hook_fn)
            elif hook_type == 'mem_write':
                ql.hook_mem_write(hook_fn)
    
    try:
        print(f"开始模拟: {binary_path}")
        print(f"架构: {ql_arch} {ql_bits}bit")
        ql.run(timeout=timeout)
        return True
    except Exception as e:
        print(f"模拟错误: {e}")
        return False
    finally:
        # 清理
        del ql


def run_qiling_with_gdb(binary_path, rootfs=None, gdb_port=1234):
    """使用GDB调试运行Qiling"""
    return run_qiling(binary_path, rootfs, gdb_port, verbose=2)


def run_qiling_iot_firmware(binary_path, rootfs, nvram_port=8888):
    """运行物联网固件 (模拟路由器等设备)"""
    
    def patcher(ql, address):
        """Patch函数 - 修改固件行为"""
        print(f"[*] Patching at: {hex(address)}")
        # 可以在这里修改内存、hook函数等
    
    def code_hook(ql, address, size):
        """代码执行hook"""
        print(f"[*] Executing: {hex(address)}")
    
    hooks = {'code': code_hook}
    
    # 常用物联网设备文件系统映射
    fs_map = {
        '/dev/urandom': '/dev/urandom',
        '/dev/null': '/dev/null',
        '/proc/mounts': '/proc/mounts',
    }
    
    return run_qiling(
        binary_path,
        rootfs,
        gdb_port=None,
        verbose=1,
        patcher_func=patcher,
        fs_map=fs_map,
        nvram_port=nvram_port,
        hooks=hooks
    )


def run_qiling_with_fuzz(binary_path, rootfs, input_dir, output_dir):
    """使用Qiling进行模糊测试"""
    try:
        from qiling.fuzzing import QLRegressionFuzzer
    except ImportError:
        print("Qiling fuzzing模块不可用，请安装 qiling[extra]")
        return False
    
    ql = Qiling([binary_path], rootfs)
    
    fuzzer = QLRegressionFuzzer(ql)
    fuzzer.run(input_dir, output_dir)
    
    return True


def main():
    parser = argparse.ArgumentParser(description='Qiling模拟环境部署')
    parser.add_argument('binary', nargs='?', help='目标二进制文件')
    parser.add_argument('--rootfs', help='根文件系统路径')
    parser.add_argument('--gdb', type=int, help='GDB调试端口')
    parser.add_argument('--verbose', '-v', action='count', help='详细输出')
    parser.add_argument('--timeout', type=int, default=0, help='超时时间(秒)')
    parser.add_argument('--install', action='store_true', help='安装Qiling')
    parser.add_argument('--iot', action='store_true', help='物联网固件模式')
    parser.add_argument('--nvram', type=int, default=8888, help='NVRAM监听端口')
    parser.add_argument('--hook-code', action='store_true', help='启用代码hook')
    parser.add_argument('--map', action='append', help='文件系统映射 (host:guest)')
    
    args = parser.parse_args()
    
    if args.install:
        install_qiling()
        return 0
    
    if not args.binary:
        parser.print_help()
        return 1
    
    if not os.path.exists(args.binary):
        print(f"错误: 文件 {args.binary} 不存在")
        return 1
    
    # 解析文件系统映射
    fs_map = None
    if args.map:
        fs_map = {}
        for mapping in args.map:
            host_path, guest_path = mapping.split(':')
            fs_map[host_path] = guest_path
    
    # 物联网固件模式
    if args.iot:
        return run_qiling_iot_firmware(args.binary, args.rootfs, args.nvram)
    
    # 代码hook
    hooks = None
    if args.hook_code:
        def code_hook(ql, address, size):
            print(f"[*] {hex(address)}: {size} bytes")
        hooks = {'code': code_hook}
    
    run_qiling(
        args.binary,
        args.rootfs,
        args.gdb,
        args.verbose if args.verbose else 1,
        args.timeout,
        hooks=hooks,
        fs_map=fs_map,
        nvram_port=args.nvram if args.nvram else None
    )
    
    return 0


if __name__ == '__main__':
    sys.exit(main())
