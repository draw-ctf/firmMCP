/* 
 * Function: wan_ping_asp 
 * Address: 0x45df10 
 * Callers:  
 * Callees: 0x40cca0(httpd_get_parm), 0x40f5f4(httpd_cgi_ret) 
 */

void wan_ping_asp(undefined4 param_1)

{
  int iVar1;
  char acStack_1398 [5000];
  
  iVar1 = httpd_get_parm(param_1,"wan_ping");
  if (iVar1 != 0) {
    nvram_set("wan_ping",iVar1);
    jhl_parm_commit();
    jhl_setwanxx();
    iVar1 = sprintf(acStack_1398,"{\"wan_ping\":\"%s\"}",iVar1);
    httpd_cgi_ret(param_1,acStack_1398,iVar1,4);
    return;
  }
  nvram_set("wan_ping",&DAT_00584bf0);
  jhl_parm_commit();
  jhl_setwanxx();
  iVar1 = sprintf(acStack_1398,"{\"wan_ping\":\"%s\"}",&DAT_00584bf0);
  httpd_cgi_ret(param_1,acStack_1398,iVar1,4);
  return;
}

