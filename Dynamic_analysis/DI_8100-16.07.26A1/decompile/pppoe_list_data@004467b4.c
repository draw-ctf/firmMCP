/* 
 * Function: pppoe_list_data 
 * Address: 0x4467b4 
 * Callers: 0x446c48(pppoe_list_opt_asp) 
 * Callees: 0x40f5f4(httpd_cgi_ret), 0x413330(mem_malloc), 0x4135d0(mem_free), 0x433d44(jhl_data_giz) 
 */

void pppoe_list_data(undefined4 param_1)

{
  byte *pbVar1;
  byte *pbVar2;
  byte *pbVar3;
  byte *pbVar4;
  byte *pbVar5;
  byte *pbVar6;
  ushort *puVar7;
  undefined4 *puVar8;
  undefined4 *puVar9;
  undefined4 *puVar10;
  undefined4 *puVar11;
  undefined4 *puVar12;
  bool bVar13;
  char *pcVar14;
  undefined4 *__s;
  int iVar15;
  undefined4 uVar16;
  int iVar17;
  uint uVar18;
  undefined4 *puVar19;
  undefined4 *puVar20;
  int iVar21;
  char local_128 [4];
  char local_124 [4];
  char local_120 [4];
  char local_11c [4];
  char local_118 [4];
  char local_114 [4];
  char local_110;
  char local_a8 [128];
  
  pcVar14 = (char *)mem_malloc(0x100000);
  bVar13 = false;
  if (pcVar14 != (char *)0x0) {
    __s = (undefined4 *)mem_malloc(0x100000);
    if (__s != (undefined4 *)0x0) {
      memset(__s,0,0x100000);
      *__s = 9;
      __s[3] = 3;
      __s[1] = 0x100000;
      iVar15 = jianhl_order_opt_fun(__s,0x100000);
      puVar20 = __s + 4;
      if (iVar15 != 0) {
        builtin_strncpy(pcVar14,"{\"err\":\"get_opt false\"}",0x18);
        mem_free(__s);
        httpd_cgi_ret(param_1,pcVar14,0x17,8);
        return;
      }
      iVar15 = 1;
      pcVar14[1] = '\0';
      *pcVar14 = '[';
      iVar21 = 0;
      if (0 < (int)__s[2]) {
        do {
          if (0x100000 - iVar15 < 100) {
            if (!bVar13) goto LAB_0044689c;
            break;
          }
          uVar18 = (uint)*(ushort *)(puVar20 + 8);
          if (uVar18 == 0) {
LAB_00446a1c:
            if (uVar18 == 0) {
              local_a8[0] = ' ';
              local_a8[1] = '\0';
            }
            else {
              sprintf(local_a8,"%d",uVar18);
            }
          }
          else {
            if (*(ushort *)((int)puVar20 + 0x22) == 0) goto LAB_00446a1c;
            sprintf(local_a8,"%d.%d",uVar18,(uint)*(ushort *)((int)puVar20 + 0x22));
          }
          pbVar1 = (byte *)((int)puVar20 + 0x15);
          uVar18 = puVar20[1];
          pbVar2 = (byte *)(puVar20 + 5);
          pbVar3 = (byte *)((int)puVar20 + 0x16);
          pbVar4 = (byte *)((int)puVar20 + 0x17);
          pbVar5 = (byte *)(puVar20 + 6);
          pbVar6 = (byte *)((int)puVar20 + 0x19);
          puVar19 = puVar20 + 0xb;
          uVar16 = *puVar20;
          puVar7 = (ushort *)((int)puVar20 + 0x1a);
          puVar8 = puVar20 + 2;
          puVar9 = puVar20 + 4;
          iVar21 = iVar21 + 1;
          puVar10 = puVar20 + 3;
          bVar13 = true;
          puVar11 = puVar20 + 9;
          puVar12 = puVar20 + 10;
          puVar20 = puVar20 + 0x1b;
          iVar17 = sprintf(pcVar14 + iVar15,
                           "{\"i\":%u,\"m\":\"%02x:%02x:%02x:%02x:%02x:%02x\",\"t\":%u,\"n\":\"%s\",\"s\":%u,\"d\":%u,\"state\":%u,\"l\":%u,\"p\":\"%d/%d\"},"
                           ,uVar18 >> 0x18 | uVar18 >> 8 & 0xff00 | (uVar18 & 0xff00) << 8 |
                            uVar18 << 0x18,(uint)*pbVar2,(uint)*pbVar1,(uint)*pbVar3,(uint)*pbVar4,
                           (uint)*pbVar5,(uint)*pbVar6,uVar16,puVar19,(uint)*puVar7,*puVar8,*puVar9,
                           *puVar10,*puVar11,*puVar12);
          iVar15 = iVar15 + iVar17;
        } while (iVar21 < (int)__s[2]);
        iVar15 = iVar15 + -1;
      }
LAB_0044689c:
      pcVar14[iVar15] = ']';
      (pcVar14 + iVar15)[1] = '\0';
      mem_free(__s);
      jhl_data_giz(param_1,pcVar14,iVar15 + 1,0x100000);
      return;
    }
    mem_free(pcVar14);
  }
  local_128[0] = '{';
  local_128[1] = '\"';
  local_128[2] = 'e';
  local_128[3] = 'r';
  local_124[0] = 'r';
  local_124[1] = '\"';
  local_124[2] = ':';
  local_124[3] = '\"';
  local_11c[0] = 'm';
  local_11c[1] = 'a';
  local_11c[2] = 'l';
  local_11c[3] = 'l';
  local_110 = '\0';
  local_120[0] = 'm';
  local_120[1] = 'e';
  local_120[2] = 'm';
  local_120[3] = '_';
  local_118[0] = 'o';
  local_118[1] = 'c';
  local_118[2] = ' ';
  local_118[3] = 'e';
  local_114[0] = 'r';
  local_114[1] = 'r';
  local_114[2] = '\"';
  local_114[3] = '}';
  httpd_cgi_ret(param_1,local_128,0x18,4);
  return;
}

