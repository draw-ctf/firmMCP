/* 
 * Function: FUN_0042c88c 
 * Address: 0x42c88c 
 * Callers:  
 * Callees: 0x40f5f4(httpd_cgi_ret) 
 */

void FUN_0042c88c(undefined4 param_1,int param_2)

{
  int iVar1;
  char acStack_158 [256];
  char acStack_58 [64];
  time_t local_18 [2];
  
  if (param_2 != 0) {
    iVar1 = snprintf(acStack_158,0x100,
                     "<html><head><script type=\'text/javascript\'>var P = window.parent, D = P.loadinndlg();function init(){alert(\'%s\');P.reload();}</script><body onLoad=\'init();\'></body></head></html>"
                     ,param_2);
    httpd_cgi_ret(param_1,acStack_158,iVar1,4);
    return;
  }
  time(local_18);
  snprintf(acStack_58,0x40,"%lu",local_18[0]);
  nvram_set("last_update_time",acStack_58);
  nvram_commit();
  iVar1 = snprintf(acStack_158,0x100,
                   "<html><head><script type=\'text/javascript\'>var P = window.parent, D = P.loadinndlg();function init(){window.top.reboot_shutwindow();}</script><body onLoad=\'init();\'></body></head></html>"
                  );
  httpd_cgi_ret(param_1,acStack_158,iVar1,4);
  return;
}

