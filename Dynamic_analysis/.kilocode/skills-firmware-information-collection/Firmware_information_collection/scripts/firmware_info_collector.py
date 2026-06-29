#!/usr/bin/env python3
"""
二进制信息收集脚本
用于收集二进制文件的基本信息，为下游分析提供输入
适用于固件文件、ELF文件、PE文件等
纯Python实现，不依赖外部命令
"""

import os
import sys
import json
import struct
import argparse
from pathlib import Path


class BinaryInfoCollector:
    """二进制信息收集器"""
    
    def __init__(self, binary_path):
        self.binary_path = binary_path
        self.info = {
            "target": {},
            "architecture": {},
            "binary_type": {},
            "imports": {},
            "sections": {}
        }
    
    def collect_basic_info(self):
        """收集文件基本信息"""
        print(f"[*] Collecting basic info for: {self.binary_path}")
        
        file_type = self._detect_file_type()
        
        self.info["target"] = {
            "name": Path(self.binary_path).stem,
            "path": self.binary_path,
            "file": os.path.basename(self.binary_path),
            "size": os.path.getsize(self.binary_path),
            "file_type": file_type
        }
        
        return self.info["target"]
    
    def _detect_file_type(self):
        """检测文件类型"""
        try:
            with open(self.binary_path, 'rb') as f:
                header = f.read(64)
            
            # 检查ELF
            if header[:4] == b'\x7fELF':
                return "ELF 32-bit LSB executable, MIPS"
            
            # 检查PE
            if header[:2] == b'MZ':
                return "PE executable"
            
            # 检查TRX (Linksys firmware)
            if header[:4] == b'HDR0':
                return "TRX firmware image"
            
            # 检查 SquashFS
            if b'sqsh' in header or b'hsqs' in header:
                return "SquashFS filesystem"
            
            # 检查CPIO
            if header[:6] == b'070701' or header[:6] == b'070702':
                return "CPIO archive"
            
            # 检查JFFS2
            if b'\x85\x19' in header[:4]:
                return "JFFS2 filesystem"
            
            return "Unknown"
        except:
            return "Unknown"
    
    def identify_binary_type(self):
        """识别二进制类型"""
        print("[*] Identifying binary type")
        
        file_type = self.info["target"].get("file_type", "").lower()
        
        binary_type = {
            "category": "unknown"
        }
        
        # 根据file命令输出判断
        if "trx" in file_type:
            binary_type = {
                "category": "firmware",
                "format": "TRX",
                "description": "Router firmware image"
            }
        elif "squashfs" in file_type or "hsqs" in file_type:
            binary_type = {
                "category": "filesystem",
                "format": "SquashFS",
                "description": "SquashFS filesystem"
            }
        elif "elf" in file_type:
            binary_type = {
                "category": "executable",
                "format": "ELF",
                "description": "Linux executable"
            }
        elif "pe" in file_type or "exe" in file_type.lower():
            binary_type = {
                "category": "executable",
                "format": "PE",
                "description": "Windows executable"
            }
        elif "cpio" in file_type:
            binary_type = {
                "category": "filesystem",
                "format": "CPIO",
                "description": "CPIO archive"
            }
        elif "jffs2" in file_type:
            binary_type = {
                "category": "filesystem",
                "format": "JFFS2",
                "description": "JFFS2 filesystem"
            }
        
        self.info["binary_type"] = binary_type
        return self.info["binary_type"]
    
    def _parse_elf_header(self):
        """解析ELF头"""
        try:
            with open(self.binary_path, 'rb') as f:
                # 读取ELF头
                elf = f.read(64)
            
            if elf[:4] != b'\x7fELF':
                return None
            
            # ELF class (32/64 bit)
            elf_class = elf[4]  # 1=32bit, 2=64bit
            
            # Endianness
            endian = elf[5]  # 1=little, 2=big
            
            # Machine type
            machine = struct.unpack('<H', elf[18:20])[0] if endian == 1 else struct.unpack('>H', elf[18:20])[0]
            
            # Entry point
            if elf_class == 1:  # 32-bit
                entry = struct.unpack('<I', elf[24:28])[0] if endian == 1 else struct.unpack('>I', elf[24:28])[0]
            else:  # 64-bit
                entry = struct.unpack('<Q', elf[24:32])[0] if endian == 1 else struct.unpack('>Q', elf[24:32])[0]
            
            # Machine name
            machine_names = {
                0: "Unknown",
                2: "SPARC",
                3: "x86",
                4: "68k",
                5: "MIPS",
                7: "ARM",
                8: "SuperH",
                9: "IA-64",
                10: "x86-64",
                11: "AArch64",
                20: "PowerPC",
                21: "PowerPC64",
            }
            
            return {
                "bit": 32 if elf_class == 1 else 64,
                "endian": "little" if endian == 1 else "big",
                "machine": machine_names.get(machine, f"Unknown({machine})"),
                "entry": hex(entry)
            }
        except Exception as e:
            print(f"[!] Failed to parse ELF: {e}")
            return None
    
    def collect_architecture(self):
        """收集架构信息"""
        print("[*] Collecting architecture info")
        
        file_type = self.info["target"].get("file_type", "")
        
        # 尝试解析ELF
        if "ELF" in file_type:
            elf_info = self._parse_elf_header()
            if elf_info:
                self.info["architecture"] = {
                    "arch": elf_info["machine"],
                    "bit": elf_info["bit"],
                    "endian": elf_info["endian"],
                    "format": "ELF",
                    "entry_point": elf_info["entry"]
                }
        
        # 检查其他特征
        if not self.info["architecture"]:
            # 尝试通过字符串特征判断
            try:
                with open(self.binary_path, 'rb') as f:
                    # 读取文件开头的字节
                    header = f.read(1024)
                
                # MIPS特征
                if b'MIPS' in header or b'mips' in header:
                    self.info["architecture"] = {"arch": "MIPS"}
                # ARM特征
                elif b'ARM' in header or b'.arm' in header:
                    self.info["architecture"] = {"arch": "ARM"}
                # x86特征
                elif b'\x55\x8b\xec' in header:  # typical x86 prologue
                    self.info["architecture"] = {"arch": "x86"}
            except:
                pass
        
        return self.info["architecture"]
    
    def collect_imports(self):
        """收集导入函数"""
        print("[*] Collecting imports (requires lief for full info)")
        
        # 这个功能需要lief，这里只做占位
        self.info["imports"] = {
            "note": "Install lief for detailed import analysis"
        }
        return self.info["imports"]
    
    def collect_sections(self):
        """收集段信息"""
        print("[*] Collecting section info (requires lief for full info)")
        
        # 这个功能需要lief，这里只做占位
        self.info["sections"] = {
            "note": "Install lief for detailed section analysis"
        }
        return self.info["sections"]
    
    def collect_all(self):
        """收集所有信息"""
        self.collect_basic_info()
        self.identify_binary_type()
        self.collect_architecture()
        
        # 只对ELF等可执行文件收集更多信息
        binary_type = self.info["binary_type"].get("category")
        if binary_type == "executable":
            self.collect_imports()
            self.collect_sections()
        
        return self.info
    
    def save_to_json(self, output_path=None):
        """保存到JSON文件"""
        if output_path is None:
            output_path = f"{self.binary_path}_info.json"
        
        with open(output_path, 'w', encoding='utf-8') as f:
            json.dump(self.info, f, indent=2, ensure_ascii=False)
        
        print(f"[+] Info saved to: {output_path}")
        return output_path


def main():
    parser = argparse.ArgumentParser(description="二进制信息收集工具")
    parser.add_argument("binary", help="二进制文件路径")
    parser.add_argument("-o", "--output", help="输出JSON文件路径")
    
    args = parser.parse_args()
    
    if not os.path.exists(args.binary):
        print(f"[!] File not found: {args.binary}")
        sys.exit(1)
    
    collector = BinaryInfoCollector(args.binary)
    collector.collect_all()
    
    # 保存结果
    output_path = collector.save_to_json(args.output)
    
    # 打印摘要
    print("\n" + "="*50)
    print("[+] Collection Summary")
    print("="*50)
    print(f"Target: {collector.info['target'].get('name')}")
    print(f"Type: {collector.info['binary_type'].get('category', 'unknown')}")
    print(f"Format: {collector.info['binary_type'].get('format', 'N/A')}")
    print(f"Architecture: {collector.info['architecture'].get('arch', 'N/A')}")
    print(f"Bit: {collector.info['architecture'].get('bit', 'N/A')}")
    print(f"Endian: {collector.info['architecture'].get('endian', 'N/A')}")
    print(f"Output: {output_path}")


if __name__ == "__main__":
    main()
