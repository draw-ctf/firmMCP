/* 
 * Function: FUN_0042e280 
 * Address: 0x42e280 
 * Callers:  
 * Callees: 0x40f5f4(httpd_cgi_ret) 
 */

void FUN_0042e280(undefined4 param_1)

{
  char *pcVar1;
  char *pcVar2;
  char *pcVar3;
  char *pcVar4;
  uint uVar5;
  uint uVar6;
  char acStack_418 [1024];
  
  memset(acStack_418,0,0x400);
  pcVar1 = (char *)nvram_get("time_upgrade_en");
  if (pcVar1 == (char *)0x0) {
    pcVar1 = "";
  }
  pcVar2 = (char *)nvram_get("time_upgrade_bb");
  if (pcVar2 == (char *)0x0) {
    pcVar2 = "";
  }
  pcVar3 = (char *)nvram_get("time_upgrade_path");
  if (pcVar3 == (char *)0x0) {
    pcVar3 = "";
  }
  pcVar4 = (char *)nvram_get("time_upgrade_time");
  if (pcVar4 == (char *)0x0) {
    pcVar4 = "";
  }
  uVar5 = snprintf(acStack_418,0x3ff,
                   "{\"vtm\":\"%s\",\"version\":\"%s%s  R(%s)\",\"time_upgrade_en\":\"%s\",\"time_upgrade_bb\":\"%s\",\"time_upgrade_path\":\"%s\",\"time\":\"%s\"}"
                   ,tomato_buildtime,"DI-8100-",wayos_version,wys_svn_info,pcVar1,pcVar2,pcVar3,
                   pcVar4);
  uVar6 = 0x3fe;
  if (uVar5 < 0x3ff) {
    uVar6 = uVar5;
  }
  httpd_cgi_ret(param_1,acStack_418,uVar6,4);
  return;
}

