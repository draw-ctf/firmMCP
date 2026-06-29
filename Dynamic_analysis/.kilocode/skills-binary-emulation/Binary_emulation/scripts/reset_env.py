#!/usr/bin/env python3
"""
模拟环境重置脚本
清理所有模拟相关的进程、容器、临时文件
"""

import os
import sys
import subprocess
import argparse
import signal


def kill_qemu_processes():
    """终止所有QEMU相关进程"""
    print("终止QEMU进程...")
    
    # 查找qemu进程
    result = subprocess.run(
        ['tasklist', '/FI', 'IMAGENAME eq qemu*.exe'],
        capture_output=True,
        text=True
    )
    
    if result.returncode == 0:
        lines = result.stdout.split('\n')
        for line in lines:
            if 'qemu' in line.lower():
                parts = line.split()
                if parts:
                    pid = parts[1]
                    try:
                        subprocess.run(['taskkill', '/F', '/PID', pid])
                        print(f"  终止进程: {pid}")
                    except:
                        pass
    
    # Linux/Mac
    subprocess.run(['pkill', '-9', 'qemu-system'], capture_output=True)
    subprocess.run(['pkill', '-9', 'qemu-'], capture_output=True)
    
    print("QEMU进程清理完成")


def clean_qemu_temp():
    """清理QEMU临时文件"""
    print("清理QEMU临时文件...")
    
    temp_dirs = [
        '/tmp/qemu',
        '/tmp/qiling',
        os.path.expanduser('~/qemu_temp'),
    ]
    
    for temp_dir in temp_dirs:
        if os.path.exists(temp_dir):
            try:
                import shutil
                shutil.rmtree(temp_dir)
                print(f"  删除目录: {temp_dir}")
            except Exception as e:
                print(f"  删除失败 {temp_dir}: {e}")
    
    print("临时文件清理完成")


def clean_docker_containers():
    """清理所有模拟相关的Docker容器"""
    print("清理Docker容器...")
    
    # 查找所有emulator相关容器
    result = subprocess.run(
        ['docker', 'ps', '-a', '--format', '{{.Names}}'],
        capture_output=True,
        text=True
    )
    
    if result.returncode == 0:
        containers = result.stdout.strip().split('\n')
        emulator_containers = [c for c in containers if 'emulator' in c.lower() or 'firmware' in c.lower()]
        
        for container in emulator_containers:
            print(f"  删除容器: {container}")
            subprocess.run(['docker', 'rm', '-f', container], capture_output=True)
    
    # 清理已退出的容器
    subprocess.run(['docker', 'container', 'prune', '-f'], capture_output=True)
    
    print("Docker容器清理完成")


def clean_docker_images():
    """清理模拟相关的Docker镜像"""
    print("清理Docker镜像...")
    
    # 查找模拟相关镜像
    result = subprocess.run(
        ['docker', 'images', '--format', '{{.Repository}}:{{.Tag}}'],
        capture_output=True,
        text=True
    )
    
    if result.returncode == 0:
        images = result.stdout.strip().split('\n')
        emulator_images = [img for img in images if any(x in img.lower() for x in ['mips', 'arm', 'debian', 'firmware'])]
        
        for image in emulator_images:
            if image and 'undefined' not in image:
                print(f"  删除镜像: {image}")
                subprocess.run(['docker', 'rmi', '-f', image], capture_output=True)
    
    # 清理悬空镜像
    subprocess.run(['docker', 'image', 'prune', '-f'], capture_output=True)
    
    print("Docker镜像清理完成")


def kill_gdb_processes():
    """终止所有GDB相关进程"""
    print("终止GDB进程...")
    
    # Windows
    subprocess.run(['taskkill', '/F', '/IM', 'gdb.exe'], capture_output=True)
    subprocess.run(['taskkill', '/F', '/IM', 'gdbserver.exe'], capture_output=True)
    
    # Linux/Mac
    subprocess.run(['pkill', '-9', 'gdb'], capture_output=True)
    subprocess.run(['pkill', '-9', 'gdbserver'], capture_output=True)
    
    print("GDB进程清理完成")


def kill_port_processes(port):
    """终止占用指定端口的进程"""
    print(f"清理端口 {port}...")
    
    # Windows
    result = subprocess.run(
        ['netstat', '-ano'],
        capture_output=True,
        text=True
    )
    
    if result.returncode == 0:
        for line in result.stdout.split('\n'):
            if f':{port}' in line and 'LISTENING' in line:
                parts = line.split()
                if parts:
                    pid = parts[-1]
                    try:
                        subprocess.run(['taskkill', '/F', '/PID', pid])
                        print(f"  终止进程: {pid}")
                    except:
                        pass
    
    # Linux/Mac
    subprocess.run(['fuser', '-k', f'{port}/tcp'], capture_output=True)
    
    print("端口清理完成")


def clean_all():
    """完整清理"""
    print("=== 开始完整清理 ===\n")
    
    kill_qemu_processes()
    print()
    
    kill_gdb_processes()
    print()
    
    try:
        clean_docker_containers()
        print()
    except:
        print("Docker清理跳过 (可能未安装)")
        print()
    
    clean_qemu_temp()
    print()
    
    print("=== 清理完成 ===")


def reset_port(port):
    """重置指定端口"""
    kill_port_processes(port)


def main():
    parser = argparse.ArgumentParser(description='模拟环境重置')
    parser.add_argument('--all', '-a', action='store_true', help='完整清理')
    parser.add_argument('--qemu', '-q', action='store_true', help='清理QEMU')
    parser.add_argument('--docker', '-d', action='store_true', help='清理Docker')
    parser.add_argument('--gdb', '-g', action='store_true', help='清理GDB')
    parser.add_argument('--port', '-p', type=int, help='清理指定端口')
    parser.add_argument('--temp', '-t', action='store_true', help='清理临时文件')
    
    args = parser.parse_args()
    
    if args.all:
        clean_all()
    elif args.port:
        reset_port(args.port)
    elif args.qemu:
        kill_qemu_processes()
    elif args.docker:
        clean_docker_containers()
        clean_docker_images()
    elif args.gdb:
        kill_gdb_processes()
    elif args.temp:
        clean_qemu_temp()
    else:
        parser.print_help()
    
    return 0


if __name__ == '__main__':
    sys.exit(main())
