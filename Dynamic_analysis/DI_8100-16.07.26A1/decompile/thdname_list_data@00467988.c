/* 
 * Function: thdname_list_data 
 * Address: 0x467988 
 * Callers:  
 * Callees: 0x40cca0(httpd_get_parm), 0x40f5f4(httpd_cgi_ret), 0x413330(mem_malloc), 0x4135d0(mem_free), 0x433d44(jhl_data_giz) 
 */

void thdname_list_data(undefined4 param_1)

{
  bool bVar1;
  ushort uVar2;
  undefined1 uVar3;
  int iVar4;
  char *__s;
  undefined4 *puVar5;
  int iVar6;
  undefined4 uVar7;
  char *pcVar8;
  char cVar9;
  ushort *puVar10;
  ushort *puVar11;
  int iVar12;
  char local_1d8 [4];
  char local_1d4 [4];
  char local_1d0 [4];
  char local_1cc [4];
  char local_1c8 [4];
  char local_1c4 [4];
  char local_1c0;
  char local_158 [304];
  
  iVar4 = httpd_get_parm(param_1,"id");
  bVar1 = false;
  __s = (char *)mem_malloc(0x100000);
  if (__s != (char *)0x0) {
    puVar5 = (undefined4 *)mem_malloc(0x80000);
    if (puVar5 != (undefined4 *)0x0) {
      *puVar5 = 0x19;
      if ((iVar4 == 0) || (iVar6 = J_atoi(iVar4), iVar6 == 0)) {
        uVar7 = 8;
      }
      else {
        uVar3 = J_atoi(iVar4);
        *(undefined1 *)(puVar5 + 4) = uVar3;
        uVar7 = 9;
      }
      puVar5[3] = uVar7;
      puVar5[1] = 0x80000;
      iVar4 = jianhl_order_opt_fun(puVar5,0x80000);
      if (iVar4 != 0) {
        builtin_strncpy(__s,"{\"err\":\"get_opt false\"}",0x18);
        mem_free(puVar5);
        httpd_cgi_ret(param_1,__s,0x17,8);
        return;
      }
      pcVar8 = (char *)nvram_get("thd_group");
      if (pcVar8 == (char *)0x0) {
        pcVar8 = " ";
      }
      iVar4 = sprintf(__s,"{\"thdgid\":\"%s\",\"thd\":\"",pcVar8);
      puVar11 = (ushort *)(puVar5 + 4);
      iVar6 = thd_member_get_name(__s + iVar4,0x100000 - iVar4);
      iVar12 = iVar4 + iVar6 + 10;
      builtin_strncpy(__s + iVar4 + iVar6,"\",\"data\":[",0xb);
      iVar4 = 0;
      if (0 < (int)puVar5[2]) {
        do {
          puVar10 = puVar11 + 0x16;
          if (0x100000 - iVar12 < 100) {
            if (bVar1) {
              iVar12 = iVar12 + -1;
            }
            goto LAB_00467c24;
          }
          cVar9 = (char)puVar11[0x16];
          pcVar8 = local_158;
          while (cVar9 != '\0') {
            while ((cVar9 != '\\' && (cVar9 != '\''))) {
              *pcVar8 = cVar9;
              puVar10 = (ushort *)((int)puVar10 + 1);
              cVar9 = *(char *)puVar10;
              pcVar8 = pcVar8 + 1;
              if (cVar9 == '\0') goto LAB_00467b80;
            }
            *pcVar8 = '\\';
            uVar2 = *puVar10;
            puVar10 = (ushort *)((int)puVar10 + 1);
            pcVar8[1] = (char)uVar2;
            pcVar8 = pcVar8 + 2;
            cVar9 = *(char *)puVar10;
          }
LAB_00467b80:
          *pcVar8 = '\0';
          iVar4 = iVar4 + 1;
          bVar1 = true;
          iVar6 = sprintf(__s + iVar12,
                          "{\"n\":\"%s\",\"i\":%u,\"g\":%u,\"r\":%u,\"uz\":%u,\"dz\":%u,\"uzp\":%u,\"dzp\":%u,\"ux\":%u,\"us\":%u,\"dx\":%u,\"ds\":%u,\"ptr\":\"%lu\"},"
                          ,local_158,(uint)*puVar11,(uint)(byte)puVar11[1],(uint)puVar11[2],
                          *(undefined4 *)(puVar11 + 6),*(undefined4 *)(puVar11 + 0xe),
                          *(undefined4 *)(puVar11 + 4),*(undefined4 *)(puVar11 + 0xc),
                          *(undefined4 *)(puVar11 + 8),*(undefined4 *)(puVar11 + 10),
                          *(undefined4 *)(puVar11 + 0x10),*(undefined4 *)(puVar11 + 0x12),
                          *(undefined4 *)(puVar11 + 0x14));
          iVar12 = iVar12 + iVar6;
          puVar11 = (ushort *)((int)puVar11 + puVar11[3] + 0x2c);
        } while (iVar4 < (int)puVar5[2]);
        iVar12 = iVar12 + -1;
      }
LAB_00467c24:
      pcVar8 = __s + iVar12;
      *pcVar8 = ']';
      pcVar8[1] = '}';
      pcVar8[2] = '\0';
      mem_free(puVar5);
      jhl_data_giz(param_1,__s,iVar12 + 2,0x100000);
      return;
    }
    mem_free(__s);
  }
  local_1d8[0] = '{';
  local_1d8[1] = '\"';
  local_1d8[2] = 'e';
  local_1d8[3] = 'r';
  local_1d4[0] = 'r';
  local_1d4[1] = '\"';
  local_1d4[2] = ':';
  local_1d4[3] = '\"';
  local_1cc[0] = 'm';
  local_1cc[1] = 'a';
  local_1cc[2] = 'l';
  local_1cc[3] = 'l';
  local_1c0 = '\0';
  local_1d0[0] = 'm';
  local_1d0[1] = 'e';
  local_1d0[2] = 'm';
  local_1d0[3] = '_';
  local_1c8[0] = 'o';
  local_1c8[1] = 'c';
  local_1c8[2] = ' ';
  local_1c8[3] = 'e';
  local_1c4[0] = 'r';
  local_1c4[1] = 'r';
  local_1c4[2] = '\"';
  local_1c4[3] = '}';
  httpd_cgi_ret(param_1,local_1d8,0x18,4);
  return;
}

