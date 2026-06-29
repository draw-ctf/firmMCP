/* 
 * Function: dhcp_detect_list_data_timeout 
 * Address: 0x44fda4 
 * Callers:  
 * Callees:  
 */

void dhcp_detect_list_data_timeout(int param_1)

{
  int iVar1;
  
  if (*(int *)(param_1 + 0x192b0) < 3) {
    *(int *)(param_1 + 0x192b0) = *(int *)(param_1 + 0x192b0) + 1;
    iVar1 = jiffies_get();
    *(int *)(param_1 + 0x192a0) = param_1;
    *(code **)(param_1 + 0x1929c) = dhcp_detect_list_data_timeout;
    *(int *)(param_1 + 0x19298) = iVar1 + 1000;
                    /* WARNING: Could not recover jumptable at 0x0044fe20. Too many branches */
                    /* WARNING: Treating indirect jump as call */
    add_timer(param_1 + 0x19290);
    return;
  }
  *(code **)(param_1 + 0x1929c) = httpd_keep_alive_timeout;
  iVar1 = jiffies_get();
  *(int *)(param_1 + 0x19298) = iVar1 + 5000;
  add_timer(param_1 + 0x19290);
                    /* WARNING: Could not recover jumptable at 0x0044fe6c. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  dhcp_detect_list_data_send(param_1);
  return;
}

