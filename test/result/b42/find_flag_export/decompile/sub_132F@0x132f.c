/*
 * Function: sub_132F
 * Address: 0x132f
 * Callers: 0x13f9
 * Callees: 0x10d0, 0x1100, 0x1110
 */

unsigned __int64 sub_132F()
{
  char format[32]; // [rsp+0h] [rbp-60h] BYREF
  _BYTE format_1[56]; // [rsp+20h] [rbp-40h] BYREF
  unsigned __int64 v3; // [rsp+58h] [rbp-8h]

  v3 = __readfsqword(0x28u);
  printf("Hi! What's your name? ");
  gets(format);
  printf("Nice to meet you, ");
  strcat(format, "!\n");
  printf(format);
  printf("Anything else? ");
  gets(format_1);
  return __readfsqword(0x28u) ^ v3;
}