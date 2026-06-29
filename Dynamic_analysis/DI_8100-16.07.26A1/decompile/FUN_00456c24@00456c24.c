/* 
 * Function: FUN_00456c24 
 * Address: 0x456c24 
 * Callers:  
 * Callees: 0x40f5f4(httpd_cgi_ret) 
 */

void FUN_00456c24(undefined4 param_1)

{
  undefined *puVar1;
  int iVar2;
  char acStack_408 [1024];
  
  puVar1 = (undefined *)nvram_get("wysLanguage");
  if (puVar1 == (undefined *)0x0) {
    puVar1 = &DAT_005868a4;
  }
  iVar2 = sprintf(acStack_408,"{wysLanguage:\'%s\'}",puVar1);
  httpd_cgi_ret(param_1,acStack_408,iVar2,4);
  return;
}

