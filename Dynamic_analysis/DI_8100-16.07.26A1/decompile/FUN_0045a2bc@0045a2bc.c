/* 
 * Function: FUN_0045a2bc 
 * Address: 0x45a2bc 
 * Callers:  
 * Callees: 0x40f5f4(httpd_cgi_ret) 
 */

void FUN_0045a2bc(undefined4 param_1)

{
  char *pcVar1;
  char *pcVar2;
  undefined2 *puVar3;
  char *pcVar4;
  char *pcVar5;
  char *pcVar6;
  int iVar7;
  char acStack_220 [512];
  
  pcVar1 = (char *)nvram_get("tzk_time");
  if (pcVar1 == (char *)0x0) {
    pcVar1 = "";
  }
  pcVar2 = (char *)nvram_get("tzk_name");
  if (pcVar2 == (char *)0x0) {
    pcVar2 = "3.045";
  }
  puVar3 = (undefined2 *)nvram_get("filter_auto_upgrade_enable");
  if (puVar3 == (undefined2 *)0x0) {
    puVar3 = &DAT_00584bf0;
  }
  pcVar4 = (char *)nvram_get("filter_auto_upgrade_time");
  if (pcVar4 == (char *)0x0) {
    pcVar4 = "1;01:00-01:00";
  }
  pcVar5 = (char *)nvram_get("tzk_state");
  if (pcVar5 == (char *)0x0) {
    pcVar5 = "";
  }
  pcVar6 = (char *)nvram_get("tzk_upgrade_info");
  if (pcVar6 == (char *)0x0) {
    pcVar6 = "";
  }
  iVar7 = sprintf(acStack_220,
                  "{\"tzktime\":\"%s\",\"tzkname\":\"%s\",\"enable\":\"%s\",\"time\":\"%s\",\"status\":\"%s\",\"tzk_upgrade_info\":\"%s\"}"
                  ,pcVar1,pcVar2,puVar3,pcVar4,pcVar5,pcVar6);
  httpd_cgi_ret(param_1,acStack_220,iVar7,4);
  return;
}

