/* 
 * Function: mail_white_list_data 
 * Address: 0x45e77c 
 * Callers: 0x45e83c(FUN_0045e83c) 
 * Callees: 0x40f5f4(httpd_cgi_ret) 
 */

void mail_white_list_data(undefined4 param_1)

{
  char *pcVar1;
  undefined2 *puVar2;
  int iVar3;
  char acStack_1398 [5000];
  
  pcVar1 = (char *)nvram_get("mail_white_list_rules");
  if (pcVar1 == (char *)0x0) {
    pcVar1 = "";
  }
  puVar2 = (undefined2 *)nvram_get("mail_white_list_en");
  if (puVar2 == (undefined2 *)0x0) {
    puVar2 = &DAT_00584bf0;
  }
  iVar3 = sprintf(acStack_1398,"{\"en\":\"%s\",\"all\":\"%s\"}",puVar2,pcVar1);
  httpd_cgi_ret(param_1,acStack_1398,iVar3,4);
  return;
}

