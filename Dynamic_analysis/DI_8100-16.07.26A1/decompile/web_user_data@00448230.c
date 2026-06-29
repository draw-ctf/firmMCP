/* 
 * Function: web_user_data 
 * Address: 0x448230 
 * Callers: 0x448a1c(web_list_opt_asp) 
 * Callees: 0x40cca0(httpd_get_parm), 0x40f5f4(httpd_cgi_ret), 0x413330(mem_malloc), 0x4135d0(mem_free), 0x433d44(jhl_data_giz) 
 */

void web_user_data(undefined4 param_1)

{
  byte *pbVar1;
  byte *pbVar2;
  byte *pbVar3;
  byte *pbVar4;
  byte *pbVar5;
  byte *pbVar6;
  undefined4 *puVar7;
  undefined4 *puVar8;
  undefined4 *puVar9;
  undefined4 *puVar10;
  bool bVar11;
  int iVar12;
  char *pcVar13;
  undefined4 *puVar14;
  undefined4 uVar15;
  int iVar16;
  char *__src;
  uint uVar17;
  undefined4 *puVar18;
  int iVar19;
  char local_1a8 [4];
  char local_1a4 [4];
  char local_1a0 [4];
  char local_19c [4];
  char local_198 [4];
  char local_194 [4];
  char local_190;
  char acStack_128 [128];
  undefined2 local_a8 [64];
  
  iVar12 = httpd_get_parm(param_1,"id");
  bVar11 = false;
  pcVar13 = (char *)mem_malloc(0x100000);
  if (pcVar13 != (char *)0x0) {
    puVar14 = (undefined4 *)mem_malloc(0x100000);
    if (puVar14 != (undefined4 *)0x0) {
      *puVar14 = 0x10;
      if ((iVar12 == 0) || (iVar12 = J_atoi(iVar12), iVar12 != 2)) {
        puVar14[3] = 0xb;
        puVar14[1] = 0x100000;
        iVar12 = jianhl_order_opt_fun(puVar14,0x100000);
      }
      else {
        puVar14[3] = 0x27;
        puVar14[1] = 0x100000;
        iVar12 = jianhl_order_opt_fun(puVar14,0x100000);
      }
      if (iVar12 != 0) {
        builtin_strncpy(pcVar13,"{\"err\":\"get_opt false\"}",0x18);
        mem_free(puVar14);
        httpd_cgi_ret(param_1,pcVar13,0x17,8);
        return;
      }
      puVar18 = puVar14 + 4;
      iVar12 = 1;
      pcVar13[1] = '\0';
      *pcVar13 = '[';
      iVar19 = 0;
      if (0 < (int)puVar14[2]) {
        do {
          if (0x100000 - iVar12 < 100) {
            if (!bVar11) goto LAB_0044861c;
            break;
          }
          __src = (char *)get_json_data(puVar18 + 9);
          strcpy(acStack_128,__src);
          uVar17 = (uint)*(ushort *)(puVar18 + 6);
          if (uVar17 == 0) {
LAB_00448460:
            if (uVar17 == 0) {
              local_a8[0] = 0x20;
            }
            else {
              sprintf((char *)local_a8,"%d",uVar17);
            }
          }
          else {
            if (*(ushort *)((int)puVar18 + 0x1a) == 0) goto LAB_00448460;
            sprintf((char *)local_a8,"%d.%d",uVar17,(uint)*(ushort *)((int)puVar18 + 0x1a));
          }
          pbVar1 = (byte *)((int)puVar18 + 0x11);
          uVar17 = puVar18[1];
          pbVar2 = (byte *)(puVar18 + 4);
          pbVar3 = (byte *)((int)puVar18 + 0x12);
          pbVar4 = (byte *)((int)puVar18 + 0x13);
          pbVar5 = (byte *)(puVar18 + 5);
          pbVar6 = (byte *)((int)puVar18 + 0x15);
          uVar15 = *puVar18;
          puVar7 = puVar18 + 2;
          puVar8 = puVar18 + 3;
          puVar9 = puVar18 + 7;
          iVar19 = iVar19 + 1;
          bVar11 = true;
          puVar10 = puVar18 + 8;
          puVar18 = puVar18 + 0x19;
          iVar16 = sprintf(pcVar13 + iVar12,
                           "{\"i\":%u,\"m\":\"%02x:%02x:%02x:%02x:%02x:%02x\",\"t\":%u,\"n\":\"%s\",\"d\":%u,\"state\":%u,\"p\":\"%d/%d\"},"
                           ,uVar17 >> 0x18 | uVar17 >> 8 & 0xff00 | (uVar17 & 0xff00) << 8 |
                            uVar17 << 0x18,(uint)*pbVar2,(uint)*pbVar1,(uint)*pbVar3,(uint)*pbVar4,
                           (uint)*pbVar5,(uint)*pbVar6,uVar15,acStack_128,*puVar7,*puVar8,*puVar9,
                           *puVar10);
          iVar12 = iVar12 + iVar16;
        } while (iVar19 < (int)puVar14[2]);
        iVar12 = iVar12 + -1;
      }
LAB_0044861c:
      pcVar13[iVar12] = ']';
      (pcVar13 + iVar12)[1] = '\0';
      mem_free(puVar14);
      jhl_data_giz(param_1,pcVar13,iVar12 + 1,0x100000);
      return;
    }
    mem_free(pcVar13);
  }
  local_1a8[0] = '{';
  local_1a8[1] = '\"';
  local_1a8[2] = 'e';
  local_1a8[3] = 'r';
  local_1a4[0] = 'r';
  local_1a4[1] = '\"';
  local_1a4[2] = ':';
  local_1a4[3] = '\"';
  local_19c[0] = 'm';
  local_19c[1] = 'a';
  local_19c[2] = 'l';
  local_19c[3] = 'l';
  local_190 = '\0';
  local_1a0[0] = 'm';
  local_1a0[1] = 'e';
  local_1a0[2] = 'm';
  local_1a0[3] = '_';
  local_198[0] = 'o';
  local_198[1] = 'c';
  local_198[2] = ' ';
  local_198[3] = 'e';
  local_194[0] = 'r';
  local_194[1] = 'r';
  local_194[2] = '\"';
  local_194[3] = '}';
  httpd_cgi_ret(param_1,local_1a8,0x18,4);
  return;
}

