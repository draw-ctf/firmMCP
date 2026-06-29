/* 
 * Function: user_get_state 
 * Address: 0x448c34 
 * Callers: 0x449070(user_data) 
 * Callees: 0x413330(mem_malloc), 0x4135d0(mem_free) 
 */

int user_get_state(char *param_1,size_t param_2)

{
  undefined4 *puVar1;
  int iVar2;
  char *pcVar3;
  uint uVar4;
  undefined4 uVar5;
  undefined4 uVar6;
  undefined4 uVar7;
  undefined4 uVar8;
  undefined *puVar9;
  int iVar10;
  undefined4 uVar11;
  undefined4 uVar12;
  uint uVar13;
  undefined4 uVar14;
  uint uVar15;
  uint uVar16;
  undefined4 *puVar17;
  int iVar18;
  char *__s;
  undefined4 local_690;
  undefined4 local_68c;
  undefined4 local_688;
  undefined4 local_684;
  undefined4 local_680;
  undefined4 local_67c;
  undefined4 local_678;
  undefined4 local_674;
  undefined4 local_670;
  undefined4 local_66c;
  undefined4 local_668;
  undefined4 local_664;
  undefined4 local_660;
  undefined4 local_65c;
  undefined4 local_658;
  undefined4 local_654;
  undefined4 local_650;
  undefined4 local_64c;
  undefined4 local_648;
  undefined4 local_644;
  undefined4 local_640;
  undefined4 local_63c;
  undefined4 local_638;
  undefined4 local_634;
  char acStack_630 [512];
  char acStack_430 [512];
  char acStack_230 [512];
  int local_30;
  
  local_690 = 0;
  local_68c = 0;
  local_688 = 0;
  local_684 = 0;
  local_680 = 0;
  local_67c = 0;
  local_678 = 0;
  local_674 = 0;
  local_670 = 0;
  local_66c = 0;
  local_668 = 0;
  local_664 = 0;
  local_660 = 0;
  local_65c = 0;
  local_658 = 0;
  local_654 = 0;
  local_650 = 0;
  local_64c = 0;
  local_648 = 0;
  local_644 = 0;
  local_640 = 0;
  local_63c = 0;
  local_638 = 0;
  local_634 = 0;
  memset(acStack_630,0,0x200);
  memset(acStack_430,0,0x200);
  memset(acStack_230,0,0x200);
  iVar18 = 0;
  puVar1 = (undefined4 *)mem_malloc(0x100000);
  if (puVar1 != (undefined4 *)0x0) {
    *puVar1 = 0x10;
    puVar1[3] = 10;
    puVar1[1] = 0x100000;
    iVar2 = jianhl_order_opt_fun(puVar1,0x100000);
    if (iVar2 == 0) {
      memset(param_1,0,param_2);
      puVar17 = puVar1 + 6;
      iVar2 = 0;
      if (0 < (int)puVar1[5]) {
        local_30 = param_2 - 0x32;
        __s = param_1;
        do {
          if (((*(ushort *)(puVar17 + 0x48) & 1) == 0) &&
             ((*(ushort *)(puVar17 + 0x48) >> 5 & 1) == 0)) {
            local_690 = CONCAT22(local_690._2_2_,0x20);
            local_670 = CONCAT22(local_670._2_2_,0x20);
          }
          else {
            IpToStr(&local_690,puVar17[0x20]);
            IpToStr(&local_670,puVar17[0x21]);
          }
          pcVar3 = (char *)get_json_data(puVar17);
          strcpy(acStack_630,pcVar3);
          pcVar3 = (char *)get_json_data(puVar17 + 0x10);
          strcpy(acStack_430,pcVar3);
          pcVar3 = (char *)get_json_data(puVar17 + 0x26);
          strcpy(acStack_230,pcVar3);
          uVar16 = (uint)*(ushort *)(puVar17 + 0x48);
          if ((*(ushort *)(puVar17 + 0x48) >> 1 & 1) == 0) {
            pcVar3 = " ";
            uVar4 = (uint)*(byte *)((int)puVar17 + 0x8e);
            if (uVar4 == 1) {
              uVar4 = 0;
            }
            uVar11 = puVar17[0x24];
            uVar5 = puVar17[0x5d];
            uVar12 = puVar17[0x5e];
            uVar6 = puVar17[0x5b];
            uVar13 = (uint)*(byte *)((int)puVar17 + 0x16b);
            uVar7 = puVar17[0x25];
            uVar14 = puVar17[0x46];
            uVar8 = puVar17[0x47];
            if (*(char *)((int)puVar17 + 0x8f) == '\x01') goto LAB_00449064;
LAB_00448ee0:
            puVar9 = &DAT_005835d4;
          }
          else {
            pcVar3 = (char *)MacToStr(&local_650,puVar17 + 0x22);
            uVar16 = (uint)*(ushort *)(puVar17 + 0x48);
            uVar4 = (uint)*(byte *)((int)puVar17 + 0x8e);
            if (uVar4 == 1) {
              uVar4 = 0;
            }
            uVar11 = puVar17[0x24];
            uVar5 = puVar17[0x5d];
            uVar12 = puVar17[0x5e];
            uVar6 = puVar17[0x5b];
            uVar13 = (uint)*(byte *)((int)puVar17 + 0x16b);
            uVar7 = puVar17[0x25];
            uVar14 = puVar17[0x46];
            uVar8 = puVar17[0x47];
            if (*(char *)((int)puVar17 + 0x8f) != '\x01') goto LAB_00448ee0;
LAB_00449064:
            puVar9 = &DAT_00584f88;
          }
          uVar15 = 0;
          if ((*(ushort *)(puVar17 + 0x48) >> 0xd & 1) != 0) {
            uVar15 = (uint)*(ushort *)(puVar17 + 0x49);
          }
          iVar10 = sprintf(__s,"%u|%s|%s|%s-%s|%s|%u|%u|%s|%u|%u|%u|%d|%d|%d|%d|%s|%d|%d|%d<",uVar16
                           ,acStack_630,acStack_430,&local_690,&local_670,pcVar3,uVar4,uVar11,
                           acStack_230,uVar5,uVar12,uVar6,uVar13,uVar7,uVar14,uVar8,puVar9,
                           (uint)*(byte *)((int)puVar17 + 0x122),uVar15,
                           (uint)*(ushort *)((int)puVar17 + 0x126));
          iVar18 = iVar18 + iVar10;
          __s = param_1 + iVar18;
          if (local_30 < iVar18) break;
          iVar2 = iVar2 + 1;
          puVar17 = puVar17 + 0x5f;
        } while (iVar2 < (int)puVar1[5]);
      }
    }
  }
  mem_free(puVar1);
  return iVar18;
}

