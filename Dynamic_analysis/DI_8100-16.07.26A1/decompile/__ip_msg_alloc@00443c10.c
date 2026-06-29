/* 
 * Function: __ip_msg_alloc 
 * Address: 0x443c10 
 * Callers: 0x443d78(FUN_00443d78) 
 * Callees: 0x413330(mem_malloc) 
 */

void __ip_msg_alloc(undefined4 param_1)

{
  int iVar1;
  
  iVar1 = mem_malloc(0x18);
  if (iVar1 != 0) {
    *(int *)(iVar1 + 0x14) = iVar1 + 0x10;
    *(int *)(iVar1 + 0x10) = iVar1 + 0x10;
    *(undefined4 *)(iVar1 + 8) = param_1;
    *(int *)iVar1 = iVar1;
    *(int *)(iVar1 + 4) = iVar1;
  }
  return;
}

