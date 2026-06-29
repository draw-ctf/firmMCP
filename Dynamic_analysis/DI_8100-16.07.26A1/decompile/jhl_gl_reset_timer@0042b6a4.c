/* 
 * Function: jhl_gl_reset_timer 
 * Address: 0x42b6a4 
 * Callers: 0x420604(macset_asp), 0x4835f8(shut_set_asp) 
 * Callees:  
 */

undefined4 jhl_gl_reset_timer(int param_1)

{
  int iVar1;
  
  if (gl_reset_timer != 0) {
    return 1;
  }
  DAT_005f7e20 = 0;
  DAT_005f7e1c = __retset_timer_fun;
  iVar1 = jiffies_get();
  DAT_005f7e18 = iVar1 + param_1;
  add_timer(&gl_reset_timer);
  return 0;
}

