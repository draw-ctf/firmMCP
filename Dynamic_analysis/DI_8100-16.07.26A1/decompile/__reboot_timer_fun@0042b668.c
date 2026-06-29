/* 
 * Function: __reboot_timer_fun 
 * Address: 0x42b668 
 * Callers:  
 * Callees:  
 */

void __reboot_timer_fun(void)

{
  system("echo \"upgrade re_boot, System will reboot!\" >/dev/console");
                    /* WARNING: Could not recover jumptable at 0x0042b69c. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  re_boot();
  return;
}

