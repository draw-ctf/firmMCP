# -*- coding: utf-8 -*-
# BinTrace Facts - IDA plugin entrypoint
#
# 安装方式：
#   把这个文件（bintrace_facts.py）和同目录下的文件夹 bintrace_facts/ 一起放到：
#     - Windows: %IDAUSR%\plugins\
#     - macOS/Linux: ~/.idapro/plugins/
#
# 说明：
#   IDA 默认只扫描 plugins 目录下的 *.py（不递归扫描子目录），
#   所以需要这个顶层入口文件来暴露 PLUGIN_ENTRY()，再转发到包内实现。

import os
import sys

_THIS_DIR = os.path.dirname(__file__)
if _THIS_DIR not in sys.path:
    sys.path.insert(0, _THIS_DIR)

def PLUGIN_ENTRY():
    from bintrace_facts.plugin import PLUGIN_ENTRY as _pe
    return _pe()
