/* 
 * Function: dns_group_data 
 * Address: 0x46f320 
 * Callers: 0x46f484(dns_group_asp), 0x46fcb4(dns_member_asp) 
 * Callees: 0x40f5f4(httpd_cgi_ret) 
 */

void dns_group_data(undefined4 param_1)

{
  char *pcVar1;
  int iVar2;
  uint uVar3;
  uint uVar4;
  char acStack_19010 [102400];
  
  pcVar1 = (char *)nvram_get("dns_group");
  if (pcVar1 == (char *)0x0) {
    pcVar1 = " ";
    iVar2 = nvram_get("dns_member");
  }
  else {
    iVar2 = nvram_get("dns_member");
  }
  if (iVar2 != 0) {
    uVar3 = snprintf(acStack_19010,0x19000,"{dns:\'%s\',all:\'%s\'}",pcVar1,iVar2);
    uVar4 = 0x18fff;
    if (uVar3 < 0x19000) {
      uVar4 = uVar3;
    }
    httpd_cgi_ret(param_1,acStack_19010,uVar4,4);
    return;
  }
  uVar3 = snprintf(acStack_19010,0x19000,"{dns:\'%s\',all:\'%s\'}",pcVar1,"");
  uVar4 = 0x18fff;
  if (uVar3 < 0x19000) {
    uVar4 = uVar3;
  }
  httpd_cgi_ret(param_1,acStack_19010,uVar4,4);
  return;
}

