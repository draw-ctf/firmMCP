/*
 * Function: dofunc
 * Address: 0x8048554
 * Callers: 0x80485bb
 * Callees: 0x80483b0, 0x80483c0, 0x80483d0
 */

int dofunc()
{
  _BYTE buf[28]; // [esp+Ch] [ebp-1Ch] BYREF

  system("echo welcome to xzctf,have a fan time\n");
  puts("please tell me your name");
  read(0, &::buf, 0x100u);
  puts("now it's your play time~");
  read(0, buf, 0x30u);
  return 0;
}