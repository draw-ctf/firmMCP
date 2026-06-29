/* 
 * Function: group_del 
 * Address: 0x446f50 
 * Callers: 0x4471bc(FUN_004471bc) 
 * Callees:  
 */

undefined4 group_del(undefined1 param_1)

{
  int iVar1;
  undefined4 uVar2;
  undefined4 local_d8;
  undefined4 local_d4;
  undefined4 local_d0;
  undefined4 local_cc;
  undefined1 local_a8;
  
  memset(&local_d8,0,200);
  local_d8 = 0x10;
  local_cc = 2;
  local_d4 = 0x34;
  local_a8 = param_1;
  iVar1 = jianhl_order_opt_fun(&local_d8,0x34);
  uVar2 = 0xffffffff;
  if (iVar1 == 0) {
    uVar2 = local_d0;
  }
  return uVar2;
}

