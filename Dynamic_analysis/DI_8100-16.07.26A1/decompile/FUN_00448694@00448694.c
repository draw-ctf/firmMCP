/* 
 * Function: FUN_00448694 
 * Address: 0x448694 
 * Callers:  
 * Callees: 0x40f5f4(httpd_cgi_ret), 0x413330(mem_malloc), 0x4135d0(mem_free), 0x433d44(jhl_data_giz) 
 */

void FUN_00448694(undefined4 param_1)

{
  byte *pbVar1;
  undefined4 *puVar2;
  byte *pbVar3;
  byte *pbVar4;
  byte *pbVar5;
  byte *pbVar6;
  byte *pbVar7;
  undefined4 *puVar8;
  undefined4 *puVar9;
  undefined4 *puVar10;
  undefined4 *puVar11;
  byte *pbVar12;
  bool bVar13;
  char *pcVar14;
  undefined4 *puVar15;
  int iVar16;
  char *__src;
  undefined4 uVar17;
  int iVar18;
  undefined4 *puVar19;
  int iVar20;
  undefined1 auStack_148 [32];
  char local_128 [4];
  char local_124 [4];
  char local_120 [4];
  char local_11c [4];
  char local_118 [4];
  char local_114 [4];
  char local_110;
  char acStack_a8 [128];
  
  pcVar14 = (char *)mem_malloc(0x100000);
  bVar13 = false;
  if (pcVar14 != (char *)0x0) {
    puVar15 = (undefined4 *)mem_malloc(0x100000);
    if (puVar15 != (undefined4 *)0x0) {
      *puVar15 = 0x10;
      puVar15[3] = 0x2c;
      puVar15[1] = 0x100000;
      iVar16 = jianhl_order_opt_fun(puVar15,0x100000);
      puVar19 = puVar15 + 4;
      if (iVar16 != 0) {
        builtin_strncpy(pcVar14,"{\"err\":\"get_opt false\"}",0x18);
        mem_free(puVar15);
        httpd_cgi_ret(param_1,pcVar14,0x17,8);
        return;
      }
      iVar16 = 1;
      pcVar14[1] = '\0';
      *pcVar14 = '[';
      iVar20 = 0;
      if (0 < (int)puVar15[2]) {
        do {
          iVar20 = iVar20 + 1;
          if (0x100000 - iVar16 < 100) {
            if (bVar13) {
              iVar16 = iVar16 + -1;
            }
            goto LAB_0044884c;
          }
          bVar13 = true;
          __src = (char *)get_json_data(puVar19);
          strcpy(acStack_a8,__src);
          uVar17 = IpToStr(auStack_148,puVar19[0x16]);
          pbVar1 = (byte *)(puVar19 + 0x17);
          puVar2 = puVar19 + 0x10;
          pbVar3 = (byte *)((int)puVar19 + 0x5d);
          pbVar4 = (byte *)((int)puVar19 + 0x5e);
          pbVar5 = (byte *)((int)puVar19 + 0x5f);
          pbVar6 = (byte *)(puVar19 + 0x18);
          pbVar7 = (byte *)((int)puVar19 + 0x61);
          puVar8 = puVar19 + 0x14;
          puVar9 = puVar19 + 0x15;
          puVar10 = puVar19 + 0x12;
          puVar11 = puVar19 + 0x13;
          pbVar12 = (byte *)((int)puVar19 + 0x62);
          puVar19 = puVar19 + 0x19;
          iVar18 = sprintf(pcVar14 + iVar16,
                           "{\"userid\":\"%u\",\"ip\":%s,\"mac\":\"%02x:%02x:%02x:%02x:%02x:%02x\",\"name\":\"%s\",\"speed\":\"%u/%u\",\"total\":\"%u/%u\",\"type\":\"%d\"},"
                           ,*puVar2,uVar17,(uint)*pbVar1,(uint)*pbVar3,(uint)*pbVar4,(uint)*pbVar5,
                           (uint)*pbVar6,(uint)*pbVar7,acStack_a8,*puVar8,*puVar9,*puVar10,*puVar11,
                           (uint)*pbVar12);
          iVar16 = iVar16 + iVar18;
        } while (iVar20 < (int)puVar15[2]);
        iVar16 = iVar16 + -1;
      }
LAB_0044884c:
      pcVar14[iVar16] = ']';
      (pcVar14 + iVar16)[1] = '\0';
      mem_free(puVar15);
      jhl_data_giz(param_1,pcVar14,iVar16 + 1,0x100000);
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

