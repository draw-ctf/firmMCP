/* 
 * Function: pppoe_client_send_msg 
 * Address: 0x456e30 
 * Callers:  
 * Callees:  
 */

undefined4 pppoe_client_send_msg(int param_1,char *param_2,char *param_3,int param_4)

{
  int iVar1;
  undefined4 uVar2;
  undefined4 uStack_19020;
  int iStack_1901c;
  undefined4 uStack_19018;
  undefined4 uStack_19014;
  undefined2 uStack_19010;
  undefined2 uStack_1900e;
  char acStack_1900c [64];
  size_t sStack_18fcc;
  char acStack_18fc8 [102312];
  
  memset(&uStack_19020,0,0x19000);
  uStack_19020 = 0x2a;
  uStack_19014 = 3;
  iStack_1901c = 0x58;
  uStack_19010 = (undefined2)param_1;
  if (param_1 == 2) {
    uStack_1900e = 1;
    if (param_4 != 0) {
      uStack_1900e = J_atoi(param_4);
    }
    strncpy(acStack_1900c,param_2,0x3f);
  }
  sStack_18fcc = strlen(param_3);
  if (0x18ed4 < (int)sStack_18fcc) {
    sStack_18fcc = 0x18ed4;
  }
  strncpy(acStack_18fc8,param_3,sStack_18fcc);
  iStack_1901c = iStack_1901c + sStack_18fcc;
  iVar1 = jianhl_order_opt_fun(&uStack_19020);
  uVar2 = 0xffffffff;
  if (iVar1 == 0) {
    uVar2 = uStack_19018;
  }
  return uVar2;
}

