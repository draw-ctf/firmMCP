#!/usr/bin/env python3
"""
GDB调试辅助脚本
提供常用的GDB命令封装
"""

import os
import sys
import subprocess
import argparse
import socket
import time


def check_gdb_installed():
    """检查GDB是否安装"""
    result = subprocess.run(['which', 'gdb'], capture_output=True)
    return result.returncode == 0


def check_gdbserver_running(port):
    """检查GDB Server是否在指定端口运行"""
    try:
        sock = socket.socket(socket.AF_INET, socket.SOCK_STREAM)
        sock.settimeout(1)
        result = sock.connect_ex(('127.0.0.1', port))
        sock.close()
        return result == 0
    except:
        return False


def start_gdbserver(binary_path, port=1234, ip='0.0.0.0'):
    """启动GDB Server"""
    cmd = ['gdbserver', f'{ip}:{port}', binary_path]
    print(f"启动GDB Server: {' '.join(cmd)}")
    
    try:
        subprocess.run(cmd)
    except KeyboardInterrupt:
        print("\nGDB Server已停止")
    except Exception as e:
        print(f"启动失败: {e}")


def connect_gdb(target_binary, port=1234, gdb_commands=None):
    """连接GDB并执行命令"""
    gdb_script = f"""
set pagination off
set disassembly-flavor intel
target remote localhost:{port}
"""
    
    if gdb_commands:
        gdb_script += '\n'.join(gdb_commands) + '\n'
    
    # 添加断点
    gdb_script += """
break main
continue
"""
    
    # 写入临时脚本
    script_file = '/tmp/gdb_commands.txt' if os.name != 'nt' else 'C:\\temp\\gdb_commands.txt'
    os.makedirs(os.path.dirname(script_file), exist_ok=True)
    
    with open(script_file, 'w') as f:
        f.write(gdb_script)
    
    # 运行GDB
    cmd = ['gdb', '-x', script_file, target_binary]
    print(f"运行GDB: {' '.join(cmd)}")
    
    try:
        subprocess.run(cmd)
    except KeyboardInterrupt:
        print("\nGDB已断开")


def create_gef_commands():
    """生成GEF (GDB Enhanced Features) 常用命令"""
    commands = [
        "# GEF常用配置",
        "set pagination off",
        "set disassembly-flavor intel",
        "set canary off",  # 禁用stack canary检测(加速)
        "set debug-file-directory /usr/lib/debug",  # 调试符号路径
        "",
        "# 常用别名",
        "define hook-stop",
        "  x/10i $pc",
        "end",
    ]
    return '\n'.join(commands)


def create_peda_commands():
    """生成PEDA常用命令"""
    commands = [
        "set pagination off",
        "set disassembly-flavor intel",
        "",
        "# 自动显示",
        "define hook-stop",
        "  xinfo",
        "  checksec",
        "end",
    ]
    return '\n'.join(commands)


def run_gdb_with_gef(target_binary, port=1234):
    """使用GEF运行GDB"""
    gef_script = create_gef_commands()
    script_file = '/tmp/gef_commands.txt'
    
    os.makedirs(os.path.dirname(script_file), exist_ok=True)
    with open(script_file, 'w') as f:
        f.write(gef_script)
    
    cmd = ['gdb', '-x', script_file, '-ex', f'target remote localhost:{port}', target_binary]
    subprocess.run(cmd)


def run_gdb_with_peda(target_binary, port=1234):
    """使用PEDA运行GDB"""
    peda_script = create_peda_commands()
    script_file = '/tmp/peda_commands.txt'
    
    os.makedirs(os.path.dirname(script_file), exist_ok=True)
    with open(script_file, 'w') as f:
        f.write(peda_script)
    
    cmd = ['gdb', '-x', script_file, '-ex', f'target remote localhost:{port}', target_binary]
    subprocess.run(cmd)


def wait_for_gdbserver(port, timeout=10):
    """等待GDB Server启动"""
    start_time = time.time()
    
    while time.time() - start_time < timeout:
        if check_gdbserver_running(port):
            print(f"GDB Server已在端口 {port} 运行")
            return True
        time.sleep(0.5)
    
    print(f"等待GDB Server超时 ({timeout}秒)")
    return False


def find_free_port(start_port=1234, max_attempts=100):
    """查找空闲端口"""
    for port in range(start_port, start_port + max_attempts):
        try:
            sock = socket.socket(socket.AF_INET, socket.SOCK_STREAM)
            sock.settimeout(0.1)
            result = sock.connect_ex(('127.0.0.1', port))
            sock.close()
            
            if result != 0:  # 端口未被占用
                return port
        except:
            pass
    
    return None


def main():
    parser = argparse.ArgumentParser(description='GDB调试辅助工具')
    parser.add_argument('binary', nargs='?', help='目标二进制文件')
    parser.add_argument('--server', '-s', action='store_true', help='启动GDB Server')
    parser.add_argument('--client', '-c', action='store_true', help='连接GDB Server')
    parser.add_argument('--port', '-p', type=int, default=1234, help='端口号')
    parser.add_argument('--wait', '-w', type=int, help='等待GDB Server启动(秒)')
    parser.add_argument('--gef', action='store_true', help='使用GEF')
    parser.add_argument('--peda', action='store_true', help='使用PEDA')
    parser.add_argument('--auto-port', action='store_true', help='自动选择空闲端口')
    
    args = parser.parse_args()
    
    # 自动选择端口
    if args.auto_port:
        args.port = find_free_port()
        if not args.port:
            print("无法找到空闲端口")
            return 1
        print(f"选择端口: {args.port}")
    
    # 等待GDB Server
    if args.wait:
        if not wait_for_gdbserver(args.port, args.wait):
            return 1
    
    if args.server:
        if not args.binary:
            print("启动GDB Server需要指定二进制文件")
            return 1
        
        if not os.path.exists(args.binary):
            print(f"文件不存在: {args.binary}")
            return 1
        
        start_gdbserver(args.binary, args.port)
    
    elif args.client or args.binary:
        if not args.binary:
            print("连接GDB需要指定二进制文件")
            return 1
        
        if args.gef:
            run_gdb_with_gef(args.binary, args.port)
        elif args.peda:
            run_gdb_with_peda(args.binary, args.port)
        else:
            connect_gdb(args.binary, args.port)
    
    else:
        parser.print_help()
    
    return 0


if __name__ == '__main__':
    sys.exit(main())
