/* 
 * Function: mail_firewall_data 
 * Address: 0x45e328 
 * Callers: 0x45e3b4(FUN_0045e3b4) 
 * Callees: 0x40f5f4(httpd_cgi_ret) 
 */

void mail_firewall_data(undefined4 param_1)

{
  char *pcVar1;
  int iVar2;
  char acStack_1390 [5000];
  
  pcVar1 = (char *)nvram_get("mail_firewall_rules");
  if (pcVar1 == (char *)0x0) {
    pcVar1 = "";
  }
  iVar2 = sprintf(acStack_1390,"{\"all\":\"%s\"}",pcVar1);
  httpd_cgi_ret(param_1,acStack_1390,iVar2,4);
  return;
}

