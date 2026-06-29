/* 
 * Function: sys_runinfo_get 
 * Address: 0x43dfa0 
 * Callers: 0x482de0(menu_1_1_data) 
 * Callees:  
 */

undefined4 sys_runinfo_get(undefined4 *param_1)

{
  int iVar1;
  undefined4 uVar2;
  undefined4 local_d8;
  undefined4 local_d4;
  undefined4 local_cc;
  undefined4 local_c8;
  undefined4 local_c4;
  undefined4 local_c0;
  undefined4 local_bc;
  undefined4 local_b8;
  undefined4 local_b4;
  undefined4 local_b0;
  undefined4 local_a8;
  
  memset(&local_d8,0,200);
  local_d8 = 1;
  local_cc = 4;
  local_d4 = 0x3c;
  iVar1 = jianhl_order_opt_fun(&local_d8,0x3c);
  uVar2 = 0xffffffff;
  if (iVar1 == 0) {
    param_1[7] = local_a8;
    param_1[3] = local_bc;
    param_1[2] = local_c0;
    param_1[4] = local_b8;
    *param_1 = local_c8;
    param_1[1] = local_c4;
    param_1[6] = local_b0;
    param_1[5] = local_b4;
    uVar2 = 0;
  }
  return uVar2;
}

