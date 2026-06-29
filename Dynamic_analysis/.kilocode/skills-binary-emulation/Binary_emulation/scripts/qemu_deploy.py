#!/usr/bin/env python3
"""
QEMU模拟环境部署脚本
支持用户态、系统态和chroot三种模拟模式
"""

import os
import sys
import json
import subprocess
import argparse
import shutil
from pathlib import Path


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


def get_qemu_binary(arch, endian='big'):
    """获取对应的QEMU二进制"""
    qemu_map = {
        'mips': 'qemu-mips',
        'mipsel': 'qemu-mipsel',
        'arm': 'qemu-arm',
        'aarch64': 'qemu-aarch64',
        'x86_64': 'qemu-x86_64',
        'i386': 'qemu-i386',
        'sh4': 'qemu-sh4',
        'ppc': 'qemu-ppc',
    }
    
    # 小端版本
    if endian == 'little':
        le_map = {
            'mips': 'qemu-mipsel',
            'arm': 'qemu-armeb',
            'aarch64': 'qemu-aarch64_be' if os.path.exists('qemu-aarch64_be') else None,
        }
        if arch in le_map and le_map[arch]:
            return le_map[arch]
    
    return qemu_map.get(arch, 'qemu-system-' + arch)


def check_qemu_installed(qemu_bin):
    """检查QEMU是否安装"""
    result = subprocess.run(
        ['which', qemu_bin],
        capture_output=True,
        text=True
    )
    return result.returncode == 0


def install_qemu_user(arch):
    """安装qemu-user"""
    print(f"安装qemu-user-{arch}...")
    
    packages = [
        'qemu',
        'qemu-user',
        'qemu-user-static',
    ]
    
    for pkg in packages:
        subprocess.run(['apt-get', 'install', '-y', pkg], capture_output=True)
    
    static_bin = f'qemu-{arch}-static'
    result = subprocess.run(['which', static_bin], capture_output=True)
    return result.returncode == 0


def run_qemu_user(binary_path, args=None, gdb_port=None):
    """运行用户态模拟"""
    arch, endian = get_architecture_info(binary_path)
    if not arch:
        print("无法识别二进制架构")
        return False
    
    qemu_bin = get_qemu_binary(arch, endian)
    
    if not check_qemu_installed(qemu_bin):
        print(f"QEMU {qemu_bin} 未安装，尝试安装...")
        if not install_qemu_user(arch):
            print("安装失败")
            return False
    
    cmd = [qemu_bin]
    
    if gdb_port:
        cmd.extend(['-g', str(gdb_port)])
    
    cmd.append(binary_path)
    
    if args:
        cmd.extend(args)
    
    print(f"运行命令: {' '.join(cmd)}")
    
    try:
        subprocess.run(cmd)
        return True
    except KeyboardInterrupt:
        print("\n模拟已停止")
        return True
    except Exception as e:
        print(f"运行错误: {e}")
        return False


def run_qemu_chroot(rootfs, binary_path=None, arch=None, shell='sh', mount_proc=True):
    """
    使用chroot方式模拟shell环境
    
    Args:
        rootfs: 根文件系统目录
        binary_path: 要执行的二进制 (默认执行shell)
        arch: 架构 (自动检测)
        shell: shell类型 (sh/bash)
        mount_proc: 是否挂载proc
    """
    # 自动检测架构
    if not arch:
        if binary_path:
            arch, _ = get_architecture_info(binary_path)
        else:
            # 尝试从rootfs检测
            if os.path.exists(os.path.join(rootfs, 'bin', 'qemu-mips-static')):
                arch = 'mips'
            elif os.path.exists(os.path.join(rootfs, 'bin', 'qemu-arm-static')):
                arch = 'arm'
            elif os.path.exists(os.path.join(rootfs, 'bin', 'qemu-mipsel-static')):
                arch = 'mipsel'
    
    if not arch:
        print("无法确定架构")
        return False
    
    qemu_static = f'qemu-{arch}-static'
    qemu_path = os.path.join(rootfs, 'bin', qemu_static)
    
    # 检查qemu-static
    if not os.path.exists(qemu_path):
        # 尝试复制
        result = subprocess.run(['which', qemu_static], capture_output=True, text=True)
        if result.returncode == 0:
            src = result.stdout.strip()
            os.makedirs(os.path.dirname(qemu_path), exist_ok=True)
            shutil.copy(src, qemu_path)
            print(f"已复制 {qemu_static} 到 {qemu_path}")
        else:
            print(f"警告: {qemu_static} 未找到，chroot可能失败")
    
    # 挂载proc
    proc_path = os.path.join(rootfs, 'proc')
    if mount_proc:
        os.makedirs(proc_path, exist_ok=True)
        subprocess.run(['mount', '-t', 'proc', '/proc', proc_path], capture_output=True)
    
    # 构建chroot命令
    cmd = ['chroot', rootfs]
    
    if os.path.exists(qemu_path):
        cmd.append('/' + qemu_static)
    
    if binary_path:
        cmd.append(binary_path)
    else:
        cmd.append('/bin/' + shell)
    
    print(f"运行命令: {' '.join(cmd)}")
    
    try:
        subprocess.run(cmd)
        return True
    except KeyboardInterrupt:
        print("\n模拟已停止")
        return True
    except Exception as e:
        print(f"运行错误: {e}")
        return False
    finally:
        # 卸载proc
        if mount_proc and os.path.exists(proc_path):
            subprocess.run(['umount', proc_path], capture_output=True)


