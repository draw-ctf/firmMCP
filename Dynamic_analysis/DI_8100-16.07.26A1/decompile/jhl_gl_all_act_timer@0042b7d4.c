/* 
 * Function: jhl_gl_all_act_timer 
 * Address: 0x42b7d4 
 * Callers: 0x442850(defaults_asp) 
 * Callees:  
 */

undefined4 jhl_gl_all_act_timer(int param_1,undefined4 param_2,undefined4 param_3)

{
  int iVar1;
  
  if (gl_reset_timer != 0) {
    return 1;
  }
  DAT_005f7e1c = param_2;
  DAT_005f7e20 = param_3;
  iVar1 = jiffies_get();
  DAT_005f7e18 = iVar1 + param_1;
  add_timer(&gl_reset_timer);
  return 0;
}

