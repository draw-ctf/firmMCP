/* 
 * Function: nat_trig_data 
 * Address: 0x421a98 
 * Callers:  
 * Callees: 0x40f5f4(httpd_cgi_ret) 
 */

void nat_trig_data(undefined4 param_1)

{
  undefined4 uVar1;
  int iVar2;
  char acStack_13b0 [5008];
  
  uVar1 = nvram_get("trigforward");
  iVar2 = sprintf(acStack_13b0,"{\"trigforward\":\"%s\"}",uVar1);
  httpd_cgi_ret(param_1,acStack_13b0,iVar2,4);
  return;
}

