/* 
 * Function: login_data 
 * Address: 0x4831d0 
 * Callers:  
 * Callees: 0x40f5f4(httpd_cgi_ret) 
 */

void login_data(undefined4 param_1)

{
  int iVar1;
  char acStack_408 [1024];
  
  iVar1 = sprintf(acStack_408,"{mode:\'%s\'}",&DAT_0057e068);
  httpd_cgi_ret(param_1,acStack_408,iVar1,4);
  return;
}

