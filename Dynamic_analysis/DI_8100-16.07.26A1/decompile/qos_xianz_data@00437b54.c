/* 
 * Function: qos_xianz_data 
 * Address: 0x437b54 
 * Callers:  
 * Callees:  
 */

void qos_xianz_data(undefined4 param_1)

{
  char *__s;
  char *pcVar1;
  undefined4 uVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  char acStack_80 [2];
  char cStack_7e;
  char acStack_60 [64];
  
  memset(acStack_60,0,0x40);
  __s = (char *)mem_malloc(0x100000);
  if (__s != (char *)0x0) {
    snprintf(acStack_60,0x40,"sqos_%s",&DAT_005835d0);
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
      if ((pcVar1 == (char *)0x0) || (iVar3 = strcmp(pcVar1,"off"), iVar3 != 0)) {
        iVar3 = sprintf(__s + iVar6,"{\"iface\":%d},",iVar5);
        iVar6 = iVar6 + iVar3;
      }
      iVar5 = iVar5 + 1;
    } while (iVar5 < 0x14);
    (__s + iVar6 + -1)[1] = '\0';
    __s[iVar6 + -1] = ']';
    (__s + iVar6)[1] = '\0';
    __s[iVar6] = '}';
    httpd_cgi_ret(param_1,__s,iVar6 + 1,8);
    return;
  }
  acStack_80[0] = '{';
  acStack_80[1] = '}';
  cStack_7e = '\0';
  httpd_cgi_ret(param_1,acStack_80,2,4);
  return;
}

