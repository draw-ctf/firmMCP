/* 
 * Function: hilist_data 
 * Address: 0x433e80 
 * Callers: 0x4358b8(hi_block_asp) 
 * Callees: 0x40cca0(httpd_get_parm), 0x40f5f4(httpd_cgi_ret), 0x413330(mem_malloc), 0x4135d0(mem_free), 0x433d44(jhl_data_giz) 
 */

void hilist_data(undefined4 param_1)

{
  undefined4 *puVar1;
  byte *pbVar2;
  byte *pbVar3;
  byte *pbVar4;
  byte *pbVar5;
  byte *pbVar6;
  undefined1 uVar7;
  int iVar8;
  char *pcVar9;
  undefined4 *puVar10;
  int iVar11;
  undefined4 uVar12;
  int iVar13;
  int iVar14;
  uint uVar15;
  undefined4 *puVar16;
  char *pcVar17;
  char local_c8 [4];
  char local_c4 [4];
  char local_c0 [4];
  char local_bc [4];
  char local_b8 [4];
  char local_b4 [4];
  char local_b0;
  undefined1 auStack_48 [24];
  int local_30;
  
  iVar8 = httpd_get_parm(param_1,"id");
  pcVar9 = (char *)mem_malloc(0x100000);
  local_30 = 0;
  if (pcVar9 != (char *)0x0) {
    puVar10 = (undefined4 *)mem_malloc(0x80000);
    if (puVar10 != (undefined4 *)0x0) {
      *puVar10 = 0xd;
      if ((iVar8 == 0) || (iVar11 = J_atoi(iVar8), iVar11 == 0)) {
        puVar10[3] = 1;
        puVar10[1] = 0x80000;
        iVar8 = jianhl_order_opt_fun(puVar10,0x80000);
      }
      else {
        uVar7 = J_atoi(iVar8);
        *(undefined1 *)(puVar10 + 4) = uVar7;
        puVar10[3] = 2;
        puVar10[1] = 0x80000;
        iVar8 = jianhl_order_opt_fun(puVar10,0x80000);
      }
      if (iVar8 != 0) {
        builtin_strncpy(pcVar9,"{\"err\":\"get_opt false\"}",0x18);
        mem_free(puVar10);
        httpd_cgi_ret(param_1,pcVar9,0x17,8);
        return;
      }
      puVar16 = puVar10 + 6;
      iVar8 = 1;
      pcVar9[1] = '\0';
      *pcVar9 = '[';
      pcVar17 = pcVar9 + 1;
      iVar11 = 0;
      if (0 < (int)puVar10[5]) {
        do {
          iVar11 = iVar11 + 1;
          if (0x100000 - iVar8 < 200) break;
          uVar15 = puVar16[6];
          local_30 = 1;
          uVar12 = MacToStr(auStack_48,puVar16 + 0xd);
          iVar13 = sprintf(pcVar17,
                           "{\"ip\":%u,\"mac\":\"%s\",\"ctm\":%lu,\"ct\":%lu,\"zup\":%llu,\"zdw\":%llu,\"up\":%lu,\"qup\":%lu,"
                           ,uVar15 >> 0x18 | uVar15 >> 8 & 0xff00 | (uVar15 & 0xff00) << 8 |
                            uVar15 << 0x18,uVar12,puVar16[1],puVar16[0x10],puVar16[0x2a],
                           puVar16[0x2b],puVar16[0x2e],puVar16[0x2f],puVar16[4],puVar16[4]);
          uVar12 = get_json_data(puVar16 + 0x32);
          puVar1 = puVar16 + 5;
          pbVar2 = (byte *)((int)puVar16 + 0x3b);
          pbVar3 = (byte *)((int)puVar16 + 0x3a);
          pbVar4 = (byte *)(puVar16 + 0x52);
          pbVar5 = (byte *)((int)puVar16 + 0x149);
          pbVar6 = (byte *)((int)puVar16 + 0x14a);
          puVar16 = puVar16 + 0xd0;
          iVar14 = sprintf(pcVar9 + iVar8 + iVar13,
                           "\"dw\":%lu,\"qdw\":%lu,\"n\":\"%s\",\"thd\":%d,\"block\":%d,\"thd_enable\":%d,\"t_init\":%d,\"rzgl\":%d,\"tas\":%d"
                           ,*puVar1,*puVar1,uVar12,(uint)*pbVar2,(uint)*pbVar3,0,(uint)*pbVar4,
                           (uint)*pbVar5,(uint)*pbVar6);
          iVar14 = iVar8 + iVar13 + iVar14;
          pcVar17 = pcVar9 + iVar14;
          pcVar17[1] = ',';
          iVar8 = iVar14 + 2;
          *pcVar17 = '}';
          pcVar17[2] = '\0';
          pcVar17 = pcVar9 + iVar8;
        } while (iVar11 < (int)puVar10[5]);
      }
      mem_free(puVar10);
      if (local_30 != 0) {
        iVar8 = iVar8 + -1;
      }
      pcVar9[iVar8] = ']';
      (pcVar9 + iVar8)[1] = '\0';
      jhl_data_giz(param_1,pcVar9,iVar8 + 1,0x100000);
      return;
    }
    mem_free(pcVar9);
  }
  local_c8[0] = '{';
  local_c8[1] = '\"';
  local_c8[2] = 'e';
  local_c8[3] = 'r';
  local_c4[0] = 'r';
  local_c4[1] = '\"';
  local_c4[2] = ':';
  local_c4[3] = '\"';
  local_bc[0] = 'm';
  local_bc[1] = 'a';
  local_bc[2] = 'l';
  local_bc[3] = 'l';
  local_b0 = '\0';
  local_c0[0] = 'm';
  local_c0[1] = 'e';
  local_c0[2] = 'm';
  local_c0[3] = '_';
  local_b8[0] = 'o';
  local_b8[1] = 'c';
  local_b8[2] = ' ';
  local_b8[3] = 'e';
  local_b4[0] = 'r';
  local_b4[1] = 'r';
  local_b4[2] = '\"';
  local_b4[3] = '}';
  httpd_cgi_ret(param_1,local_c8,0x18,4);
  return;
}

