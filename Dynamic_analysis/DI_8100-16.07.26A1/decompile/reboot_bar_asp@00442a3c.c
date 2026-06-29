/* 
 * Function: reboot_bar_asp 
 * Address: 0x442a3c 
 * Callers:  
 * Callees: 0x40f5f4(httpd_cgi_ret), 0x42b73c(jhl_gl_reboot_timer), 0x46a858(user_opt_log_add) 
 */

void reboot_bar_asp(undefined4 param_1)

{
  char *__s1;
  int iVar1;
  undefined4 uVar2;
  undefined4 uVar3;
  char acStack_210 [512];
  
  user_opt_log_add(param_1,&DAT_0058462c);
  __s1 = (char *)nvram_get("http_lanport");
  if (__s1 != (char *)0x0) {
    iVar1 = strcmp(__s1,"80");
    if (iVar1 == 0) {
      uVar2 = nvram_get("lan_ipaddr");
      iVar1 = sprintf(acStack_210,"{\"msg\":\"ok\",\"ip\":\"%s\"}",uVar2);
      jhl_gl_reboot_timer(3000);
      httpd_cgi_ret(param_1,acStack_210,iVar1,4);
      return;
    }
  }
  uVar2 = nvram_get("lan_ipaddr");
  uVar3 = nvram_get("http_lanport");
  iVar1 = sprintf(acStack_210,"{\"msg\":\"ok\",\"ip\":\"%s:%s\"}",uVar2,uVar3);
  jhl_gl_reboot_timer(3000);
  httpd_cgi_ret(param_1,acStack_210,iVar1,4);
  return;
}

