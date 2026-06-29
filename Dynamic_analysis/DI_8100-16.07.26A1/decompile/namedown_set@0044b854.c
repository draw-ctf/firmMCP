/* 
 * Function: namedown_set 
 * Address: 0x44b854 
 * Callers: 0x44f308(usernamedown_asp) 
 * Callees:  
 */

undefined4 namedown_set(char *param_1)

{
  int iVar1;
  undefined4 uVar2;
  undefined4 local_d8;
  undefined4 local_d4;
  undefined4 local_d0;
  undefined4 local_cc;
  char acStack_c8 [184];
  
  memset(&local_d8,0,200);
  local_d8 = 0x10;
  local_cc = 0x14;
  local_d4 = 0x58;
  strncpy(acStack_c8,param_1,0x40);
  iVar1 = jianhl_order_opt_fun(&local_d8,local_d4);
  uVar2 = 0xffffffff;
  if (iVar1 == 0) {
    uVar2 = local_d0;
  }
  return uVar2;
}

