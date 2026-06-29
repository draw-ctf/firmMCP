/*
 * Function: deregister_tm_clones
 * Address: 0x4007c0
 * Callers: 0x400840
 * Callees: none
 */

__int64 deregister_tm_clones()
{
  __int64 result; // rax

  result = 6299783LL - (_QWORD)&_bss_start;
  if ( (unsigned __int64)(6299783LL - (_QWORD)&_bss_start) > 0xE )
    return 0;
  return result;
}