/* 
 * Function: arp_list_data 
 * Address: 0x43fe80 
 * Callers: 0x4402f0(arp_list_st_asp) 
 * Callees: 0x40f5f4(httpd_cgi_ret), 0x413330(mem_malloc), 0x4135d0(mem_free), 0x4322b4(get_wans_data) 
 */

void arp_list_data(undefined4 param_1)

{
  char *__s;
  undefined4 *puVar1;
  int iVar2;
  char *pcVar3;
  int iVar4;
  uint uVar5;
  uint *puVar6;
  undefined4 uVar7;
  int iVar8;
  char local_258 [304];
  char local_128 [12];
  char local_11c [4];
  char local_118 [4];
  char local_114 [4];
  char local_110;
  
  __s = (char *)mem_malloc(0x100000);
  if (__s == (char *)0x0) {
    uVar7 = 0x18;
    local_128[0] = '{';
    local_128[1] = '\"';
    local_128[2] = 'e';
    local_128[3] = 'r';
    local_110 = '\0';
    local_128[4] = 'r';
    local_128[5] = '\"';
    local_128[6] = ':';
    local_128[7] = '\"';
    local_128[8] = 'm';
    local_128[9] = 'e';
    local_128[10] = 'm';
    local_128[0xb] = '_';
    local_11c[0] = 'm';
    local_11c[1] = 'a';
    local_11c[2] = 'l';
    local_11c[3] = 'l';
    local_118[0] = 'o';
    local_118[1] = 'c';
    local_118[2] = ' ';
    local_118[3] = 'e';
    local_114[0] = 'r';
    local_114[1] = 'r';
    local_114[2] = '\"';
    local_114[3] = '}';
  }
  else {
    puVar1 = (undefined4 *)mem_malloc(0x80000);
    if (puVar1 == (undefined4 *)0x0) {
      uVar7 = 0x18;
      local_110 = '\0';
      local_128[8] = 'm';
      local_128[9] = 'e';
      local_128[10] = 'm';
      local_128[0xb] = '_';
      local_11c[0] = 'm';
      local_11c[1] = 'a';
      local_11c[2] = 'l';
      local_11c[3] = 'l';
      local_118[0] = 'o';
      local_118[1] = 'c';
      local_118[2] = ' ';
      local_118[3] = 'e';
      local_114[0] = 'r';
      local_114[1] = 'r';
      local_114[2] = '\"';
      local_114[3] = '}';
    }
    else {
      *puVar1 = 3;
      puVar1[3] = 9;
      puVar1[1] = 0x80000;
      iVar2 = jianhl_order_opt_fun(puVar1,0x80000);
      puVar6 = puVar1 + 6;
      if (iVar2 == 0) {
        pcVar3 = (char *)nvram_get("lan_ifname");
        if ((pcVar3 == (char *)0x0) || (*pcVar3 == '\0')) {
          pcVar3 = "br0";
        }
        iVar2 = sprintf(__s,"{\"lan_ifname\":\"%s\",\"data\":[  ",pcVar3);
        iVar8 = 0;
        if (0 < (int)puVar1[5]) {
          do {
            if (0x100000 - iVar2 < 100) break;
            if ((puVar6[0xc] & 1) == 0) {
              if ((puVar6[0xc] >> 1 & 1) == 0) {
                local_258[0] = ' ';
                local_258[1] = '\0';
              }
              else {
                sprintf(local_258,&DAT_005841b8,(uint)*(byte *)((int)puVar6 + 0x12),
                        (uint)*(byte *)((int)puVar6 + 0x13),(uint)(byte)puVar6[5],
                        (uint)*(byte *)((int)puVar6 + 0x15));
              }
            }
            else {
              sprintf(local_258,&DAT_0058422c,(uint)*(byte *)((int)puVar6 + 0x12),
                      (uint)*(byte *)((int)puVar6 + 0x13),(uint)(byte)puVar6[5],
                      (uint)*(byte *)((int)puVar6 + 0x15),(uint)*(byte *)((int)puVar6 + 0x16),
                      (uint)*(byte *)((int)puVar6 + 0x17));
            }
            iVar8 = iVar8 + 1;
            uVar7 = 1;
            if ((puVar6[6] != 2) && (uVar7 = 2, puVar6[6] != 4)) {
              uVar7 = 0;
            }
            uVar5 = *puVar6;
            iVar4 = sprintf(__s + iVar2,
                            "{\"i\":%u,\"m\":\"%02x:%02x:%02x:%02x:%02x:%02x\",\"t\":%u,\"d\":\"%s\",\"e\":\"%s\",\"s\":%u},"
                            ,uVar5 >> 0x18 | uVar5 >> 8 & 0xff00 | (uVar5 & 0xff00) << 8 |
                             uVar5 << 0x18,(uint)(byte)puVar6[3],(uint)*(byte *)((int)puVar6 + 0xd),
                            (uint)*(byte *)((int)puVar6 + 0xe),(uint)*(byte *)((int)puVar6 + 0xf),
                            (uint)(byte)puVar6[4],(uint)*(byte *)((int)puVar6 + 0x11),uVar7,
                            puVar6 + 7,local_258,puVar6[0xb]);
            iVar2 = iVar2 + iVar4;
            puVar6 = puVar6 + 0x18;
          } while (iVar8 < (int)puVar1[5]);
        }
        builtin_strncpy(__s + iVar2 + -1,"],\"wans\":",10);
        iVar2 = iVar2 + 8;
        iVar8 = get_wans_data(__s + iVar2,0x100000 - iVar2);
        (__s + iVar2 + iVar8)[1] = '\0';
        __s[iVar2 + iVar8] = '}';
        mem_free(puVar1);
        httpd_cgi_ret(param_1,__s,iVar2 + iVar8 + 1,8);
        return;
      }
      uVar7 = 0x17;
      local_114[0] = 'e';
      local_114[1] = '\"';
      local_114[2] = '}';
      local_114[3] = '\0';
      local_128[8] = 'g';
      local_128[9] = 'e';
      local_128[10] = 't';
      local_128[0xb] = '_';
      local_11c[0] = 'o';
      local_11c[1] = 'p';
      local_11c[2] = 't';
      local_11c[3] = ' ';
      local_118[0] = 'f';
      local_118[1] = 'a';
      local_118[2] = 'l';
      local_118[3] = 's';
    }
    builtin_strncpy(local_128,"{\"err\":\"",8);
    if (__s != (char *)0x0) {
      mem_free(__s);
    }
    if (puVar1 != (undefined4 *)0x0) {
      mem_free(puVar1);
    }
  }
  httpd_cgi_ret(param_1,local_128,uVar7,4);
  return;
}

