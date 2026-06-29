/*
 * Function: vuln
 * Address: 0x401196
 * Callers: 0x4011e6
 * Callees: 0x4010a0
 */

__int64 vuln()
{
  _BYTE buf[256]; // [rsp+0h] [rbp-100h] BYREF

  read(0, buf, 0x140u);
  return 0;
}