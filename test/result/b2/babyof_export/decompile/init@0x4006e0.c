/*
 * Function: init
 * Address: 0x4006e0
 * Callers: 0x400550
 * Callees: 0x4004f0
 */

void __fastcall init(unsigned int a1, __int64 a2, __int64 a3)
{
  signed __int64 v4; // rbp
  __int64 i; // rbx

  v4 = &off_600E18 - off_600E10;
  init_proc();
  if ( v4 )
  {
    for ( i = 0; i != v4; ++i )
      ((void (__fastcall *)(_QWORD, __int64, __int64))off_600E10[i])(a1, a2, a3);
  }
}