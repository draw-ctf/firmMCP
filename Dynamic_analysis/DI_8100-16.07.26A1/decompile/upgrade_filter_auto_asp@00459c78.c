/* 
 * Function: upgrade_filter_auto_asp 
 * Address: 0x459c78 
 * Callers:  
 * Callees: 0x40cca0(httpd_get_parm), 0x40f5f4(httpd_cgi_ret) 
 */

void upgrade_filter_auto_asp(undefined4 param_1)

{
  int iVar1;
  int iVar2;
  undefined4 local_418;
  undefined4 local_414;
  char acStack_218 [512];
  
  memset(acStack_218,0,0x200);
  iVar1 = httpd_get_parm(param_1,"enable");
  iVar2 = httpd_get_parm(param_1,"time");
  snprintf(acStack_218,0x200,"http://www.wayos.cn/versionupdate/version/RT-3052-features.rar");
  nvram_set("filter_auto_upgrade_url",acStack_218);
  if (iVar1 != 0) {
    nvram_set("filter_auto_upgrade_enable",iVar1);
  }
  if (iVar2 != 0) {
    nvram_set("filter_auto_upgrade_time",iVar2);
  }
  jhl_parm_commit();
  start_auto_filter_upgrade();
  local_418 = 0x7465727b;
  local_414 = 0x7d303a;
  httpd_cgi_ret(param_1,&local_418,7,4);
  return;
}

