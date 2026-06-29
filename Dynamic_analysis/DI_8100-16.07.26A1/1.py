import struct
import sys
import subprocess

def get_string_from_vaddr(elf_path, vaddr):
    """根据虚拟地址从 ELF 文件中读取字符串（需要先计算文件偏移）"""
    # 此处简化为预先知道字符串在 .rodata 段，可以手动映射
    # 实际可用 pyelftools 解析，或提前用 readelf 获取段映射
    pass

def main():
    elf_path = "jhttpd"
    data = open("route_table.bin", "rb").read()
    i = 0
    count = 0
    while i + 20 <= len(data):
        entry = data[i:i+20]
        path_ptr = struct.unpack('<I', entry[12:16])[0]
        handler = struct.unpack('<I', entry[16:20])[0]
        if path_ptr == 0:
            break
        # 尝试从 ELF 中解析字符串（可用 readelf 辅助）
        # 这里仅打印地址
        print(f"Entry {count:3d}: path=0x{path_ptr:08x} handler=0x{handler:08x}")
        i += 20
        count += 1

if __name__ == "__main__":
    main()