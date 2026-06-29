/* 
 * Function: dns_special_debug_data 
 * Address: 0x43d500 
 * Callers: 0x43d58c(FUN_0043d58c) 
 * Callees: 0x40f5f4(httpd_cgi_ret) 
 */

void dns_special_debug_data(undefined4 param_1)

{
  undefined2 *puVar1;
  int iVar2;
  char acStack_108 [256];
  
  puVar1 = (undefined2 *)nvram_get("dns_special_debug");
  if (puVar1 == (undefined2 *)0x0) {
    puVar1 = &DAT_00584bf0;
  }
  iVar2 = sprintf(acStack_108,"{en:\'%s\'}",puVar1);
  httpd_cgi_ret(param_1,acStack_108,iVar2,4);
  return;
}

