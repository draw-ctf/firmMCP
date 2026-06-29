/*
 * Function: sub_400600
 * Address: 0x400600
 * Callers: none
 * Callees: 0x400590
 */

FILE **sub_400600()
{
  FILE **result; // rax

  if ( !byte_601068 )
  {
    result = sub_400590();
    byte_601068 = 1;
  }
  return result;
}