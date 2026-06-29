/* 
 * Function: mr_list_get 
 * Address: 0x465380 
 * Callers:  
 * Callees:  
 */

int mr_list_get(int param_1,int param_2,size_t param_3)

{
  int iVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  
  iVar5 = 0;
  iVar3 = param_1 + 8;
  iVar4 = 0;
  if (0 < *(int *)(param_1 + 4)) {
    do {
      iVar4 = iVar4 + 1;
      if ((int)param_3 < 100) {
        return iVar5;
      }
      iVar1 = snprintf((char *)(param_2 + iVar5),param_3,
                       "{\"wanid\":%d,\"status\":%d,\"jh_en\":%d,\"jh_val\":%lu,\"zc_en\":%d,\"host\":%lu,\"ct_num\":%lu,\"hi_val\":%lu,\"ct_val\":%lu,\"qos_val\":%lu,\"sp_up\":%lu,\"sp_dw\":%lu},"
                       ,(uint)*(byte *)(iVar3 + 2),(uint)*(byte *)(iVar3 + 3),
                       (uint)*(byte *)(iVar3 + 1),*(undefined4 *)(iVar3 + 8),
                       (uint)*(byte *)(iVar3 + 0x40),*(undefined4 *)(iVar3 + 0xc),
                       *(undefined4 *)(iVar3 + 0x10),*(undefined4 *)(iVar3 + 0x14),
                       *(undefined4 *)(iVar3 + 0x18),*(undefined4 *)(iVar3 + 0x1c),
                       *(undefined4 *)(iVar3 + 0x20),*(undefined4 *)(iVar3 + 0x24));
      iVar2 = param_3 - 1;
      if (iVar1 < (int)param_3) {
        iVar2 = iVar1;
      }
      param_3 = param_3 - iVar2;
      iVar5 = iVar5 + iVar2;
      iVar3 = iVar3 + 0xb0;
    } while (iVar4 < *(int *)(param_1 + 4));
  }
  return iVar5;
}

