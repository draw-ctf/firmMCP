/* 
 * Function: thd_member_get_by_gid 
 * Address: 0x4517f0 
 * Callers: 0x451a08(thdgid_list_data) 
 * Callees: 0x413330(mem_malloc), 0x4135d0(mem_free) 
 */

int thd_member_get_by_gid(char *param_1,size_t param_2,uint param_3)

{
  undefined4 *puVar1;
  int iVar2;
  undefined4 uVar3;
  int iVar4;
  byte *pbVar5;
  byte *pbVar6;
  char *pcVar7;
  int iVar8;
  int iVar9;
  
  puVar1 = (undefined4 *)mem_malloc(0x100000);
  iVar8 = 0;
  if (puVar1 != (undefined4 *)0x0) {
    *puVar1 = 0x19;
    puVar1[3] = 6;
    puVar1[1] = 0x100000;
    iVar2 = jianhl_order_opt_fun(puVar1,0x100000);
    if (iVar2 == 0) {
      memset(param_1,0,param_2);
      iVar2 = puVar1[2];
      pbVar6 = (byte *)(puVar1 + 4);
      iVar9 = 0;
      if (0 < iVar2) {
        pcVar7 = param_1;
        do {
          while( true ) {
            if ((int)(param_2 - 500) < iVar8) goto LAB_004519c4;
            if (*pbVar6 != param_3) break;
            pbVar5 = pbVar6 + 0x38;
            uVar3 = get_json_data(pbVar6 + 4);
            iVar2 = sprintf(pcVar7,"%d|%s|",(uint)*(ushort *)(pbVar6 + 2),uVar3);
            iVar8 = iVar8 + iVar2;
            pcVar7 = param_1 + iVar8;
            iVar2 = 0;
            if (*(short *)(pbVar6 + 0x36) != 0) {
              do {
                iVar2 = iVar2 + 1;
                uVar3 = get_json_data(pbVar5 + 4);
                iVar4 = sprintf(pcVar7,"%u,%s;",(uint)*pbVar5,uVar3);
                iVar8 = iVar8 + iVar4;
                pbVar5 = pbVar5 + *(ushort *)(pbVar5 + 2) + 4;
                pcVar7 = param_1 + iVar8;
              } while (iVar2 < (int)(uint)*(ushort *)(pbVar6 + 0x36));
            }
            iVar9 = iVar9 + 1;
            iVar8 = iVar8 + 1;
            *pcVar7 = '<';
            pcVar7[1] = '\0';
            iVar2 = puVar1[2];
            pcVar7 = param_1 + iVar8;
            pbVar6 = pbVar6 + *(ushort *)(pbVar6 + 0x34) + 0x38;
            if (iVar2 <= iVar9) goto LAB_004519c4;
          }
          iVar9 = iVar9 + 1;
          pbVar6 = pbVar6 + *(ushort *)(pbVar6 + 0x34) + 0x38;
        } while (iVar9 < iVar2);
      }
    }
LAB_004519c4:
    mem_free(puVar1);
  }
  return iVar8;
}

