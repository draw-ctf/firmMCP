---

name: firmware-information-collection

description: 固件信息收集技能。用于收集固件的基本信息，包括文件类型、架构、Web服务器类型、文件系统等，为下游分析模式提供标准化输入。

---

# Firmware Information Collection Skill

## Overview

此技能用于收集固件的基本信息，包括文件类型、架构、Web服务器等，为下游分析提供输入。

## Instructions

### 1. 文件基本信息收集

使用Python脚本收集文件信息：

```python
import os
import json

def collect_file_info(firmware_path):
    """收集文件基本信息"""
    info = {
        "file_path": firmware_path,
        "file_name": os.path.basename(firmware_path),
        "file_size": os.path.getsize(firmware_path),
    }
    return info
```

### 2. 架构识别

使用lief或readelf识别架构：

```python
import lief

def get_architecture(binary_path):
    """识别二进制架构"""
    binary = lief.parse(binary_path)
    return {
        "arch": str(binary.header.machine_type),
        "bit": 64 if "64" in binary.header.identity_class.name else 32,
        "endian": str(binary.header.identity_data),
        "format": str(binary.format)
    }
```

### 3. Web服务器识别

搜索Web相关二进制：

```python
import subprocess
import os

def find_web_server(extracted_path):
    """查找Web服务器二进制"""
    web_bins = ["httpd", "jhttpd", "webs", "lighttpd", "goahead", "boa"]
    found = []
    
    for root, dirs, files in os.walk(extracted_path):
        for f in files:
            if f in web_bins:
                found.append(os.path.join(root, f))
    
    return found
```

### 4. 固件提取

使用binwalk提取：

```python
import subprocess
import os

def extract_firmware(firmware_path, output_dir):
    """提取固件文件系统"""
    cmd = f"binwalk -e {firmware_path} -C {output_dir}"
    subprocess.run(cmd, shell=True)
    return output_dir
```

## Scripts

参考 `scripts/` 目录下的脚本。

## Output

输出JSON格式的上下文信息：
```json
{
  "target": {...},
  "architecture": {...},
  "web_server": {...},
  "extraction": {...}
}
```
