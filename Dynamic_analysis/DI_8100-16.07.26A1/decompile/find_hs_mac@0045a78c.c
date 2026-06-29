/* 
 * Function: find_hs_mac 
 * Address: 0x45a78c 
 * Callers: 0x45a864(FUN_0045a864) 
 * Callees:  
 */

undefined4 find_hs_mac(int param_1,undefined4 *param_2)

{
  int iVar1;
  undefined4 uVar2;
  undefined4 local_210;
  undefined4 local_20c;
  int local_208;
  undefined4 local_204;
  int local_200;
  undefined4 local_1fc;
  undefined1 local_1f8;
  undefined1 local_1f7;
  
  memset(&local_210,0,0x200);
  local_200 = *(int *)(param_1 + 0x1924c);
  uVar2 = 0xffffffff;
  if (local_200 != 0) {
    local_210 = 0xd;
    local_204 = 0x1e;
    local_20c = 0x200;
    iVar1 = jianhl_order_opt_fun(&local_210,0x200);
    uVar2 = 0xffffffff;
    if ((iVar1 == 0) && (local_208 == 0)) {
      *param_2 = local_1fc;
      *(undefined1 *)((int)param_2 + 5) = local_1f7;
      *(undefined1 *)(param_2 + 1) = local_1f8;
      uVar2 = 0;
    }
  }
  return uVar2;
}

