/* 
 * Function: group_get 
 * Address: 0x44708c 
 * Callers: 0x4471bc(FUN_004471bc) 
 * Callees:  
 */

int group_get(char *param_1,size_t param_2)

{
  int iVar1;
  int iVar2;
  char *__s;
  undefined1 *puVar3;
  int iVar4;
  undefined4 local_2820;
  undefined4 local_281c;
  undefined4 local_2814;
  int local_280c;
  undefined1 auStack_2808 [10216];
  
  memset(&local_2820,0,0x2800);
  local_2820 = 0x10;
  local_2814 = 3;
  local_281c = 0x2800;
  iVar1 = jianhl_order_opt_fun(&local_2820,0x2800);
  iVar4 = 0;
  if (iVar1 == 0) {
    memset(param_1,0,param_2);
    puVar3 = auStack_2808;
    iVar1 = 0;
    if (0 < local_280c) {
      __s = param_1;
      do {
        iVar2 = sprintf(__s,"%d|%s<",(uint)(byte)puVar3[0x20],puVar3);
        iVar4 = iVar4 + iVar2;
        iVar1 = iVar1 + 1;
        puVar3 = puVar3 + 0x24;
        __s = param_1 + iVar4;
        if ((int)(param_2 - 0x32) < iVar4) {
          return iVar4;
        }
      } while (iVar1 < local_280c);
    }
  }
  return iVar4;
}

