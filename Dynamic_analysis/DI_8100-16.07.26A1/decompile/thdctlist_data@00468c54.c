/* 
 * Function: thdctlist_data 
 * Address: 0x468c54 
 * Callers:  
 * Callees: 0x40cca0(httpd_get_parm), 0x40f5f4(httpd_cgi_ret), 0x413330(mem_malloc), 0x4135d0(mem_free), 0x433d44(jhl_data_giz) 
 */

void thdctlist_data(undefined4 param_1)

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
  uint *puVar11;
  byte *pbVar12;
  byte *pbVar13;
  uint *puVar14;
  undefined2 uVar15;
  int iVar16;
  int iVar17;
  uint uVar18;
  char *__s;
  undefined4 *puVar19;
  int iVar20;
  char *pcVar21;
  undefined4 uVar22;
  uint uVar23;
  uint uVar24;
  uint uVar25;
  uint *puVar26;
  char local_b0 [8];
  char local_a8 [4];
  char local_a4 [4];
  undefined3 local_a0;
  char cStack_9d;
  char local_9c [2];
  char local_9a;
  int local_30;
  
  iVar16 = httpd_get_parm(param_1,&DAT_00582d90);
  iVar17 = httpd_get_parm(param_1,"id");
  local_30 = 0;
  if ((iVar16 == 0) || (iVar17 == 0)) {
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
    uVar22 = 0x12;
    local_a0 = 0x7d27;
  }
  else {
    uVar18 = J_atoi(iVar16);
    __s = (char *)mem_malloc(0x100000);
    if (__s != (char *)0x0) {
      puVar19 = (undefined4 *)mem_malloc(0x80000);
      if (puVar19 != (undefined4 *)0x0) {
        puVar19[3] = 0xd;
        puVar19[4] = uVar18 >> 0x18 | uVar18 >> 8 & 0xff00 | (uVar18 & 0xff00) << 8 | uVar18 << 0x18
        ;
        *puVar19 = 0x19;
        puVar19[1] = 0x80000;
        uVar15 = J_atoi(iVar17);
        puVar19[6] = 0x7ffe4;
        *(undefined2 *)(puVar19 + 5) = uVar15;
        iVar16 = jianhl_order_opt_fun(puVar19,puVar19[1]);
        if (iVar16 == 0) {
          iVar16 = puVar19[2];
          if (iVar16 == 0) {
            iVar16 = 1;
            pcVar21 = __s + 1;
            puVar26 = puVar19 + 7;
            __s[1] = '\0';
            *__s = '[';
            iVar17 = 0;
            if (*(short *)((int)puVar19 + 0x16) != 0) {
              do {
                iVar17 = iVar17 + 1;
                if (0x100000 - iVar16 < 200) {
                  if (local_30 != 0) {
                    iVar16 = iVar16 + -1;
                  }
                  goto LAB_00468f3c;
                }
                uVar24 = *puVar26;
                local_30 = 1;
                uVar18 = 0;
                uVar25 = 0;
                if (uVar24 != puVar19[4]) {
                  uVar18 = uVar24 >> 0x18 | (uVar24 & 0xff0000) >> 8 | (uVar24 & 0xff00) << 8 |
                           uVar24 << 0x18;
                }
                uVar23 = puVar26[1];
                puVar1 = puVar26 + 2;
                if (uVar24 != puVar19[4]) {
                  uVar25 = (uint)(*(ushort *)((int)puVar26 + 10) >> 8) |
                           (*(ushort *)((int)puVar26 + 10) & 0xff) << 8;
                }
                puVar2 = puVar26 + 3;
                pbVar3 = (byte *)((int)puVar26 + 0x27);
                pbVar4 = (byte *)((int)puVar26 + 0xe);
                pbVar5 = (byte *)((int)puVar26 + 0xf);
                puVar6 = puVar26 + 4;
                puVar7 = puVar26 + 5;
                puVar8 = puVar26 + 7;
                puVar9 = puVar26 + 6;
                puVar10 = puVar26 + 8;
                puVar11 = puVar26 + 9;
                pbVar12 = (byte *)((int)puVar26 + 0x26);
                pbVar13 = (byte *)((int)puVar26 + 0x25);
                puVar14 = puVar26 + 10;
                puVar26 = puVar26 + 0xd;
                iVar20 = sprintf(pcVar21,
                                 "{mid:%d,nip:%u,fip:%u,iport:%u,nport:%u,fport:%u,prot:%d,dir:%d,tm:%u,up:%u,upk:%u,dw:%u,dwk:%u,type:%d,act:%d,pri:%d,ptr:%lu},"
                                 ,(uint)*pbVar3,uVar18,
                                 uVar23 >> 0x18 | (uVar23 & 0xff0000) >> 8 | (uVar23 & 0xff00) << 8
                                 | uVar23 << 0x18,
                                 (uint)(ushort)((ushort)*puVar1 >> 8) |
                                 ((ushort)*puVar1 & 0xff) << 8,uVar25,
                                 (uint)(ushort)((ushort)*puVar2 >> 8) |
                                 ((ushort)*puVar2 & 0xff) << 8,(uint)*pbVar4,(uint)*pbVar5,*puVar6,
                                 *puVar7,*puVar8,*puVar9,*puVar10,(uint)(byte)*puVar11,
                                 (uint)*pbVar12,(uint)*pbVar13,*puVar14);
                iVar16 = iVar16 + iVar20;
                pcVar21 = __s + iVar16;
              } while (iVar17 < (int)(uint)*(ushort *)((int)puVar19 + 0x16));
              iVar16 = iVar16 + -1;
            }
LAB_00468f3c:
            __s[iVar16] = ']';
            (__s + iVar16)[1] = '\0';
            mem_free(puVar19);
            jhl_data_giz(param_1,__s,iVar16 + 1,0x100000);
            return;
          }
          if (iVar16 - 1U < 0x38) {
            pcVar21 = *(char **)(jhlret_err_str + iVar16 * 4);
            if (pcVar21 == (char *)0x0) {
              pcVar21 = "not find err!";
            }
          }
          else {
            pcVar21 = "not find err!";
          }
          iVar16 = sprintf(__s,"{err:\'%s\'}",pcVar21);
        }
        else {
          iVar16 = 0x15;
          builtin_strncpy(__s,"{err:\'get_opt false\'}",0x16);
        }
        mem_free(puVar19);
        httpd_cgi_ret(param_1,__s,iVar16,8);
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
    uVar22 = 0x16;
  }
  builtin_strncpy(local_b0,"{err",4);
  httpd_cgi_ret(param_1,local_b0,uVar22,4);
  return;
}

