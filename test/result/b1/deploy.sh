#!/bin/bash
# Deploy script for PWN2 binary debugging environment
# Binary: /mnt/c/draw/project/test/test_1/PWN2
# Vulnerability: Stack overflow in encrypt function (0x4009a0) via gets()
# Offset: 88 bytes
# ROP: pop rdi; ret (0x400c83), ret (0x4006b9)

set -e

echo "=== PWN2 Binary Environment Check ==="

# 1. Check system libc version
echo "[*] Checking libc version..."
ldd --version | head -1

# 2. Check binary file info
echo "[*] Binary info:"
file /mnt/c/draw/project/test/test_1/PWN2

# 3. Check binary executability
echo "[*] Setting execute permission..."
chmod +x /mnt/c/draw/project/test/test_1/PWN2

# 4. Check dependencies
echo "[*] Checking binary dependencies..."
ldd /mnt/c/draw/project/test/test_1/PWN2

# 5. Check required tools
echo "[*] Checking required tools..."
command -v gdb >/dev/null 2>&1 && echo "  [OK] gdb: $(gdb --version | head -1)" || echo "  [MISSING] gdb"
command -v python3 >/dev/null 2>&1 && echo "  [OK] python3: $(python3 --version)" || echo "  [MISSING] python3"

# 6. Check pwntools
echo "[*] Checking pwntools..."
if python3 -c "from pwn import *" 2>/dev/null; then
    echo "  [OK] pwntools available"
else
    echo "  [MISSING] pwntools - install with: pip3 install pwntools"
fi

# 7. Install missing dependencies if needed
if ! python3 -c "from pwn import *" 2>/dev/null; then
    echo "[*] Installing pwntools..."
    pip3 install pwntools
fi

echo ""
echo "=== Environment Ready ==="
echo ""
echo "Run binary:"
echo "  ./PWN2"
echo ""
echo "Debug with GDB:"
echo "  gdb -q ./PWN2"
echo ""
echo "Debug with GDB + pwntools:"
echo "  gdb -q ./PWN2 -ex 'set follow-fork-mode child' -ex 'r'"
echo ""
echo "Exploit template (Python):"
cat << 'EOF'
#!/usr/bin/env python3
from pwn import *

context.binary = './PWN2'
context.log_level = 'debug'

# Libc info
libc = ELF('/lib/x86_64-linux-gnu/libc.so.6')

# ROP gadgets
POP_RDI = 0x400c83
RET = 0x4006b9

# Stack overflow offset: 88 bytes
OFFSET = 88

# Libc path for this system
LIBC_PATH = '/lib/x86_64-linux-gnu/libc.so.6'

p = process('./PWN2')
# payload = b'A' * OFFSET + p64(RET) + p64(POP_RDI) + ...
p.interactive()
EOF