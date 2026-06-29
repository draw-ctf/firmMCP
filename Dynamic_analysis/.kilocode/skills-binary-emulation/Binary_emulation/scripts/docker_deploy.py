#!/usr/bin/env python3
"""
Docker模拟环境部署脚本
自动拉取对应架构的Docker镜像并部署
"""

import os
import sys
import json
import subprocess
import argparse
from pathlib import Path


# Docker镜像映射
DOCKER_IMAGE_MAP = {
    'mips': 'multiarch/debian-debootstrap:mips-sid',
    'mipsel': 'multiarch/debian-debootstrap:mipsel-sid',
    'arm': 'multiarch/debian-debootstrap:arm64-sid',
    'aarch64': 'multiarch/debian-debootstrap:arm64-sid',
    'x86_64': 'debian:bookworm',
    'i386': 'debian:bookworm',
    'sh4': 'multiarch/debian-debootstrap:sh4-sid',
    'ppc': 'multiarch/debian-debootstrap:ppc64-sid',
}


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


def check_docker_installed():
    """检查Docker是否安装并运行"""
    result = subprocess.run(
        ['docker', 'version'],
        capture_output=True,
        text=True
    )
    return result.returncode == 0


def pull_image(image_name):
    """拉取Docker镜像"""
    print(f"拉取镜像: {image_name}")
    result = subprocess.run(
        ['docker', 'pull', image_name],
        capture_output=True,
        text=True
    )
    if result.returncode != 0:
        print(f"拉取失败: {result.stderr}")
        return False
    print("拉取成功")
    return True


def create_container(image_name, container_name, ports=None):
    """创建并启动容器"""
    cmd = ['docker', 'run', '-dit', '--name', container_name]
    
    if ports:
        for host_port, container_port in ports.items():
            cmd.extend(['-p', f'{host_port}:{container_port}'])
    
    cmd.append(image_name)
    
    result = subprocess.run(cmd, capture_output=True, text=True)
    if result.returncode != 0:
        print(f"创建容器失败: {result.stderr}")
        return False
    
    print(f"容器 {container_name} 已创建")
    return True


def copy_to_container(container_name, src, dst):
    """复制文件到容器"""
    result = subprocess.run(
        ['docker', 'cp', src, f'{container_name}:{dst}'],
        capture_output=True,
        text=True
    )
    return result.returncode == 0


def exec_in_container(container_name, command):
    """在容器中执行命令"""
    cmd = ['docker', 'exec', '-it', container_name] + command.split()
    subprocess.run(cmd)


def start_gdbserver(container_name, binary_path, port=1234):
    """在容器中启动GDB Server"""
    cmd = f'gdbserver :{port} {binary_path}'
    exec_in_container(container_name, cmd)


def setup_qemu_user(container_name, arch):
    """在容器中安装qemu-user"""
    exec_in_container(container_name, 'apt-get update')
    exec_in_container(container_name, f'apt-get install -y qemu-user qemu-user-static')
    
    # 更新binfmt_misc
    exec_in_container(container_name, 'update-binfmts --enable qemu-' + arch)


def deploy_docker(binary_path, container_name=None, ports=None, install_qemu=True):
    """
    部署Docker模拟环境
    
    Args:
        binary_path: 目标二进制文件路径
        container_name: 容器名称 (可选，默认自动生成)
        ports: 端口映射 dict {host_port: container_port}
        install_qemu: 是否安装qemu-user
    """
    if not check_docker_installed():
        print("Docker未安装或未运行")
        return False
    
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
    
    image = DOCKER_IMAGE_MAP.get(arch)
    if not image:
        print(f"不支持的架构: {arch}")
        return False
    
    if not container_name:
        container_name = f"emulator-{arch}"
    
    # 检查容器是否已存在
    result = subprocess.run(
        ['docker', 'ps', '-a', '--filter', f'name={container_name}', '--format', '{{.Names}}'],
        capture_output=True,
        text=True
    )
    
    if container_name in result.stdout:
        print(f"容器 {container_name} 已存在，先删除")
        subprocess.run(['docker', 'rm', '-f', container_name])
    
    # 拉取镜像
    if not pull_image(image):
        return False
    
    # 创建容器
    if not create_container(image, container_name, ports):
        return False
    
    # 复制二进制文件
    if not copy_to_container(container_name, binary_path, '/tmp/target'):
        print("复制文件失败")
        return False
    
    # 安装qemu-user
    if install_qemu:
        exec_in_container(container_name, 'apt-get update')
        exec_in_container(container_name, 'apt-get install -y qemu-user gdb gdbserver gdb-multiarch')
    
    print(f"\n部署完成!")
    print(f"进入容器: docker exec -it {container_name} /bin/bash")
    print(f"运行二进制: qemu-{arch} /tmp/target")
    print(f"GDB调试: gdbserver :1234 /tmp/target")
    
    return True


def start_interactive(container_name):
    """进入交互式容器"""
    subprocess.run(['docker', 'exec', '-it', container_name, '/bin/bash'])


def stop_container(container_name):
    """停止并删除容器"""
    subprocess.run(['docker', 'stop', container_name])
    subprocess.run(['docker', 'rm', container_name])


def main():
    parser = argparse.ArgumentParser(description='Docker模拟环境部署')
    parser.add_argument('binary', nargs='?', help='目标二进制文件')
    parser.add_argument('--name', help='容器名称')
    parser.add_argument('--port', type=int, default=1234, help='GDB端口')
    parser.add_argument('--no-qemu', action='store_true', help='不安装qemu-user')
    parser.add_argument('--interactive', '-i', action='store_true', help='部署后进入交互模式')
    parser.add_argument('--stop', action='store_true', help='停止并删除容器')
    
    args = parser.parse_args()
    
    if args.stop:
        if args.name:
            stop_container(args.name)
        else:
            print("停止容器需要指定 --name")
        return 1
    
    if not args.binary:
        parser.print_help()
        return 1
    
    if not os.path.exists(args.binary):
        print(f"错误: 文件 {args.binary} 不存在")
        return 1
    
    ports = {args.port: args.port}
    
    result = deploy_docker(
        args.binary,
        args.name,
        ports,
        not args.no_qemu
    )
    
    if result and args.interactive and args.name:
        start_interactive(args.name)
    
    return 0 if result else 1


if __name__ == '__main__':
    sys.exit(main())
