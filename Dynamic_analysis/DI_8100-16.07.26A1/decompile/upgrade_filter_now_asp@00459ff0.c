/* 
 * Function: upgrade_filter_now_asp 
 * Address: 0x459ff0 
 * Callers:  
 * Callees: 0x459ddc(upgrade_filter_timeout) 
 */

undefined4 upgrade_filter_now_asp(int param_1)

{
  char acStack_410 [512];
  char acStack_210 [512];
  
  memset(acStack_210,0,0x200);
  snprintf(acStack_210,0x200,"http://www.wayos.cn/versionupdate/version/%s-features.rar",
           &DAT_0057e068);
  nvram_set("tzk_state",&DAT_00485340);
  sprintf(acStack_410,"wys wget download %s &",acStack_210);
  jhl_system(acStack_410);
  *(undefined4 *)(param_1 + 0x192b0) = 0;
  upgrade_filter_timeout(param_1);
  return 0;
}

