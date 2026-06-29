/* 
 * Function: nthdlist_data 
 * Address: 0x466fb4 
 * Callers:  
 * Callees: 0x40cca0(httpd_get_parm), 0x40f5f4(httpd_cgi_ret), 0x413330(mem_malloc), 0x4135d0(mem_free), 0x433d44(jhl_data_giz) 
 */

void nthdlist_data(undefined4 param_1)

{
  bool bVar1;
  int iVar2;
  undefined4 uVar3;
  char *__s;
  undefined4 *puVar4;
  char *pcVar5;
  int iVar6;
  char cVar7;
  uint uVar8;
  char *pcVar9;
  undefined4 *puVar10;
  int iVar11;
  char local_1d8 [12];
  char local_1cc [4];
  undefined3 local_1c8;
  char cStack_1c5;
  char local_1c4 [4];
  char local_1c0;
  char local_158 [304];
  
  iVar2 = httpd_get_parm(param_1,&DAT_005833fc);
  bVar1 = false;
  if (iVar2 == 0) {
    local_1d8[8] = 'p';
    local_1d8[9] = 'a';
    local_1d8[10] = 'r';
    local_1d8[0xb] = 'm';
    local_1cc[0] = ' ';
    local_1cc[1] = 'e';
    local_1cc[2] = 'r';
    local_1cc[3] = 'r';
    uVar3 = 0x12;
    local_1c8 = 0x7d22;
  }
  else {
    uVar3 = J_atoi(iVar2);
    __s = (char *)mem_malloc(0x100000);
    if (__s != (char *)0x0) {
      puVar4 = (undefined4 *)mem_malloc(0x80000);
      if (puVar4 != (undefined4 *)0x0) {
        puVar10 = puVar4 + 4;
        *puVar4 = 0x19;
        puVar4[3] = 7;
        puVar4[1] = 0x80000;
        puVar4[0xe] = uVar3;
        iVar2 = jianhl_order_opt_fun(puVar4,0x80000);
        if (iVar2 != 0) {
          builtin_strncpy(__s,"{\"err\":\"get_opt false\"}",0x18);
          mem_free(puVar4);
          httpd_cgi_ret(param_1,__s,0x17,8);
          return;
        }
        pcVar5 = (char *)nvram_get("thd_group");
        if (pcVar5 == (char *)0x0) {
          pcVar5 = " ";
        }
        iVar2 = sprintf(__s,"{\"thdgid\":\"%s\",\"thd\":\"",pcVar5);
        iVar11 = 0;
        iVar6 = thd_member_get_name(__s + iVar2,0x100000 - iVar2);
        builtin_strncpy(__s + iVar2 + iVar6,"\",\"data\":[",0xb);
        iVar2 = iVar2 + iVar6 + 10;
        if (0 < (int)puVar4[2]) {
          do {
            pcVar5 = (char *)(puVar10 + 0x10);
            if (0x100000 - iVar2 < 100) {
              if (bVar1) {
                iVar2 = iVar2 + -1;
              }
              goto LAB_00467294;
            }
            cVar7 = *(char *)(puVar10 + 0x10);
            pcVar9 = local_158;
            while (cVar7 != '\0') {
              while ((cVar7 != '\\' && (cVar7 != '\''))) {
                *pcVar9 = cVar7;
                pcVar5 = pcVar5 + 1;
                cVar7 = *pcVar5;
                pcVar9 = pcVar9 + 1;
                if (cVar7 == '\0') goto LAB_004671a4;
              }
              *pcVar9 = '\\';
              cVar7 = *pcVar5;
              pcVar5 = pcVar5 + 1;
              pcVar9[1] = cVar7;
              pcVar9 = pcVar9 + 2;
              cVar7 = *pcVar5;
            }
LAB_004671a4:
            *pcVar9 = '\0';
            uVar8 = puVar10[4];
            iVar11 = iVar11 + 1;
            bVar1 = true;
            iVar6 = sprintf(__s + iVar2,
                            "{\"ip\":%u,\"n\":\"%s\",\"i\":%u,\"g\":%d,\"t\":%u,\"p\":%u,\"d\":%u,\"c\":%u,\"uz\":%u,\"dz\":%u,\"uzp\":%u,\"dzp\":%u,\"ux\":%u,\"us\":%u,\"dx\":%u,\"ds\":%u,\"utm\":%u,\"fl\":%d},"
                            ,uVar8 >> 0x18 | uVar8 >> 8 & 0xff00 | (uVar8 & 0xff00) << 8 |
                             uVar8 << 0x18,local_158,(uint)*(ushort *)(puVar10 + 5),
                            (uint)*(byte *)((int)puVar10 + 0x16),*puVar10,puVar10[6],
                            (uint)*(ushort *)(puVar10 + 3),puVar10[7],puVar10[9],puVar10[0xd],
                            puVar10[8],puVar10[0xc],puVar10[10],puVar10[0xb],puVar10[0xe],
                            puVar10[0xf],puVar10[1],puVar10[2]);
            iVar2 = iVar2 + iVar6;
            puVar10 = (undefined4 *)((int)puVar10 + *(ushort *)((int)puVar10 + 0xe) + 0x40);
          } while (iVar11 < (int)puVar4[2]);
          iVar2 = iVar2 + -1;
        }
LAB_00467294:
        pcVar5 = __s + iVar2;
        *pcVar5 = ']';
        pcVar5[1] = '}';
        pcVar5[2] = '\0';
        mem_free(puVar4);
        jhl_data_giz(param_1,__s,iVar2 + 2,0x100000);
        return;
      }
      mem_free(__s);
    }
    local_1c0 = '\0';
    local_1d8[8] = 'm';
    local_1d8[9] = 'e';
    local_1d8[10] = 'm';
    local_1d8[0xb] = '_';
    local_1cc[0] = 'm';
    local_1cc[1] = 'a';
    local_1cc[2] = 'l';
    local_1cc[3] = 'l';
    local_1c8._0_1_ = 'o';
    local_1c8._1_1_ = 'c';
    local_1c8._2_1_ = ' ';
    cStack_1c5 = 'e';
    local_1c4[0] = 'r';
    local_1c4[1] = 'r';
    local_1c4[2] = '\"';
    local_1c4[3] = '}';
    uVar3 = 0x18;
  }
  builtin_strncpy(local_1d8,"{\"err\":\"",8);
  httpd_cgi_ret(param_1,local_1d8,uVar3,4);
  return;
}

