/* 
 * Function: xwgl_get_node_data 
 * Address: 0x4752f4 
 * Callers:  
 * Callees: 0x40f5f4(httpd_cgi_ret), 0x413330(mem_malloc), 0x4135d0(mem_free) 
 */

void xwgl_get_node_data(undefined4 param_1)

{
  char *pcVar1;
  undefined4 *puVar2;
  int iVar3;
  int iVar4;
  char *pcVar5;
  uint uVar6;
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
  
  pcVar1 = (char *)mem_malloc(0x19000);
  local_30 = 0;
  if (pcVar1 != (char *)0x0) {
    puVar2 = (undefined4 *)mem_malloc(0x19000);
    if (puVar2 != (undefined4 *)0x0) {
      *puVar2 = 0x22;
      puVar2[3] = 8;
      puVar2[1] = 0x19000;
      iVar3 = jianhl_order_opt_fun(puVar2,0x19000);
      if (iVar3 == 0) {
        iVar3 = 0xb;
        builtin_strncpy(pcVar1,"{\"shibie\":\"",0xc);
        pcVar5 = pcVar1 + 0xb;
        puVar7 = puVar2 + 6;
        iVar8 = 0;
        if (0 < (int)puVar2[5]) {
          do {
            iVar8 = iVar8 + 1;
            if (0x19000U - iVar3 < 200) break;
            uVar6 = *puVar7;
            local_30 = 1;
            iVar4 = sprintf(pcVar5,"%s:%08x,",puVar7 + 1,
                            uVar6 >> 0x18 | (uVar6 & 0xff0000) >> 8 | (uVar6 & 0xff00) << 8 |
                            uVar6 << 0x18);
            iVar3 = iVar3 + iVar4;
            puVar7 = puVar7 + 0x11;
            pcVar5 = pcVar1 + iVar3;
          } while (iVar8 < (int)puVar2[5]);
        }
        mem_free(puVar2);
        if (local_30 != 0) {
          iVar3 = iVar3 + -1;
        }
        pcVar5 = pcVar1 + iVar3;
        *pcVar5 = '\"';
        pcVar5[1] = '}';
        pcVar5[2] = '\0';
        iVar3 = iVar3 + 2;
      }
      else {
        builtin_strncpy(pcVar1,"{\"err\":\"get_opt false\"}",0x18);
        mem_free(puVar2);
        iVar3 = 0x17;
      }
      httpd_cgi_ret(param_1,pcVar1,iVar3,8);
      return;
    }
    mem_free(pcVar1);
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

