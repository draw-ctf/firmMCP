/* 
 * Function: FUN_00443d78 
 * Address: 0x443d78 
 * Callers:  
 * Callees: 0x443c10(__ip_msg_alloc), 0x443c94(__jhl_msg_alloc), 0x443d14(__jhl_msg_free), 0x443d38(__ip_msg_find) 
 */

undefined4 FUN_00443d78(undefined4 param_1,char *param_2)

{
  undefined4 *puVar1;
  size_t __n;
  int *piVar2;
  undefined4 uVar3;
  int iVar4;
  
  puVar1 = (undefined4 *)__ip_msg_find();
  __n = strlen(param_2);
  piVar2 = (int *)__jhl_msg_alloc(__n);
  uVar3 = 0xffffffff;
  if (piVar2 != (int *)0x0) {
    if (puVar1 == (undefined4 *)0x0) {
      puVar1 = (undefined4 *)__ip_msg_alloc(param_1);
      if (puVar1 == (undefined4 *)0x0) {
        __jhl_msg_free(piVar2);
        return 0xffffffff;
      }
      *puVar1 = ip_msg_list;
      *(undefined4 **)(ip_msg_list + 4) = puVar1;
      ip_msg_list = (undefined *)puVar1;
      puVar1[1] = &ip_msg_list;
    }
    strncpy((char *)(piVar2 + 5),param_2,__n);
    *(undefined1 *)(piVar2 + 4) = 1;
    *(undefined1 *)((int)piVar2 + 0x11) = 0;
    iVar4 = puVar1[4];
    *(undefined1 *)(puVar1 + 3) = 0;
    *piVar2 = iVar4;
    *(int **)(iVar4 + 4) = piVar2;
    puVar1[4] = piVar2;
    piVar2[1] = (int)(puVar1 + 4);
    uVar3 = 0;
  }
  return uVar3;
}