def run_qemu_system(arch, kernel=None, initrd=None, gdb_port=None, memory='512M', hda=None):
    """运行系统模拟"""
    qemu_bin = f"qemu-system-{arch}"
    
    if not check_qemu_installed(qemu_bin):
        print(f"QEMU {qemu_bin} 未安装")
        return False
    
    cmd = [
        qemu_bin,
        '-M', 'malta' if arch == 'mips' else 'virt',
        '-m', memory,
    ]
    
    if kernel:
        cmd.extend(['-kernel', kernel])
    
    if initrd:
        cmd.extend(['-initrd', initrd])
    
    if hda:
        cmd.extend(['-hda', hda])
    
    if gdb_port:
        cmd.extend(['-gdb', f'tcp::{gdb_port}', '-S'])
    
    print(f"运行命令: {' '.join(cmd)}")
    
    try:
        subprocess.run(cmd)
        return True
    except KeyboardInterrupt:
        print("\n模拟已停止")
        return True
    except Exception as e:
        print(f"运行错误: {e}")
        return False


def create_qcow2_image(image_path, size='10G'):
    """创建qcow2镜像"""
    print(f"创建镜像: {image_path} ({size})")
    result = subprocess.run(
        ['qemu-img', 'create', '-f', 'qcow2', image_path, size],
        capture_output=True,
        text=True
    )
    return result.returncode == 0


def mount_qcow2(image_path, mount_point):
    """挂载qcow2镜像 (需要guestfs)"""
    print(f"挂载镜像 {image_path} 到 {mount_point}")
    result = subprocess.run(
        ['guestmount', '-a', image_path, '-m', '/dev/sda1', mount_point],
        capture_output=True,
        text=True
    )
    return result.returncode == 0


def unmount_qcow2(mount_point):
    """卸载qcow2镜像"""
    result = subprocess.run(
        ['guestunmount', mount_point],
        capture_output=True,
        text=True
    )
    return result.returncode == 0


def main():
    parser = argparse.ArgumentParser(description='QEMU模拟环境部署')
    parser.add_argument('binary', nargs='?', help='目标二进制文件或rootfs目录')
    parser.add_argument('--mode', choices=['user', 'chroot', 'system'], 
                        default='user', help='模拟模式')
    parser.add_argument('--arch', help='指定架构 (chroot/system模式使用)')
    parser.add_argument('--kernel', help='内核镜像 (system模式使用)')
    parser.add_argument('--initrd', help='initrd镜像 (system模式使用)')
    parser.add_argument('--hda', help='硬盘镜像 (system模式使用)')
    parser.add_argument('--gdb', type=int, help='GDB调试端口')
    parser.add_argument('--args', nargs='*', help='传递给二进制的参数')
    parser.add_argument('--memory', default='512M', help='内存大小 (system模式)')
    parser.add_argument('--shell', default='sh', help='Shell类型 (chroot模式)')
    parser.add_argument('--no-proc', action='store_true', help='不挂载proc (chroot模式)')
    parser.add_argument('--create-image', help='创建qcow2镜像')
    parser.add_argument('--size', default='10G', help='镜像大小')
    parser.add_argument('--mount', help='挂载qcow2镜像')
    parser.add_argument('--unmount', help='卸载qcow2镜像挂载点')
    
    args = parser.parse_args()
    
    # 创建镜像
    if args.create_image:
        create_qcow2_image(args.create_image, args.size)
        return 0
    
    # 挂载镜像
    if args.mount:
        mount_point = args.unmount or '/mnt'
        os.makedirs(mount_point, exist_ok=True)
        mount_qcow2(args.mount, mount_point)
        return 0
    
    # 卸载镜像
    if args.unmount:
        unmount_qcow2(args.unmount)
        return 0
    
    # 用户态模拟
    if args.mode == 'user':
        if not args.binary:
            print("错误: user模式需要指定二进制文件")
            return 1
        
        if not os.path.exists(args.binary):
            print(f"错误: 文件 {args.binary} 不存在")
            return 1
        
        run_qemu_user(args.binary, args.args, args.gdb)
    
    # Chroot模拟
    elif args.mode == 'chroot':
        if not args.binary:
            print("错误: chroot模式需要指定rootfs目录")
            return 1
        
        if not os.path.exists(args.binary):
            print(f"错误: 目录 {args.binary} 不存在")
            return 1
        
        run_qemu_chroot(
            args.binary,
            None,  # 执行shell
            args.arch,
            args.shell,
            not args.no_proc
        )
    
    # 系统模拟
    elif args.mode == 'system':
        if not args.arch:
            print("错误: system模式需要指定架构")
            return 1
        
        run_qemu_system(
            args.arch,
            args.kernel,
            args.initrd,
            args.gdb,
            args.memory,
            args.hda
        )
    
    return 0


if __name__ == '__main__':
    sys.exit(main())
