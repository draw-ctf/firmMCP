/* 
 * Function: __ip_msg_del_all 
 * Address: 0x443ea8 
 * Callers: 0x443f3c(FUN_00443f3c) 
 * Callees: 0x443d14(__jhl_msg_free) 
 */

undefined4 __ip_msg_del_all(int param_1)

{
  undefined4 *puVar1;
  undefined4 *puVar2;
  undefined4 *puVar3;
  
  puVar1 = *(undefined4 **)(param_1 + 0x10);
  while ((undefined4 *)(param_1 + 0x10) != puVar1) {
    puVar2 = (undefined4 *)puVar1[1];
    puVar3 = (undefined4 *)*puVar1;
    *puVar2 = puVar3;
    puVar3[1] = puVar2;
    *puVar1 = 0x100100;
    puVar1[1] = &DAT_00200200;
    __jhl_msg_free(puVar1);
    puVar1 = puVar3;
  }
  return 0;
}

