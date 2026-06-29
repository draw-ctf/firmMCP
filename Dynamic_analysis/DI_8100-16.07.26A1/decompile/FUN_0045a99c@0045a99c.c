/* 
 * Function: FUN_0045a99c 
 * Address: 0x45a99c 
 * Callers:  
 * Callees: 0x40f5f4(httpd_cgi_ret) 
 */

void FUN_0045a99c(undefined4 param_1)

{
  uint uVar1;
  uint uVar2;
  char acStack_490 [1024];
  undefined1 auStack_90 [128];
  
  memset(auStack_90,0,0x80);
  sq_file_get_ssid_en(auStack_90,0x80);
  uVar1 = snprintf(acStack_490,0x400,"{sq:\'%s\'}",auStack_90);
  uVar2 = 0x3ff;
  if (uVar1 < 0x400) {
    uVar2 = uVar1;
  }
  httpd_cgi_ret(param_1,acStack_490,uVar2,4);
  return;
}

