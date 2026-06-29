/*
 * Function: sub_400632
 * Address: 0x400632
 * Callers: 0x40066b
 * Callees: 0x400520, 0x400530
 */

int sub_400632()
{
  _BYTE buf[64]; // [rsp+0h] [rbp-40h] BYREF

  puts("Do you know how to do buffer overflow?");
  read(0, buf, 0x100u);
  return puts("I hope you win");
}