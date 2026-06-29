/* 
 * Function: hictlistxx_data 
 * Address: 0x434d78 
 * Callers:  
 * Callees: 0x40cca0(httpd_get_parm), 0x40f5f4(httpd_cgi_ret), 0x413330(mem_malloc), 0x4135d0(mem_free), 0x433d44(jhl_data_giz) 
 */

void hictlistxx_data(undefined4 param_1)

{
  bool bVar1;
  int iVar2;
  uint uVar3;
  char *__s;
  undefined4 *puVar4;
  int iVar5;
  int iVar6;
  uint uVar7;
  undefined4 uVar8;
  uint uVar9;
  uint uVar10;
  char *pcVar11;
  uint *puVar12;
  int iVar13;
  char local_a8 [8];
  char local_a0 [4];
  char local_9c [4];
  undefined3 local_98;
  char cStack_95;
  char local_94 [2];
  char local_92;
  
  iVar2 = httpd_get_parm(param_1,&DAT_00582d90);
  bVar1 = false;
  if (iVar2 == 0) {
    local_a8[4] = ':';
    local_a8[5] = '\'';
    local_a8[6] = -0x2a;
    local_a8[7] = -9;
    local_a0[0] = -0x45;
    local_a0[1] = -6;
    local_a0[2] = -0x4e;
    local_a0[3] = -0x45;
    local_9c[0] = -0x4c;
    local_9c[1] = -0x1a;
    local_9c[2] = -0x2c;
    local_9c[3] = -0x26;
    uVar8 = 0x12;
    local_98 = 0x7d27;
  }
  else {
    uVar3 = J_atoi(iVar2);
    __s = (char *)mem_malloc(0x100000);
    if (__s != (char *)0x0) {
      puVar4 = (undefined4 *)mem_malloc(0x80000);
      if (puVar4 != (undefined4 *)0x0) {
        *puVar4 = 0xd;
        puVar4[4] = uVar3 >> 0x18 | uVar3 >> 8 & 0xff00 | (uVar3 & 0xff00) << 8 | uVar3 << 0x18;
        puVar4[3] = 0x13;
        puVar4[1] = 0x80000;
        iVar2 = jianhl_order_opt_fun(puVar4,0x80000);
        if (iVar2 == 0) {
          iVar2 = puVar4[2];
          if (iVar2 == 0) {
            iVar2 = 1;
            pcVar11 = __s + 1;
            puVar12 = puVar4 + 7;
            __s[1] = '\0';
            *__s = '[';
            iVar13 = 0;
            if (0 < (int)puVar4[5]) {
              do {
                if (0x100000 - iVar2 < 500) {
                  if (bVar1) {
                    iVar2 = iVar2 + -1;
                  }
                  goto LAB_00435078;
                }
                uVar9 = *puVar12;
                uVar3 = 0;
                if (uVar9 != puVar4[4]) {
                  uVar3 = uVar9 >> 0x18 | (uVar9 & 0xff0000) >> 8 | (uVar9 & 0xff00) << 8 |
                          uVar9 << 0x18;
                }
                uVar7 = puVar12[1];
                uVar10 = 0;
                if (uVar9 != puVar4[4]) {
                  uVar10 = (uint)(*(ushort *)((int)puVar12 + 10) >> 8) |
                           (*(ushort *)((int)puVar12 + 10) & 0xff) << 8;
                }
                iVar13 = iVar13 + 1;
                bVar1 = true;
                iVar5 = sprintf(pcVar11,
                                "{mid:%d,nip:%u,fip:%u,iport:%u,nport:%u,fport:%u,prot:%d,dir:%d,tm:%lu,tmo:%lu,act:%d,ptr:%lu,"
                                ,(uint)*(byte *)((int)puVar12 + 0x2f),uVar3,
                                uVar7 >> 0x18 | (uVar7 & 0xff0000) >> 8 | (uVar7 & 0xff00) << 8 |
                                uVar7 << 0x18,
                                (uint)(ushort)((ushort)puVar12[2] >> 8) |
                                ((ushort)puVar12[2] & 0xff) << 8,uVar10,
                                (uint)(ushort)((ushort)puVar12[3] >> 8) |
                                ((ushort)puVar12[3] & 0xff) << 8,(uint)(byte)puVar12[4],
                                (uint)*(byte *)((int)puVar12 + 0x11),puVar12[5],puVar12[6],
                                (uint)*(byte *)((int)puVar12 + 0x2e),puVar12[0xc]);
                uVar3 = puVar12[0xd];
                iVar6 = sprintf(__s + iVar2 + iVar5,
                                "id:\'%08X\',s0:%u,s1:%u,z0:%u,z1:%u,n:\'%s\',prio_a:\'%d|%d\',prif:%d},"
                                ,uVar3 >> 0x18 | (uVar3 & 0xff0000) >> 8 | (uVar3 & 0xff00) << 8 |
                                 uVar3 << 0x18,puVar12[0x17],puVar12[0x18],puVar12[0x1b],
                                puVar12[0x1c],puVar12 + 0xe,(uint)*(byte *)((int)puVar12 + 0x12),
                                (uint)*(byte *)((int)puVar12 + 0x13),
                                (uint)*(byte *)((int)puVar12 + 0x2d));
                iVar2 = iVar2 + iVar5 + iVar6;
                puVar12 = puVar12 + 0x1f;
                pcVar11 = __s + iVar2;
              } while (iVar13 < (int)puVar4[5]);
              iVar2 = iVar2 + -1;
            }
LAB_00435078:
            __s[iVar2] = ']';
            (__s + iVar2)[1] = '\0';
            mem_free(puVar4);
            jhl_data_giz(param_1,__s,iVar2 + 1,0x100000);
            return;
          }
          if ((0x37 < iVar2 - 1U) ||
             (pcVar11 = *(char **)(jhlret_err_str + iVar2 * 4), pcVar11 == (char *)0x0)) {
            pcVar11 = "not find err!";
          }
          iVar2 = sprintf(__s,"{err:\'%s\'}",pcVar11);
        }
        else {
          iVar2 = 0x15;
          builtin_strncpy(__s,"{err:\'get_opt false\'}",0x16);
        }
        mem_free(puVar4);
        httpd_cgi_ret(param_1,__s,iVar2,8);
        return;
      }
      mem_free(__s);
    }
    local_a8[4] = ':';
    local_a8[5] = '\'';
    local_a8[6] = 'm';
    local_a8[7] = 'e';
    local_92 = '\0';
    local_a0[0] = 'm';
    local_a0[1] = '_';
    local_a0[2] = 'm';
    local_a0[3] = 'a';
    local_9c[0] = 'l';
    local_9c[1] = 'l';
    local_9c[2] = 'o';
    local_9c[3] = 'c';
    local_98._0_1_ = ' ';
    local_98._1_1_ = 'e';
    local_98._2_1_ = 'r';
    cStack_95 = 'r';
    local_94[0] = '\'';
    local_94[1] = '}';
    uVar8 = 0x16;
  }
  builtin_strncpy(local_a8,"{err",4);
  httpd_cgi_ret(param_1,local_a8,uVar8,4);
  return;
}

