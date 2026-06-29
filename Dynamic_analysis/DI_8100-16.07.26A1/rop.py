from pwn import *

context.arch = 'mips'
context.endian = 'little'
context.bits = 32

binary = ELF('./jhttpd')
rop = ROP(binary)

# 查找特定 gadget
rop.find_gadget(['addiu $a0, $sp', 'move $a1, $zero'])

# 打印所有找到的 gadget
for g in rop.gadgets:
    print(hex(g), rop.gadgets[g])
