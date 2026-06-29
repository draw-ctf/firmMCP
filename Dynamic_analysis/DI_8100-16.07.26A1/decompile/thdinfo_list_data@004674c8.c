/* 
 * Function: thdinfo_list_data 
 * Address: 0x4674c8 
 * Callers:  
 * Callees: 0x40cca0(httpd_get_parm), 0x40f5f4(httpd_cgi_ret), 0x413330(mem_malloc), 0x4135d0(mem_free) 
 */

void thdinfo_list_data(undefined4 param_1)

{
  bool bVar1;
  int iVar2;
  uint uVar3;
  char *__s;
  undefined4 *puVar4;
  char *pcVar5;
  int iVar6;
  char cVar7;
  char *pcVar8;
  undefined4 uVar9;
  undefined4 *puVar10;
  int iVar11;
  char local_1d8 [8];
  char local_1d0 [4];
  char local_1cc [4];
  undefined3 local_1c8;
  char cStack_1c5;
  char local_1c4 [2];
  char local_1c2;
  char local_158 [304];
  
  iVar2 = httpd_get_parm(param_1,&DAT_00582d90);
  bVar1 = false;
  if (iVar2 == 0) {
    local_1d8[4] = ':';
    local_1d8[5] = '\'';
    local_1d8[6] = -0x2a;
    local_1d8[7] = -9;
    local_1cc[0] = -0x4c;
    local_1cc[1] = -0x1a;
    local_1cc[2] = -0x2c;
    local_1cc[3] = -0x26;
    local_1d0[0] = -0x45;
    local_1d0[1] = -6;
    local_1d0[2] = -0x4e;
    local_1d0[3] = -0x45;
    uVar9 = 0x12;
    local_1c8 = 0x7d27;
  }
  else {
    uVar3 = J_atoi(iVar2);
    __s = (char *)mem_malloc(0x100000);
    if (__s != (char *)0x0) {
      puVar4 = (undefined4 *)mem_malloc(0x80000);
      if (puVar4 != (undefined4 *)0x0) {
        puVar4[1] = 0x80000;
        puVar10 = puVar4 + 4;
        *puVar4 = 0x19;
        puVar4[3] = 10;
        puVar4[8] = uVar3 >> 0x18 | uVar3 >> 8 & 0xff00 | (uVar3 & 0xff00) << 8 | uVar3 << 0x18;
        iVar2 = jianhl_order_opt_fun(puVar4,puVar4[1]);
        if (iVar2 == 0) {
          pcVar5 = (char *)nvram_get("thd_group");
          if (pcVar5 == (char *)0x0) {
            pcVar5 = " ";
          }
          iVar2 = sprintf(__s,"{\"thdgid\":\"%s\'\",\"thd\":\"",pcVar5);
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
                goto LAB_00467854;
              }
              cVar7 = *(char *)(puVar10 + 0x10);
              pcVar8 = local_158;
              while (cVar7 != '\0') {
                while ((cVar7 != '\\' && (cVar7 != '\''))) {
                  *pcVar8 = cVar7;
                  pcVar5 = pcVar5 + 1;
                  cVar7 = *pcVar5;
                  pcVar8 = pcVar8 + 1;
                  if (cVar7 == '\0') goto LAB_0046778c;
                }
                *pcVar8 = '\\';
                cVar7 = *pcVar5;
                pcVar5 = pcVar5 + 1;
                pcVar8[1] = cVar7;
                pcVar8 = pcVar8 + 2;
                cVar7 = *pcVar5;
              }
LAB_0046778c:
              *pcVar8 = '\0';
              iVar11 = iVar11 + 1;
              bVar1 = true;
              iVar6 = sprintf(__s + iVar2,
                              "{\"n\":\"%s\",\"i\":%u,\"g\":%d,\"t\":%u,\"p\":%u,\"d\":%u,\"c\":%u,\"uz\":%u,\"dz\":%u,\"uzp\":%u,\"dzp\":%u,\"ux\":%u,\"us\":%u,\"dx\":%u,\"ds\":%u,\"utm\":%u,\"fl\":%d},"
                              ,local_158,(uint)*(ushort *)(puVar10 + 5),
                              (uint)*(byte *)((int)puVar10 + 0x16),*puVar10,puVar10[6],
                              (uint)*(ushort *)(puVar10 + 3),puVar10[7],puVar10[9],puVar10[0xd],
                              puVar10[8],puVar10[0xc],puVar10[10],puVar10[0xb],puVar10[0xe],
                              puVar10[0xf],puVar10[1],puVar10[2]);
              iVar2 = iVar2 + iVar6;
              puVar10 = (undefined4 *)((int)puVar10 + *(ushort *)((int)puVar10 + 0xe) + 0x40);
            } while (iVar11 < (int)puVar4[2]);
            iVar2 = iVar2 + -1;
          }
LAB_00467854:
          pcVar5 = __s + iVar2;
          iVar2 = iVar2 + 2;
          pcVar5[2] = '\0';
          *pcVar5 = ']';
          pcVar5[1] = '}';
        }
        else {
          iVar2 = 0x17;
          builtin_strncpy(__s,"{\"err\":\"get_opt false\"}",0x18);
        }
        mem_free(puVar4);
        httpd_cgi_ret(param_1,__s,iVar2,8);
        return;
      }
      mem_free(__s);
    }
    local_1d8[4] = ':';
    local_1d8[5] = '\'';
    local_1d8[6] = 'm';
    local_1d8[7] = 'e';
    local_1cc[0] = 'l';
    local_1cc[1] = 'l';
    local_1cc[2] = 'o';
    local_1cc[3] = 'c';
    local_1c2 = '\0';
    local_1d0[0] = 'm';
    local_1d0[1] = '_';
    local_1d0[2] = 'm';
    local_1d0[3] = 'a';
    local_1c8._0_1_ = ' ';
    local_1c8._1_1_ = 'e';
    local_1c8._2_1_ = 'r';
    cStack_1c5 = 'r';
    local_1c4[0] = '\'';
    local_1c4[1] = '}';
    uVar9 = 0x16;
  }
  builtin_strncpy(local_1d8,"{err",4);
  httpd_cgi_ret(param_1,local_1d8,uVar9,4);
  return;
}

