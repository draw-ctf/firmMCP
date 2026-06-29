/*
 * Function: sub_11E0
 * Address: 0x11e0
 * Callers: none
 * Callees: 0x10b0, 0x1170
 */

FILE **sub_11E0()
{
  FILE **result; // rax

  if ( !byte_4028 )
  {
    if ( &__cxa_finalize )
      _cxa_finalize(off_4008);
    result = sub_1170();
    byte_4028 = 1;
  }
  return result;
}