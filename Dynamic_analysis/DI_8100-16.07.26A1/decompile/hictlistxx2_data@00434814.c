/* 
 * Function: hictlistxx2_data 
 * Address: 0x434814 
 * Callers:  
 * Callees: 0x40cca0(httpd_get_parm), 0x40f5f4(httpd_cgi_ret), 0x413330(mem_malloc), 0x4135d0(mem_free), 0x433d44(jhl_data_giz) 
 */

void hictlistxx2_data(undefined4 param_1)

{
  int iVar1;
  uint uVar2;
  char *__s;
  undefined4 *puVar3;
  int iVar4;
  int iVar5;
  uint uVar6;
  undefined4 uVar7;
  uint uVar8;
  uint uVar9;
  uint uVar10;
  char *pcVar11;
  undefined4 *puVar12;
  int iVar13;
  char local_b0 [12];
  char local_a4 [4];
  char local_a0 [4];
  uint local_9c;
  char local_98;
  int local_30;
  
  iVar1 = httpd_get_parm(param_1,&DAT_00582d90);
  local_30 = 0;
  if (iVar1 == 0) {
    local_b0[8] = -0x2a;
    local_b0[9] = -9;
    local_b0[10] = -0x45;
    local_b0[0xb] = -6;
    local_a4[0] = -0x4e;
    local_a4[1] = -0x45;
    local_a4[2] = -0x4c;
    local_a4[3] = -0x1a;
    local_a0[0] = -0x2c;
    local_a0[1] = -0x26;
    local_a0[2] = '\"';
    local_a0[3] = '}';
    uVar7 = 0x14;
    local_9c = local_9c & 0xffffff00;
  }
  else {
    uVar2 = J_atoi(iVar1);
    uVar2 = uVar2 >> 0x18 | uVar2 >> 8 & 0xff00 | (uVar2 & 0xff00) << 8 | uVar2 << 0x18;
    __s = (char *)mem_malloc(0x100000);
    if (__s != (char *)0x0) {
      puVar3 = (undefined4 *)mem_malloc(0x80000);
      if (puVar3 != (undefined4 *)0x0) {
        puVar12 = puVar3 + 6;
        puVar3[1] = 0x80000;
        *puVar3 = 0xd;
        puVar3[3] = 0x1c;
        puVar3[9] = uVar2;
        iVar1 = jianhl_order_opt_fun(puVar3,puVar3[1]);
        if (iVar1 == 0) {
          iVar1 = puVar3[2];
          if (iVar1 == 0) {
            iVar1 = 1;
            pcVar11 = __s + 1;
            __s[1] = '\0';
            *__s = '[';
            iVar13 = 0;
            if (0 < (int)puVar3[5]) {
              do {
                if (0x100000 - iVar1 < 500) {
                  if (local_30 != 0) {
                    iVar1 = iVar1 + -1;
                  }
                  goto LAB_00434b0c;
                }
                uVar9 = puVar12[3];
                uVar8 = 0;
                if (uVar9 != uVar2) {
                  uVar8 = uVar9 >> 0x18 | (uVar9 & 0xff0000) >> 8 | (uVar9 & 0xff00) << 8 |
                          uVar9 << 0x18;
                }
                uVar6 = puVar12[4];
                uVar10 = 0;
                if (uVar9 != uVar2) {
                  uVar10 = (uint)(*(ushort *)(puVar12 + 5) >> 8) |
                           (*(ushort *)(puVar12 + 5) & 0xff) << 8;
                }
                iVar13 = iVar13 + 1;
                local_30 = 1;
                iVar4 = sprintf(pcVar11,
                                "{\"mid\":%d,\"nip\":%u,\"fip\":%u,\"iport\":%u,\"nport\":%u,\"fport\":%u,\"prot\":%d,\"dir\":%d,\"tm\":%u,\"act\":%d,\"ptr\":%lu,"
                                ,(uint)*(byte *)(puVar12 + 7),uVar8,
                                uVar6 >> 0x18 | (uVar6 & 0xff0000) >> 8 | (uVar6 & 0xff00) << 8 |
                                uVar6 << 0x18,
                                (uint)(*(ushort *)(puVar12 + 6) >> 8) |
                                (*(ushort *)(puVar12 + 6) & 0xff) << 8,uVar10,
                                (uint)(*(ushort *)((int)puVar12 + 0x16) >> 8) |
                                (*(ushort *)((int)puVar12 + 0x16) & 0xff) << 8,
                                (uint)*(byte *)((int)puVar12 + 0x1a),
                                (uint)*(byte *)((int)puVar12 + 0x1b),puVar12[2],
                                (uint)*(byte *)((int)puVar12 + 0x1f),*puVar12);
                uVar8 = puVar12[9];
                iVar5 = sprintf(__s + iVar1 + iVar4,
                                "\"id\":\"%08X\",\"z0\":%u,\"z1\":%u,\"pri0\":%d,\"pri1\":%d,\"n\":\"%s\",\"prif\":%d,\"clt\":%d,\"flag\":%lu},"
                                ,uVar8 >> 0x18 | (uVar8 & 0xff0000) >> 8 | (uVar8 & 0xff00) << 8 |
                                 uVar8 << 0x18,puVar12[0x12],puVar12[0x13],
                                (uint)*(byte *)((int)puVar12 + 0x1d),
                                (uint)*(byte *)((int)puVar12 + 0x1e),puVar12 + 10,
                                (uint)*(byte *)(puVar12 + 8),(uint)*(byte *)((int)puVar12 + 0x21),
                                puVar12[0x14]);
                iVar1 = iVar1 + iVar4 + iVar5;
                puVar12 = puVar12 + 0x15;
                pcVar11 = __s + iVar1;
              } while (iVar13 < (int)puVar3[5]);
              iVar1 = iVar1 + -1;
            }
LAB_00434b0c:
            __s[iVar1] = ']';
            (__s + iVar1)[1] = '\0';
            mem_free(puVar3);
            jhl_data_giz(param_1,__s,iVar1 + 1,0x100000);
            return;
          }
          if ((0x37 < iVar1 - 1U) ||
             (pcVar11 = *(char **)(jhlret_err_str + iVar1 * 4), pcVar11 == (char *)0x0)) {
            pcVar11 = "not find err!";
          }
          iVar1 = sprintf(__s,"{\"err\":\"%s\"}",pcVar11);
        }
        else {
          iVar1 = 0x17;
          builtin_strncpy(__s,"{\"err\":\"get_opt false\"}",0x18);
        }
        mem_free(puVar3);
        httpd_cgi_ret(param_1,__s,iVar1,8);
        return;
      }
      mem_free(__s);
    }
    local_98 = '\0';
    local_b0[8] = 'm';
    local_b0[9] = 'e';
    local_b0[10] = 'm';
    local_b0[0xb] = '_';
    local_a4[0] = 'm';
    local_a4[1] = 'a';
    local_a4[2] = 'l';
    local_a4[3] = 'l';
    local_a0[0] = 'o';
    local_a0[1] = 'c';
    local_a0[2] = ' ';
    local_a0[3] = 'e';
    local_9c._0_1_ = 'r';
    local_9c._1_1_ = 'r';
    local_9c._2_1_ = '\"';
    local_9c._3_1_ = '}';
    uVar7 = 0x18;
  }
  builtin_strncpy(local_b0,"{\"err\":\"",8);
  httpd_cgi_ret(param_1,local_b0,uVar7,4);
  return;
}

