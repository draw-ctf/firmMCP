/* 
 * Function: qqlist_data 
 * Address: 0x4360cc 
 * Callers:  
 * Callees: 0x40f5f4(httpd_cgi_ret), 0x413330(mem_malloc), 0x4135d0(mem_free), 0x433d44(jhl_data_giz) 
 */

void qqlist_data(undefined4 param_1)

{
  char *pcVar1;
  undefined4 *puVar2;
  int iVar3;
  int iVar4;
  uint uVar5;
  char *__s;
  uint *puVar6;
  int iVar7;
  char local_a8 [4];
  char local_a4 [4];
  char local_a0 [4];
  char local_9c [4];
  char local_98 [4];
  char local_94 [4];
  char local_90;
  
  pcVar1 = (char *)mem_malloc(0x100000);
  if (pcVar1 != (char *)0x0) {
    puVar2 = (undefined4 *)mem_malloc(0x80000);
    if (puVar2 != (undefined4 *)0x0) {
      *puVar2 = 0xd;
      puVar2[3] = 0xf;
      puVar2[1] = 0x80000;
      iVar3 = jianhl_order_opt_fun(puVar2,0x80000);
      if (iVar3 != 0) {
        builtin_strncpy(pcVar1,"{\"err\":\"get_opt false\"}",0x18);
        mem_free(puVar2);
        httpd_cgi_ret(param_1,pcVar1,0x17,8);
        return;
      }
      __s = pcVar1 + 1;
      iVar3 = 1;
      pcVar1[1] = '\0';
      *pcVar1 = '[';
      puVar6 = puVar2 + 6;
      iVar7 = 0;
      if (0 < (int)puVar2[5]) {
        do {
          uVar5 = *puVar6;
          iVar4 = sprintf(__s,"{\"ip\":%u,\"tp\":\"%s\",\"dt\":\"%s\"},",
                          uVar5 >> 0x18 | (uVar5 & 0xff0000) >> 8 | (uVar5 & 0xff00) << 8 |
                          uVar5 << 0x18,puVar6 + 1,puVar6 + 5);
          iVar7 = iVar7 + 1;
          iVar3 = iVar3 + iVar4;
          puVar6 = puVar6 + 0x15;
          __s = pcVar1 + iVar3;
        } while (iVar7 < (int)puVar2[5]);
        iVar3 = iVar3 + -1;
        __s = pcVar1 + iVar3;
      }
      *__s = ']';
      __s[1] = '\0';
      mem_free(puVar2);
      jhl_data_giz(param_1,pcVar1,iVar3 + 1,0x100000);
      return;
    }
    mem_free(pcVar1);
  }
  local_a8[0] = '{';
  local_a8[1] = '\"';
  local_a8[2] = 'e';
  local_a8[3] = 'r';
  local_a4[0] = 'r';
  local_a4[1] = '\"';
  local_a4[2] = ':';
  local_a4[3] = '\"';
  local_9c[0] = 'm';
  local_9c[1] = 'a';
  local_9c[2] = 'l';
  local_9c[3] = 'l';
  local_90 = '\0';
  local_a0[0] = 'm';
  local_a0[1] = 'e';
  local_a0[2] = 'm';
  local_a0[3] = '_';
  local_98[0] = 'o';
  local_98[1] = 'c';
  local_98[2] = ' ';
  local_98[3] = 'e';
  local_94[0] = 'r';
  local_94[1] = 'r';
  local_94[2] = '\"';
  local_94[3] = '}';
  httpd_cgi_ret(param_1,local_a8,0x18,4);
  return;
}

