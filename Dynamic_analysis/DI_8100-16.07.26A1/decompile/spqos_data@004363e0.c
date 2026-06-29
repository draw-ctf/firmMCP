/* 
 * Function: spqos_data 
 * Address: 0x4363e0 
 * Callers: 0x436680(spqos_asp) 
 * Callees: 0x40f5f4(httpd_cgi_ret), 0x413330(mem_malloc), 0x4322b4(get_wans_data) 
 */

void spqos_data(undefined4 param_1,undefined4 param_2)

{
  char *__s;
  char *pcVar1;
  undefined4 uVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  char local_80 [2];
  char local_7e;
  char acStack_60 [64];
  
  memset(acStack_60,0,0x40);
  __s = (char *)mem_malloc(0x100000);
  if (__s == (char *)0x0) {
    local_80[0] = '{';
    local_80[1] = '}';
    local_7e = '\0';
    httpd_cgi_ret(param_2,local_80,2,4);
    return;
  }
  snprintf(acStack_60,0x40,"sqos_%s",param_1);
  pcVar1 = (char *)nvram_get(acStack_60);
  if (pcVar1 == (char *)0x0) {
    pcVar1 = " ";
  }
  iVar5 = 0;
  uVar2 = get_json_data(pcVar1);
  iVar3 = sprintf(__s,"{\"sqos3\":\"1\",\"all\":\"%s\",\"wans\":",uVar2);
  iVar4 = get_wans_data(__s + iVar3,0x100000 - iVar3);
  iVar6 = iVar3 + iVar4 + 10;
  builtin_strncpy(__s + iVar3 + iVar4,",\"vpns\":[ ",0xb);
  do {
    uVar2 = jhl_vpnget("vpn_proto",iVar5);
    pcVar1 = (char *)nvram_get(uVar2);
    if (pcVar1 == (char *)0x0) {
LAB_00436568:
      iVar3 = sprintf(__s + iVar6,"{\"iface\":%d},",iVar5);
      iVar6 = iVar6 + iVar3;
    }
    else {
      iVar3 = strcmp(pcVar1,"off");
      if (iVar3 != 0) goto LAB_00436568;
    }
    iVar5 = iVar5 + 1;
    if (0x13 < iVar5) {
      (__s + iVar6 + -1)[1] = '\0';
      __s[iVar6 + -1] = ']';
      (__s + iVar6)[1] = '\0';
      __s[iVar6] = '}';
      httpd_cgi_ret(param_2,__s,iVar6 + 1,8);
      return;
    }
  } while( true );
}

