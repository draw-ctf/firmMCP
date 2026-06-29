#!/usr/bin/env python3
"""
FirmAE模拟环境部署脚本
自动化固件模拟和漏洞分析框架
"""

import os
import sys
import json
import subprocess
import argparse
import time
import shutil
from pathlib import Path


FIRMAE_DIR = os.path.expanduser('~/FirmAE')
FIRMAE_CONFIG = os.path.join(FIRMAE_DIR, 'firmae.config')


def check_firmae_installed():
    """检查FirmAE是否安装"""
    return os.path.exists(FIRMAE_DIR)


def clone_firmae():
    """克隆FirmAE仓库"""
    if os.path.exists(FIRMAE_DIR):
        print(f"FirmAE已存在于 {FIRMAE_DIR}")
        return True
    
    print("克隆FirmAE仓库...")
    result = subprocess.run(
        ['git', 'clone', '--recursive', 
         'https://github.com/pr0v3rbs/FirmAE.git', FIRMAE_DIR],
        capture_output=True,
        text=True
    )
    
    if result.returncode != 0:
        print(f"克隆失败: {result.stderr}")
        return False
    
    print("FirmAE克隆完成")
    return True


def run_firmae_install():
    """运行FirmAE安装脚本"""
    if not check_firmae_installed():
        if not clone_firmae():
            return False
    
    # 设置执行权限
    for script in ['download.sh', 'install.sh', 'init.sh']:
        script_path = os.path.join(FIRMAE_DIR, script)
        if os.path.exists(script_path):
            os.chmod(script_path, 0o755)
    
    # 运行下载脚本
    print("运行 download.sh...")
    result = subprocess.run(
        ['./download.sh'],
        cwd=FIRMAE_DIR,
        capture_output=True,
        text=True
    )
    
    # 运行安装脚本
    print("运行 install.sh...")
    result = subprocess.run(
        ['sudo', './install.sh'],
        cwd=FIRMAE_DIR,
        capture_output=True,
        text=True
    )
    
    if result.returncode != 0:
        print(f"安装失败: {result.stderr}")
        return False
    
    # 初始化
    print("运行 init.sh...")
    result = subprocess.run(
        ['sudo', './init.sh'],
        cwd=FIRMAE_DIR,
        capture_output=True,
        text=True
    )
    
    print("FirmAE安装完成")
    return True


def check_firmware(firmware_path, brand):
    """检查固件模拟是否成功"""
    run_script = os.path.join(FIRMAE_DIR, 'run.sh')
    
    cmd = ['sudo', run_script, '-c', brand, firmware_path]
    print(f"运行命令: {' '.join(cmd)}")
    
    result = subprocess.run(cmd, cwd=FIRMAE_DIR)
    return result.returncode == 0


def analyze_firmware(firmware_path, brand):
    """分析固件漏洞"""
    run_script = os.path.join(FIRMAE_DIR, 'run.sh')
    
    cmd = ['sudo', run_script, '-a', brand, firmware_path]
    print(f"运行命令: {' '.join(cmd)}")
    
    result = subprocess.run(cmd, cwd=FIRMAE_DIR)
    return result.returncode == 0


def run_firmware(firmware_path, brand):
    """运行固件测试web服务"""
    run_script = os.path.join(FIRMAE_DIR, 'run.sh')
    
    cmd = ['sudo', run_script, '-r', brand, firmware_path]
    print(f"运行命令: {' '.join(cmd)}")
    
    result = subprocess.run(cmd, cwd=FIRMAE_DIR)
    return result.returncode == 0


def debug_firmware(firmware_path, brand, mode='user'):
    """
    调试固件
    
    Args:
        firmware_path: 固件文件
        brand: 品牌
        mode: 调试模式 (user/kernel)
    """
    run_script = os.path.join(FIRMAE_DIR, 'run.sh')
    
    if mode == 'user':
        # 用户级调试 - 支持socat/nc反向shell/telnet
        cmd = ['sudo', run_script, '-d', brand, firmware_path]
    else:
        # 内核级调试
        cmd = ['sudo', run_script, '-b', brand, firmware_path]
    
    print(f"运行命令: {' '.join(cmd)}")
    
    result = subprocess.run(cmd, cwd=FIRMAE_DIR)
    return result.returncode == 0


def get_firmae_config():
    """获取FirmAE配置"""
    if not os.path.exists(FIRMAE_CONFIG):
        print("配置文件不存在")
        return None
    
    config = {}
    with open(FIRMAE_CONFIG, 'r') as f:
        for line in f:
            line = line.strip()
            if line and not line.startswith('#') and '=' in line:
                key, value = line.split('=', 1)
                config[key] = value
    
    return config


