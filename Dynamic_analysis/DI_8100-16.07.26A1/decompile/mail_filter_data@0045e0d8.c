/* 
 * Function: mail_filter_data 
 * Address: 0x45e0d8 
 * Callers: 0x45e1cc(mail_filter_asp) 
 * Callees: 0x40f5f4(httpd_cgi_ret) 
 */

void mail_filter_data(undefined4 param_1)

{
  undefined2 *puVar1;
  char *pcVar2;
  char *pcVar3;
  int iVar4;
  char acStack_1398 [5000];
  
  puVar1 = (undefined2 *)nvram_get("email_en");
  if (puVar1 == (undefined2 *)0x0) {
    puVar1 = &DAT_00584bf0;
  }
  pcVar2 = (char *)nvram_get("email_to");
  if (pcVar2 == (char *)0x0) {
    pcVar2 = "";
  }
  pcVar3 = (char *)nvram_get("smtp_server");
  if (pcVar3 == (char *)0x0) {
    pcVar3 = "";
  }
  iVar4 = sprintf(acStack_1398,"{\"email_en\":\"%s\",\"email_to\":\"%s\",\"smtp_server\":\"%s\"}",
                  puVar1,pcVar2,pcVar3);
  httpd_cgi_ret(param_1,acStack_1398,iVar4,4);
  return;
}

