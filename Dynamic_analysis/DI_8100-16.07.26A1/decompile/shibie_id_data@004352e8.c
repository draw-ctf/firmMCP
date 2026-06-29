/* 
 * Function: shibie_id_data 
 * Address: 0x4352e8 
 * Callers:  
 * Callees: 0x40cca0(httpd_get_parm), 0x40f5f4(httpd_cgi_ret), 0x413330(mem_malloc), 0x4135d0(mem_free), 0x433d44(jhl_data_giz) 
 */

void shibie_id_data(undefined4 param_1)

{
  undefined4 uVar1;
  uint uVar2;
  char *__s;
  undefined4 *puVar3;
  int iVar4;
  int iVar5;
  char *pcVar6;
  uint *puVar7;
  int iVar8;
  char local_b0 [4];
  char local_ac [4];
  char local_a8 [4];
  char local_a4 [4];
  char local_a0 [4];
  char local_9c [4];
  char local_98;
  int local_30;
  
  uVar1 = httpd_get_parm(param_1,"id");
  uVar2 = J_atohx16(uVar1);
  local_30 = 0;
  __s = (char *)mem_malloc(0x100000);
  if (__s != (char *)0x0) {
    puVar3 = (undefined4 *)mem_malloc(0x80000);
    if (puVar3 != (undefined4 *)0x0) {
      *puVar3 = 0x22;
      puVar3[4] = uVar2 >> 0x18 | uVar2 >> 8 & 0xff00 | (uVar2 & 0xff00) << 8 | uVar2 << 0x18;
      puVar3[3] = 0xd;
      puVar3[1] = 0x80000;
      iVar4 = jianhl_order_opt_fun(puVar3,0x80000);
      if (iVar4 == 0) {
        iVar4 = puVar3[2];
        if (iVar4 == 0) {
          iVar4 = 1;
          pcVar6 = __s + 1;
          puVar7 = puVar3 + 6;
          __s[1] = '\0';
          *__s = '[';
          iVar8 = 0;
          if (0 < (int)puVar3[5]) {
            do {
              iVar8 = iVar8 + 1;
              if (0x100000 - iVar4 < 500) {
                if (local_30 != 0) {
                  iVar4 = iVar4 + -1;
                }
                goto LAB_004354dc;
              }
              uVar2 = *puVar7;
              local_30 = 1;
              iVar5 = sprintf(pcVar6,
                              "{\"id\":\"%08X\",\"n\":\"%s\",\"cn\":%d,\"su\":%u,\"sd\":%u,\"cu\":%llu,\"cd\":%llu},"
                              ,uVar2 >> 0x18 | (uVar2 & 0xff0000) >> 8 | (uVar2 & 0xff00) << 8 |
                               uVar2 << 0x18,puVar7 + 2,puVar7[1],puVar7[10],puVar7[0xb]);
              iVar4 = iVar4 + iVar5;
              puVar7 = puVar7 + 0x10;
              pcVar6 = __s + iVar4;
            } while (iVar8 < (int)puVar3[5]);
            iVar4 = iVar4 + -1;
          }
LAB_004354dc:
          __s[iVar4] = ']';
          (__s + iVar4)[1] = '\0';
          mem_free(puVar3);
          jhl_data_giz(param_1,__s,iVar4 + 1,0x100000);
          return;
        }
        if ((0x37 < iVar4 - 1U) ||
           (pcVar6 = *(char **)(jhlret_err_str + iVar4 * 4), pcVar6 == (char *)0x0)) {
          pcVar6 = "not find err!";
        }
        iVar4 = sprintf(__s,"{\"err\":\"%s\"}",pcVar6);
      }
      else {
        iVar4 = 0x17;
        builtin_strncpy(__s,"{\"err\":\"get_opt false\"}",0x18);
      }
      mem_free(puVar3);
      httpd_cgi_ret(param_1,__s,iVar4,8);
      return;
    }
    mem_free(__s);
  }
  local_b0[0] = '{';
  local_b0[1] = '\"';
  local_b0[2] = 'e';
  local_b0[3] = 'r';
  local_ac[0] = 'r';
  local_ac[1] = '\"';
  local_ac[2] = ':';
  local_ac[3] = '\"';
  local_a4[0] = 'm';
  local_a4[1] = 'a';
  local_a4[2] = 'l';
  local_a4[3] = 'l';
  local_98 = '\0';
  local_a8[0] = 'm';
  local_a8[1] = 'e';
  local_a8[2] = 'm';
  local_a8[3] = '_';
  local_a0[0] = 'o';
  local_a0[1] = 'c';
  local_a0[2] = ' ';
  local_a0[3] = 'e';
  local_9c[0] = 'r';
  local_9c[1] = 'r';
  local_9c[2] = '\"';
  local_9c[3] = '}';
  httpd_cgi_ret(param_1,local_b0,0x18,4);
  return;
}

