/* 
 * Function: ddos_fy_black_list 
 * Address: 0x43aaac 
 * Callers: 0x43ac34(FUN_0043ac34) 
 * Callees: 0x413330(mem_malloc) 
 */

int ddos_fy_black_list(char *param_1,size_t param_2)

{
  byte *pbVar1;
  byte *pbVar2;
  byte *pbVar3;
  byte *pbVar4;
  byte *pbVar5;
  byte *pbVar6;
  undefined4 *puVar7;
  undefined4 *puVar8;
  undefined4 *__ptr;
  int iVar9;
  int iVar10;
  undefined4 *puVar11;
  int iVar12;
  char *__s;
  
  memset(param_1,0,param_2);
  iVar12 = 0;
  __ptr = (undefined4 *)mem_malloc(0x19000);
  if (__ptr != (undefined4 *)0x0) {
    *__ptr = 0xc;
    __ptr[3] = 2;
    __ptr[1] = 0x19000;
    iVar9 = jianhl_order_opt_fun(__ptr,0x19000);
    if (((iVar9 == 0) && (puVar11 = __ptr + 6, __ptr[2] == 0)) && (iVar9 = 0, 0 < (int)__ptr[5])) {
      __s = param_1;
      do {
        pbVar1 = (byte *)((int)puVar11 + 0x1a);
        pbVar2 = (byte *)(puVar11 + 6);
        pbVar3 = (byte *)((int)puVar11 + 0x19);
        pbVar4 = (byte *)((int)puVar11 + 0x1b);
        pbVar5 = (byte *)(puVar11 + 7);
        iVar9 = iVar9 + 1;
        pbVar6 = (byte *)((int)puVar11 + 0x1d);
        puVar7 = puVar11 + 1;
        puVar8 = puVar11 + 5;
        puVar11 = puVar11 + 8;
        iVar10 = sprintf(__s,"%02X:%02X:%02X:%02X:%02X:%02X|%d|%d<",(uint)*pbVar2,(uint)*pbVar3,
                         (uint)*pbVar1,(uint)*pbVar4,(uint)*pbVar5,(uint)*pbVar6,*puVar7,*puVar8);
        iVar12 = iVar12 + iVar10;
        __s = param_1 + iVar12;
        if ((int)(param_2 - 0x32) < iVar12) break;
      } while (iVar9 < (int)__ptr[5]);
    }
    free(__ptr);
  }
  return iVar12;
}

