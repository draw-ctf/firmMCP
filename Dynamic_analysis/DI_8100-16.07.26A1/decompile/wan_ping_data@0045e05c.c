/* 
 * Function: wan_ping_data 
 * Address: 0x45e05c 
 * Callers:  
 * Callees: 0x40f5f4(httpd_cgi_ret) 
 */

void wan_ping_data(undefined4 param_1)

{
  undefined4 uVar1;
  int iVar2;
  char acStack_1390 [5000];
  
  uVar1 = nvram_get("wan_ping");
  iVar2 = sprintf(acStack_1390,"{\"wan_ping\":\"%s\"}",uVar1);
  httpd_cgi_ret(param_1,acStack_1390,iVar2,4);
  return;
}

