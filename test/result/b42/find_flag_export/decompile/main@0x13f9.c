/*
 * Function: main
 * Address: 0x13f9
 * Callers: 0x1140
 * Callees: 0x10e0, 0x1120, 0x1130, 0x1240, 0x132f
 */

__int64 __fastcall main(int a1, char **a2, char **a3)
{
  __gid_t rgid; // [rsp+Ch] [rbp-4h]

  setvbuf(stdin, 0, 2, 0);
  setvbuf(stdout, 0, 2, 0);
  rgid = getegid();
  setresgid(rgid, rgid, rgid);
  sub_1240();
  sub_132F();
  return 0;
}