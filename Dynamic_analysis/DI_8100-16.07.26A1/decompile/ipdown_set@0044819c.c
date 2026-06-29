/* 
 * Function: ipdown_set 
 * Address: 0x44819c 
 * Callers: 0x448a1c(web_list_opt_asp), 0x44eebc(userinfo_asp), 0x45ba98(user_list_down_asp) 
 * Callees:  
 */

undefined4 ipdown_set(undefined4 param_1)

{
  int iVar1;
  undefined4 uVar2;
  undefined4 local_d8;
  undefined4 local_d4;
  undefined4 local_d0;
  undefined4 local_cc;
  undefined4 local_c8;
  
  memset(&local_d8,0,200);
  local_d8 = 0x10;
  local_cc = 0x13;
  local_d4 = 0x18;
  local_c8 = param_1;
  iVar1 = jianhl_order_opt_fun(&local_d8,0x18);
  uVar2 = 0xffffffff;
  if (iVar1 == 0) {
    uVar2 = local_d0;
  }
  return uVar2;
}

