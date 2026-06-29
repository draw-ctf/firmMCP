/* 
 * Function: ip_group_data 
 * Address: 0x439974 
 * Callers: 0x439a18(ip_group_asp) 
 * Callees: 0x40f5f4(httpd_cgi_ret) 
 */

void ip_group_data(undefined4 param_1)

{
  char *pcVar1;
  int iVar2;
  char acStack_19008 [102400];
  
  pcVar1 = (char *)nvram_get("ip_group");
  if (pcVar1 == (char *)0x0) {
    pcVar1 = "";
  }
  iVar2 = sprintf(acStack_19008,"{all:\'%s\'}",pcVar1);
  httpd_cgi_ret(param_1,acStack_19008,iVar2,8);
  return;
}

