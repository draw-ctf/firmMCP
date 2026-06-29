/*
 * Function: delete_char
 * Address: 0x40091f
 * Callers: none
 * Callees: none
 */

_BYTE *__fastcall delete_char(__int64 a1, char a2)
{
  int v2; // eax
  _BYTE *result; // rax
  int v4; // [rsp+14h] [rbp-8h]
  int i; // [rsp+18h] [rbp-4h]

  v4 = 0;
  for ( i = 0; *(_BYTE *)(i + a1); ++i )
  {
    if ( *(_BYTE *)(i + a1) != a2 )
    {
      v2 = v4++;
      *(_BYTE *)(a1 + v2) = *(_BYTE *)(i + a1);
    }
  }
  result = (_BYTE *)(v4 + a1);
  *result = 0;
  return result;
}