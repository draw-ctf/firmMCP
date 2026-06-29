/* 
 * Function: FUN_00442bbc 
 * Address: 0x442bbc 
 * Callers:  
 * Callees: 0x40cca0(httpd_get_parm), 0x40f5f4(httpd_cgi_ret), 0x42b73c(jhl_gl_reboot_timer), 0x4426c0(defaults_asp_timer_fun) 
 */

void FUN_00442bbc(undefined4 param_1)

{
  char *pcVar1;
  int iVar2;
  undefined4 uVar3;
  undefined4 uVar4;
  char acStack_210 [512];
  
  pcVar1 = (char *)httpd_get_parm(param_1,"mode");
  if (pcVar1 == (char *)0x0) {
    pcVar1 = "1";
  }
  iVar2 = atoi(pcVar1);
  if (iVar2 - 1U < 2) {
    defaults_asp_timer_fun(iVar2);
    jhl_gl_reboot_timer(3000);
  }
  pcVar1 = (char *)nvram_get("http_lanport");
  if (pcVar1 != (char *)0x0) {
    iVar2 = strcmp(pcVar1,"80");
    if (iVar2 == 0) {
      uVar3 = nvram_get("lan_ipaddr");
      iVar2 = sprintf(acStack_210,"{\"msg\":\"ok\",\"ip\":\"%s\"}",uVar3);
      httpd_cgi_ret(param_1,acStack_210,iVar2,4);
      return;
    }
  }
  uVar3 = nvram_get("lan_ipaddr");
  uVar4 = nvram_get("http_lanport");
  iVar2 = sprintf(acStack_210,"{\"msg\":\"ok\",\"ip\":\"%s:%s\"}",uVar3,uVar4);
  httpd_cgi_ret(param_1,acStack_210,iVar2,4);
  return;
}

