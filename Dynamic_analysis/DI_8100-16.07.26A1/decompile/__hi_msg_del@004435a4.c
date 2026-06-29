/* 
 * Function: __hi_msg_del 
 * Address: 0x4435a4 
 * Callers: 0x443624(hi_msg_set) 
 * Callees: 0x44346c(__hi_msg_free), 0x443490(__hi_msg_find) 
 */

undefined4 __hi_msg_del(void)

{
  int *piVar1;
  int iVar2;
  int *piVar3;
  
  piVar1 = (int *)__hi_msg_find();
  if (piVar1 != (int *)0x0) {
    piVar3 = (int *)piVar1[1];
    iVar2 = *piVar1;
    *piVar3 = iVar2;
    *piVar1 = 0x100100;
    *(int **)(iVar2 + 4) = piVar3;
    piVar1[1] = (int)&DAT_00200200;
    __hi_msg_free(piVar1);
  }
  return 0;
}

