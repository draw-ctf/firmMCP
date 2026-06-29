/* 
 * Function: jhl_gl_reboot_timer 
 * Address: 0x42b73c 
 * Callers: 0x420874(FUN_00420874), 0x42da50(upfile_cgi), 0x442408(restore_cgi), 0x44299c(reboot_asp), 0x442a3c(reboot_bar_asp), 0x442bbc(FUN_00442bbc), 0x442e58(FUN_00442e58), 0x478774(FUN_00478774), 0x4835f8(shut_set_asp) 
 * Callees:  
 */

undefined4 jhl_gl_reboot_timer(int param_1)

{
  int iVar1;
  
  if (gl_reset_timer != 0) {
    return 1;
  }
  DAT_005f7e20 = 0;
  DAT_005f7e1c = __reboot_timer_fun;
  iVar1 = jiffies_get();
  DAT_005f7e18 = iVar1 + param_1;
  add_timer(&gl_reset_timer);
  return 0;
}

