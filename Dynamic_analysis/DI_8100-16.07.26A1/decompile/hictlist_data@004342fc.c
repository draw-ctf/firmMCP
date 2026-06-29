/* 
 * Function: hictlist_data 
 * Address: 0x4342fc 
 * Callers:  
 * Callees: 0x40cca0(httpd_get_parm), 0x40f5f4(httpd_cgi_ret), 0x413330(mem_malloc), 0x4135d0(mem_free), 0x433d44(jhl_data_giz) 
 */

void hictlist_data(undefined4 param_1)

{
  uint *puVar1;
  uint *puVar2;
  byte *pbVar3;
  byte *pbVar4;
  byte *pbVar5;
  uint *puVar6;
  uint *puVar7;
  uint *puVar8;
  uint *puVar9;
  uint *puVar10;
  byte *pbVar11;
  byte *pbVar12;
  uint *puVar13;
  uint *puVar14;
  int iVar15;
  uint uVar16;
  char *__s;
  undefined4 *puVar17;
  int iVar18;
  char *pcVar19;
  undefined4 uVar20;
  uint uVar21;
  uint uVar22;
  uint uVar23;
  uint *puVar24;
  int iVar25;
  char local_b0 [8];
  char local_a8 [4];
  char local_a4 [4];
  undefined3 local_a0;
  char cStack_9d;
  char local_9c [2];
  char local_9a;
  int local_30;
  
  iVar15 = httpd_get_parm(param_1,&DAT_00582d90);
  local_30 = 0;
  if (iVar15 == 0) {
    local_b0[4] = ':';
    local_b0[5] = '\'';
    local_b0[6] = -0x2a;
    local_b0[7] = -9;
    local_a8[0] = -0x45;
    local_a8[1] = -6;
    local_a8[2] = -0x4e;
    local_a8[3] = -0x45;
    local_a4[0] = -0x4c;
    local_a4[1] = -0x1a;
    local_a4[2] = -0x2c;
    local_a4[3] = -0x26;
    uVar20 = 0x12;
    local_a0 = 0x7d27;
  }
  else {
    uVar16 = J_atoi(iVar15);
    __s = (char *)mem_malloc(0x100000);
    if (__s != (char *)0x0) {
      puVar17 = (undefined4 *)mem_malloc(0x80000);
      if (puVar17 != (undefined4 *)0x0) {
        *puVar17 = 0xd;
        puVar17[4] = uVar16 >> 0x18 | uVar16 >> 8 & 0xff00 | (uVar16 & 0xff00) << 8 | uVar16 << 0x18
        ;
        puVar17[3] = 3;
        puVar17[1] = 0x80000;
        iVar15 = jianhl_order_opt_fun(puVar17,0x80000);
        if (iVar15 == 0) {
          iVar15 = puVar17[2];
          if (iVar15 == 0) {
            iVar15 = 1;
            pcVar19 = __s + 1;
            puVar24 = puVar17 + 7;
            __s[1] = '\0';
            *__s = '[';
            iVar25 = 0;
            if (0 < (int)puVar17[5]) {
              do {
                iVar25 = iVar25 + 1;
                if (0x100000 - iVar15 < 200) {
                  if (local_30 != 0) {
                    iVar15 = iVar15 + -1;
                  }
                  goto LAB_004345a0;
                }
                uVar22 = *puVar24;
                local_30 = 1;
                uVar16 = 0;
                uVar23 = 0;
                if (uVar22 != puVar17[4]) {
                  uVar16 = uVar22 >> 0x18 | (uVar22 & 0xff0000) >> 8 | (uVar22 & 0xff00) << 8 |
                           uVar22 << 0x18;
                }
                uVar21 = puVar24[1];
                puVar1 = puVar24 + 2;
                if (uVar22 != puVar17[4]) {
                  uVar23 = (uint)(*(ushort *)((int)puVar24 + 10) >> 8) |
                           (*(ushort *)((int)puVar24 + 10) & 0xff) << 8;
                }
                puVar2 = puVar24 + 3;
                pbVar3 = (byte *)((int)puVar24 + 0x27);
                pbVar4 = (byte *)((int)puVar24 + 0xe);
                pbVar5 = (byte *)((int)puVar24 + 0xf);
                puVar6 = puVar24 + 4;
                puVar7 = puVar24 + 5;
                puVar8 = puVar24 + 7;
                puVar9 = puVar24 + 6;
                puVar10 = puVar24 + 8;
                pbVar11 = (byte *)((int)puVar24 + 0x26);
                pbVar12 = (byte *)((int)puVar24 + 0x25);
                puVar13 = puVar24 + 10;
                puVar14 = puVar24 + 0xb;
                puVar24 = puVar24 + 0xd;
                iVar18 = sprintf(pcVar19,
                                 "{mid:%d,nip:%u,fip:%u,iport:%u,nport:%u,fport:%u,prot:%d,dir:%d,tm:%u,up:%u,upk:%u,dw:%u,dwk:%u,act:%d,pri:%d,ptr:%lu,pid:%d},"
                                 ,(uint)*pbVar3,uVar16,
                                 uVar21 >> 0x18 | (uVar21 & 0xff0000) >> 8 | (uVar21 & 0xff00) << 8
                                 | uVar21 << 0x18,
                                 (uint)(ushort)((ushort)*puVar1 >> 8) |
                                 ((ushort)*puVar1 & 0xff) << 8,uVar23,
                                 (uint)(ushort)((ushort)*puVar2 >> 8) |
                                 ((ushort)*puVar2 & 0xff) << 8,(uint)*pbVar4,(uint)*pbVar5,*puVar6,
                                 *puVar7,*puVar8,*puVar9,*puVar10,(uint)*pbVar11,(uint)*pbVar12,
                                 *puVar13,*puVar14);
                iVar15 = iVar15 + iVar18;
                pcVar19 = __s + iVar15;
              } while (iVar25 < (int)puVar17[5]);
              iVar15 = iVar15 + -1;
            }
LAB_004345a0:
            __s[iVar15] = ']';
            (__s + iVar15)[1] = '\0';
            mem_free(puVar17);
            jhl_data_giz(param_1,__s,iVar15 + 1,0x100000);
            return;
          }
          if ((0x37 < iVar15 - 1U) ||
             (pcVar19 = *(char **)(jhlret_err_str + iVar15 * 4), pcVar19 == (char *)0x0)) {
            pcVar19 = "not find err!";
          }
          iVar15 = sprintf(__s,"{err:\'%s\'}",pcVar19);
        }
        else {
          iVar15 = 0x15;
          builtin_strncpy(__s,"{err:\'get_opt false\'}",0x16);
        }
        mem_free(puVar17);
        httpd_cgi_ret(param_1,__s,iVar15,8);
        return;
      }
      mem_free(__s);
    }
    local_b0[4] = ':';
    local_b0[5] = '\'';
    local_b0[6] = 'm';
    local_b0[7] = 'e';
    local_9a = '\0';
    local_a8[0] = 'm';
    local_a8[1] = '_';
    local_a8[2] = 'm';
    local_a8[3] = 'a';
    local_a4[0] = 'l';
    local_a4[1] = 'l';
    local_a4[2] = 'o';
    local_a4[3] = 'c';
    local_a0._0_1_ = ' ';
    local_a0._1_1_ = 'e';
    local_a0._2_1_ = 'r';
    cStack_9d = 'r';
    local_9c[0] = '\'';
    local_9c[1] = '}';
    uVar20 = 0x16;
  }
  builtin_strncpy(local_b0,"{err",4);
  httpd_cgi_ret(param_1,local_b0,uVar20,4);
  return;
}

