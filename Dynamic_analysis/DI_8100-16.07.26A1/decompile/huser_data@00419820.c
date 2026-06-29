/* 
 * Function: huser_data 
 * Address: 0x419820 
 * Callers:  
 * Callees: 0x40f5f4(httpd_cgi_ret) 
 */

void huser_data(undefined4 param_1)

{
  char *pcVar1;
  int iVar2;
  char acStack_208 [512];
  
  pcVar1 = (char *)nvram_get("http_hadmin");
  if (pcVar1 == (char *)0x0) {
    pcVar1 = "";
  }
  iVar2 = sprintf(acStack_208,"{http_username:\'%s\'}",pcVar1);
  httpd_cgi_ret(param_1,acStack_208,iVar2,4);
  return;
}

