/* 
 * Function: jhl_vpn_link_uptime 
 * Address: 0x41841c 
 * Callers: 0x46dcdc(get_vpn_state) 
 * Callees: 0x418228(reltime) 
 */

void jhl_vpn_link_uptime(undefined1 *param_1,undefined4 param_2)

{
  undefined4 uVar1;
  int iVar2;
  sysinfo local_58;
  int local_18 [2];
  
  *param_1 = 0x2d;
  param_1[1] = 0;
  sysinfo(&local_58);
  uVar1 = jhl_vpndtime(param_2);
  iVar2 = f_read(uVar1,local_18,4);
  if (iVar2 != 4) {
    return;
  }
  reltime(param_1,local_58.uptime - local_18[0]);
  return;
}

