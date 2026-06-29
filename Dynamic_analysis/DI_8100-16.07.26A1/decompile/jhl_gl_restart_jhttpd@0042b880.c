/* 
 * Function: jhl_gl_restart_jhttpd 
 * Address: 0x42b880 
 * Callers: 0x419514(webgl_asp) 
 * Callees:  
 */

undefined4 jhl_gl_restart_jhttpd(char *param_1,int param_2)

{
  int iVar1;
  
  if (gl_reset_timer != 0) {
    return 1;
  }
  strcpy(gl_exec_service_name,param_1);
  DAT_005f7e20 = 0;
  DAT_005f7e1c = __restart_jhttpd_fun;
  iVar1 = jiffies_get();
  DAT_005f7e18 = iVar1 + param_2;
  add_timer(&gl_reset_timer);
  return 0;
}

