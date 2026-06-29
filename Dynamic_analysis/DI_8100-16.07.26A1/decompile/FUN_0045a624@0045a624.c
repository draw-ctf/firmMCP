/* 
 * Function: FUN_0045a624 
 * Address: 0x45a624 
 * Callers:  
 * Callees: 0x40f5f4(httpd_cgi_ret) 
 */

void FUN_0045a624(undefined4 param_1)

{
  undefined2 *puVar1;
  char *pcVar2;
  char *pcVar3;
  int iVar4;
  char acStack_810 [2048];
  
  memset(acStack_810,0,0x800);
  puVar1 = (undefined2 *)nvram_get("upgrade_auto_en");
  if (puVar1 == (undefined2 *)0x0) {
    puVar1 = &DAT_00584bf0;
  }
  pcVar2 = (char *)nvram_get("upgrade_auto_time");
  if (pcVar2 == (char *)0x0) {
    pcVar2 = "";
  }
  pcVar3 = (char *)nvram_get("upgrade_auto_info");
  if (pcVar3 == (char *)0x0) {
    pcVar3 = "";
  }
  iVar4 = sprintf(acStack_810,
                  "{\"upgrade_auto_en\":\"%s\",\"upgrade_auto_time\":\"%s\",\"upgrade_auto_info\":\"%s\"}"
                  ,puVar1,pcVar2,pcVar3);
  httpd_cgi_ret(param_1,acStack_810,iVar4,4);
  return;
}

