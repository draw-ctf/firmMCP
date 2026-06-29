/* 
 * Function: jhl_nat_more_del_iface 
 * Address: 0x4239f8 
 * Callers: 0x4241a4(menu_nat_more_asp) 
 * Callees:  
 */

void jhl_nat_more_del_iface(undefined4 param_1,undefined4 param_2)

{
  undefined1 auStack_130 [256];
  undefined *local_30;
  char *local_2c;
  undefined *local_28;
  undefined1 *local_24;
  undefined *local_20;
  char *local_1c;
  undefined4 local_18;
  
  memset(auStack_130,0,0x100);
  local_1c = (char *)nvram_get("lan_ifname");
  if (local_1c == (char *)0x0) {
    local_1c = "";
  }
  ip_get_duolan(param_1,param_2,auStack_130);
  local_30 = &DAT_00582880;
  local_2c = "addr";
  local_28 = &DAT_0057fda8;
  local_18 = 0;
  local_20 = &DAT_00580534;
  local_24 = auStack_130;
  _eval(&local_30,0,0,0);
  return;
}

