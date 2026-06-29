/* 
 * Function: ipsec_net_data 
 * Address: 0x46bd2c 
 * Callers: 0x46c054(ipsec_net_asp) 
 * Callees: 0x40f5f4(httpd_cgi_ret), 0x413330(mem_malloc) 
 */

void ipsec_net_data(undefined4 param_1)

{
  int iVar1;
  char *__s;
  undefined2 *puVar2;
  char *pcVar3;
  int iVar4;
  undefined4 uVar5;
  char *__s1;
  int iVar6;
  int iVar7;
  char local_90 [4];
  char local_8c [4];
  char local_88 [4];
  char local_84 [4];
  char local_80 [4];
  char local_7c [4];
  char local_78;
  
  iVar1 = sq_file_get_max_wan();
  __s = (char *)mem_malloc(0x100000);
  if (__s == (char *)0x0) {
    local_90[0] = '{';
    local_90[1] = '\"';
    local_90[2] = 'e';
    local_90[3] = 'r';
    local_8c[0] = 'r';
    local_8c[1] = '\"';
    local_8c[2] = ':';
    local_8c[3] = '\"';
    local_84[0] = 'm';
    local_84[1] = 'a';
    local_84[2] = 'l';
    local_84[3] = 'l';
    local_78 = '\0';
    local_88[0] = 'm';
    local_88[1] = 'e';
    local_88[2] = 'm';
    local_88[3] = '_';
    local_80[0] = 'o';
    local_80[1] = 'c';
    local_80[2] = ' ';
    local_80[3] = 'e';
    local_7c[0] = 'r';
    local_7c[1] = 'r';
    local_7c[2] = '\"';
    local_7c[3] = '}';
    httpd_cgi_ret(param_1,local_90,0x18,4);
    return;
  }
  puVar2 = (undefined2 *)nvram_get("ipsec_net_enable");
  if (puVar2 == (undefined2 *)0x0) {
    puVar2 = &DAT_00584bf0;
  }
  pcVar3 = (char *)nvram_get("ipsec_net_users");
  if (pcVar3 == (char *)0x0) {
    pcVar3 = " ";
  }
  iVar4 = sprintf(__s,"{\"all\":\"%s\",\"enable\":\"%s\"",pcVar3,puVar2);
  iVar7 = iVar4 + 10;
  iVar6 = 0;
  builtin_strncpy(__s + iVar4,",\"wans\":[ ",0xb);
  if (0 < iVar1) {
    do {
      while( true ) {
        uVar5 = jhl_nvget("wan_ifname",iVar6);
        pcVar3 = (char *)nvram_get(uVar5);
        if (pcVar3 == (char *)0x0) {
          pcVar3 = "";
        }
        if (*pcVar3 == '\0') goto LAB_0046bf5c;
        uVar5 = jhl_nvget("wan_down",iVar6);
        __s1 = (char *)nvram_get(uVar5);
        if ((__s1 == (char *)0x0) || (iVar4 = strcmp(__s1,"1"), iVar4 != 0)) break;
LAB_0046be54:
        iVar6 = iVar6 + 1;
        if (iVar1 <= iVar6) goto LAB_0046bf5c;
      }
      iVar4 = jhl_iface_link_up_check(pcVar3,iVar6);
      if (iVar4 != 0) goto LAB_0046be54;
      iVar4 = iVar6 + 1;
      iVar6 = sprintf(__s + iVar7,"{\"iface\":%d,\"wan_ifname\":\"%s\"",iVar6,pcVar3);
      pcVar3 = __s + iVar7 + iVar6;
      pcVar3[1] = ',';
      *pcVar3 = '}';
      pcVar3[2] = '\0';
      iVar7 = iVar7 + iVar6 + 2;
      iVar6 = iVar4;
    } while (iVar4 < iVar1);
  }
LAB_0046bf5c:
  builtin_strncpy(__s + iVar7 + -1,"]} ",4);
  httpd_cgi_ret(param_1,__s,iVar7 + 2,8);
  return;
}

