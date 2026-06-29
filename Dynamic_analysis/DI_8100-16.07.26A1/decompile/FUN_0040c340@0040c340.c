/* 
 * Function: FUN_0040c340 
 * Address: 0x40c340 
 * Callers: 0x485130(_fini) 
 * Callees:  
 */

void FUN_0040c340(void)

{
  code *pcVar1;
  
  if (DAT_005d8410 == '\0') {
    while( true ) {
      pcVar1 = *(code **)PTR_DAT_005cfb00;
      if (pcVar1 == (code *)0x0) break;
      PTR_DAT_005cfb00 = PTR_DAT_005cfb00 + 4;
      (*pcVar1)();
    }
    __deregister_frame_info(&DWORD_0058dc5c);
    DAT_005d8410 = '\x01';
  }
  return;
}

