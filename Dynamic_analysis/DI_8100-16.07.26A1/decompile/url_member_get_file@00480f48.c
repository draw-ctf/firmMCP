/* 
 * Function: url_member_get_file 
 * Address: 0x480f48 
 * Callers: 0x481140(url_member_txt) 
 * Callees: 0x413330(mem_malloc), 0x4135d0(mem_free) 
 */

int url_member_get_file(char *param_1,size_t param_2)

{
  char cVar1;
  char *pcVar2;
  undefined4 *puVar3;
  undefined4 *puVar4;
  int iVar5;
  int iVar6;
  undefined4 uVar7;
  int iVar8;
  undefined4 uVar9;
  char *pcVar10;
  undefined4 *puVar11;
  byte *pbVar12;
  
  puVar4 = (undefined4 *)mem_malloc(0x100000);
  iVar5 = 0;
  if (puVar4 != (undefined4 *)0x0) {
    *puVar4 = 0x18;
    puVar4[3] = 5;
    puVar4[1] = 0x100000;
    iVar6 = jianhl_order_opt_fun(puVar4,0x100000);
    iVar5 = 0;
    if (iVar6 == 0) {
      memset(param_1,0,param_2);
      uVar7 = jhl_nv_get_def("url_group");
      iVar5 = sprintf(param_1,"gids:%s\r\n",uVar7);
      pcVar2 = param_1 + iVar5;
      puVar3 = &DAT_0058b38c;
      do {
        puVar11 = puVar3;
        pcVar10 = pcVar2;
        uVar7 = puVar11[1];
        uVar9 = puVar11[2];
        *(undefined4 *)pcVar10 = *puVar11;
        *(undefined4 *)(pcVar10 + 4) = uVar7;
        uVar7 = puVar11[3];
        *(undefined4 *)(pcVar10 + 8) = uVar9;
        *(undefined4 *)(pcVar10 + 0xc) = uVar7;
        pcVar2 = pcVar10 + 0x10;
        puVar3 = puVar11 + 4;
      } while (puVar11 + 4 != (undefined4 *)&DAT_0058b3bc);
      cVar1 = *(char *)((int)puVar11 + 0x11);
      pcVar10[0x12] = *(char *)((int)puVar11 + 0x12);
      pcVar10[0x11] = cVar1;
      pcVar10[0x10] = '\r';
      iVar5 = iVar5 + 0x32;
      pbVar12 = (byte *)(puVar4 + 6);
      iVar6 = 0;
      if (0 < (int)puVar4[5]) {
        do {
          iVar8 = sprintf(param_1 + iVar5,"{n:%s,u:%s,g:%u}\r\n",pbVar12 + pbVar12[2] + 9,
                          pbVar12 + 8,(uint)*pbVar12);
          iVar5 = iVar5 + iVar8;
          iVar6 = iVar6 + 1;
          if ((int)(param_2 - 0x32) < iVar5) break;
          pbVar12 = pbVar12 + pbVar12[3] + 8;
        } while (iVar6 < (int)puVar4[5]);
      }
    }
    mem_free(puVar4);
  }
  return iVar5;
}

