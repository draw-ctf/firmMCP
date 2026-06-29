/* 
 * Function: arp_st_getfile 
 * Address: 0x43ebd0 
 * Callers: 0x43eea8(arpsts_txt), 0x440a60(saveparm_usb_asp) 
 * Callees: 0x413330(mem_malloc), 0x4135d0(mem_free) 
 */

int arp_st_getfile(undefined4 *param_1,size_t param_2)

{
  char *pcVar1;
  undefined1 uVar2;
  undefined1 uVar3;
  undefined1 uVar4;
  undefined4 *puVar5;
  undefined4 *puVar6;
  undefined4 *puVar7;
  int iVar8;
  int iVar9;
  undefined4 uVar10;
  undefined4 uVar11;
  undefined4 *puVar12;
  undefined4 *puVar13;
  char *pcVar14;
  char *__s;
  undefined4 *puVar15;
  int iVar16;
  undefined1 auStack_78 [32];
  undefined1 auStack_58 [32];
  undefined4 *local_38;
  undefined4 local_34;
  char local_30 [8];
  
  puVar7 = (undefined4 *)mem_malloc(0x100000);
  iVar16 = 0;
  if (puVar7 != (undefined4 *)0x0) {
    *puVar7 = 3;
    puVar7[1] = 0x100000;
    local_38 = puVar7 + 4;
    puVar7[3] = 7;
    iVar8 = jianhl_order_opt_fun(puVar7,0x100000);
    puVar15 = puVar7 + 6;
    if (iVar8 == 0) {
      memset(param_1,0,param_2);
      puVar5 = &DAT_00583f34;
      puVar6 = param_1;
      do {
        puVar13 = puVar6;
        puVar12 = puVar5;
        uVar10 = puVar12[1];
        uVar11 = puVar12[2];
        *puVar13 = *puVar12;
        puVar13[1] = uVar10;
        uVar10 = puVar12[3];
        puVar13[2] = uVar11;
        puVar13[3] = uVar10;
        puVar5 = puVar12 + 4;
        puVar6 = puVar13 + 4;
      } while (puVar12 + 4 != (undefined4 *)&UNK_00583f74);
      uVar10 = puVar12[5];
      uVar11 = puVar12[6];
      puVar13[4] = 0xd0e0c03a;
      uVar2 = *(undefined1 *)((int)puVar12 + 0x1e);
      uVar3 = *(undefined1 *)(puVar12 + 7);
      uVar4 = *(undefined1 *)((int)puVar12 + 0x1d);
      puVar13[5] = uVar10;
      puVar13[6] = uVar11;
      *(undefined1 *)((int)puVar13 + 0x1e) = uVar2;
      *(undefined1 *)(puVar13 + 7) = uVar3;
      *(undefined1 *)((int)puVar13 + 0x1d) = uVar4;
      iVar16 = 0x4e;
      pcVar14 = (char *)((int)param_1 + 0x4e);
      iVar8 = 0;
      if (0 < (int)local_38[1]) {
        local_34 = 0x6f3a742c;
        local_30[0] = '}';
        local_30[1] = '\r';
        local_30[2] = '\n';
        local_30[3] = '\0';
        do {
          uVar10 = IpToStr(auStack_78,*puVar15);
          iVar8 = iVar8 + 1;
          uVar11 = MacToStr(auStack_58,puVar15 + 3);
          iVar9 = sprintf(pcVar14,"{I:%s,M:%s,d:%s",uVar10,uVar11,puVar15 + 7);
          iVar16 = iVar16 + iVar9;
          pcVar14 = (char *)(puVar15 + 0xd);
          __s = (char *)((int)param_1 + iVar16);
          if (puVar15[6] == 4) {
            iVar16 = iVar16 + 7;
            *(undefined4 *)__s = local_34;
            __s[4] = 'n';
            __s[5] = 'l';
            __s[6] = 'y';
            __s[7] = '\0';
            __s = (char *)((int)param_1 + iVar16);
          }
          pcVar1 = (char *)(puVar15 + 0xd);
          puVar15 = puVar15 + 0x18;
          if ((*pcVar1 != '\0') && (iVar9 = strcmp(pcVar14,"undefine"), iVar9 != 0)) {
            iVar9 = sprintf(__s,",n:%s",pcVar14);
            iVar16 = iVar16 + iVar9;
            __s = (char *)((int)param_1 + iVar16);
          }
          iVar16 = iVar16 + 3;
          *(undefined4 *)__s = local_30._0_4_;
          pcVar14 = (char *)((int)param_1 + iVar16);
        } while ((iVar16 <= (int)(param_2 - 0x96)) && (iVar8 < (int)local_38[1]));
      }
    }
    mem_free(puVar7);
  }
  return iVar16;
}

