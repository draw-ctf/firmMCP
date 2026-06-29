/* 
 * Function: pppoe_opt 
 * Address: 0x446ba4 
 * Callers: 0x446c48(pppoe_list_opt_asp) 
 * Callees:  
 */

undefined4 pppoe_opt(undefined2 param_1,undefined2 param_2)

{
  int iVar1;
  undefined4 uVar2;
  undefined4 local_d8;
  undefined4 local_d4;
  undefined4 local_d0;
  undefined4 local_cc;
  undefined2 local_c8;
  undefined2 local_c6;
  
  memset(&local_d8,0,200);
  local_d8 = 9;
  local_cc = 7;
  local_d4 = 0x14;
  local_c8 = param_1;
  local_c6 = param_2;
  iVar1 = jianhl_order_opt_fun(&local_d8,0x14);
  uVar2 = 0xffffffff;
  if (iVar1 == 0) {
    uVar2 = local_d0;
  }
  return uVar2;
}

