from pwn import *

context.arch = 'mips'
context.endian = 'little'
context.bits = 32

binary = ELF('./jhttpd')
rop = ROP(binary)

# 遍历所有找到的 gadget
print("All gadgets found:")
for addr, g in rop.gadgets.items():
    # g.insns 是指令序列列表
    insns_str = '; '.join(g.insns)
    print(f"0x{addr:x}: {insns_str}")
