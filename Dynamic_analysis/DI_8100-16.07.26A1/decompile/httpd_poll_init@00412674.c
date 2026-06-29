/* 
 * Function: httpd_poll_init 
 * Address: 0x412674 
 * Callers: 0x413b14(main) 
 * Callees:  
 */

undefined4 httpd_poll_init(void)

{
  undefined4 *puVar1;
  int iVar2;
  
  iVar2 = 1;
  array_conn = DAT_005d1104;
  DAT_005e9cf4 = 1;
  if (DAT_005d1100 == -1) {
    curfds = 1;
  }
  else {
    DAT_005e9cfc = 1;
    curfds = 2;
    iVar2 = 2;
    DAT_005e9cf8 = DAT_005d1100;
  }
  puVar1 = &array_conn + iVar2 * 2;
  do {
    iVar2 = iVar2 + 1;
    *puVar1 = 0xffffffff;
    puVar1 = puVar1 + 2;
  } while (iVar2 < 0x1400);
  return 0;
}