def set_firmae_arbitation(boot=None, network=None, nvram=None, kernel=None, etc=None):
    """设置FirmAE仲裁开关"""
    if not os.path.exists(FIRMAE_CONFIG):
        print("配置文件不存在")
        return False
    
    config = get_firmae_config()
    
    # 更新配置
    if boot is not None:
        config['FIRMAE_BOOT'] = 'true' if boot else 'false'
    if network is not None:
        config['FIRMAE_NETWORK'] = 'true' if network else 'false'
    if nvram is not None:
        config['FIRMAE_NVRAM'] = 'true' if nvram else 'false'
    if kernel is not None:
        config['FIRMAE_KERNEL'] = 'true' if kernel else 'false'
    if etc is not None:
        config['FIRMAE_ETC'] = 'true' if etc else 'false'
    
    # 写回配置
    with open(FIRMAE_CONFIG, 'w') as f:
        f.write("# FirmAE Configuration\n\n")
        for key, value in config.items():
            f.write(f"{key}={value}\n")
    
    print("配置已更新:")
    for key, value in config.items():
        print(f"  {key}={value}")
    
    return True


def docker_init():
    """初始化FirmAE Docker环境"""
    docker_init_script = os.path.join(FIRMAE_DIR, 'docker-init.sh')
    
    if not os.path.exists(docker_init_script):
        print("docker-init.sh 不存在")
        return False
    
    result = subprocess.run(
        ['sudo', './docker-init.sh'],
        cwd=FIRMAE_DIR
    )
    
    return result.returncode == 0


def docker_check(firmware_path, brand):
    """Docker模式检查模拟"""
    helper_script = os.path.join(FIRMAE_DIR, 'docker-helper.py')
    
    cmd = ['python3', helper_script, '-ec', brand, firmware_path]
    print(f"运行命令: {' '.join(cmd)}")
    
    result = subprocess.run(cmd, cwd=FIRMAE_DIR)
    return result.returncode == 0


def docker_analyze(firmware_path, brand):
    """Docker模式分析漏洞"""
    helper_script = os.path.join(FIRMAE_DIR, 'docker-helper.py')
    
    cmd = ['python3', helper_script, '-ea', brand, firmware_path]
    print(f"运行命令: {' '.join(cmd)}")
    
    result = subprocess.run(cmd, cwd=FIRMAE_DIR)
    return result.returncode == 0


def docker_debug(firmware_path):
    """Docker模式调试"""
    helper_script = os.path.join(FIRMAE_DIR, 'docker-helper.py')
    
    cmd = ['python3', helper_script, '-ed', firmware_path]
    print(f"运行命令: {' '.join(cmd)}")
    
    result = subprocess.run(cmd, cwd=FIRMAE_DIR)
    return result.returncode == 0


def main():
    parser = argparse.ArgumentParser(description='FirmAE模拟环境部署')
    parser.add_argument('firmware', nargs='?', help='固件文件路径')
    parser.add_argument('--brand', '-b', help='品牌名称 (如 dlink, netgear)')
    parser.add_argument('--install', '-i', action='store_true', help='安装FirmAE')
    parser.add_argument('--check', '-c', action='store_true', help='检查模拟')
    parser.add_argument('--analyze', '-a', action='store_true', help='分析漏洞')
    parser.add_argument('--run', '-r', action='store_true', help='运行测试')
    parser.add_argument('--debug', '-d', choices=['user', 'kernel'], 
                        help='调试模式')
    parser.add_argument('--config', action='store_true', help='查看配置')
    parser.add_argument('--set-boot', type=bool, help='设置启动仲裁')
    parser.add_argument('--set-network', type=bool, help='设置网络仲裁')
    parser.add_argument('--set-nvram', type=bool, help='设置NVRAM仲裁')
    parser.add_argument('--set-kernel', type=bool, help='设置内核仲裁')
    parser.add_argument('--set-etc', type=bool, help='设置ETC仲裁')
    parser.add_argument('--docker', action='store_true', help='Docker模式')
    parser.add_argument('--docker-init', action='store_true', help='初始化Docker')
    
    args = parser.parse_args()
    
    # 安装
    if args.install:
        run_firmae_install()
        return 0
    
    # 查看配置
    if args.config:
        config = get_firmae_config()
        if config:
            print("=== FirmAE配置 ===")
            for key, value in config.items():
                print(f"{key}={value}")
        return 0
    
    # 设置仲裁
    if any([args.set_boot, args.set_network, args.set_nvram, 
            args.set_kernel, args.set_etc]):
        set_firmae_arbitation(
            args.set_boot,
            args.set_network,
            args.set_nvram,
            args.set_kernel,
            args.set_etc
        )
        return 0
    
    # Docker初始化
    if args.docker_init:
        docker_init()
        return 0
    
    # 需要固件文件
    if not args.firmware:
        parser.print_help()
        return 1
    
    if not os.path.exists(args.firmware):
        print(f"错误: 文件 {args.firmware} 不存在")
        return 1
    
    # Docker模式
    if args.docker:
        if args.docker_init:
            docker_init()
        elif args.check:
            docker_check(args.firmware, args.brand or 'test')
        elif args.analyze:
            docker_analyze(args.firmware, args.brand or 'test')
        elif args.debug:
            docker_debug(args.firmware)
        return 0
    
    # 常规模式
    if args.check:
        check_firmware(args.firmware, args.brand or 'test')
    elif args.analyze:
        analyze_firmware(args.firmware, args.brand or 'test')
    elif args.run:
        run_firmware(args.firmware, args.brand or 'test')
    elif args.debug:
        debug_firmware(args.firmware, args.brand or 'test', args.debug)
    else:
        parser.print_help()
    
    return 0


if __name__ == '__main__':
    sys.exit(main())
