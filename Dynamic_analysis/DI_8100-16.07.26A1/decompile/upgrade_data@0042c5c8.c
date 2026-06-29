/* 
 * Function: upgrade_data 
 * Address: 0x42c5c8 
 * Callers:  
 * Callees: 0x40f5f4(httpd_cgi_ret) 
 */

void upgrade_data(undefined4 param_1)

{
  char *pcVar1;
  undefined2 *puVar2;
  undefined2 *puVar3;
  char *pcVar4;
  int iVar5;
  undefined2 *puVar6;
  char *pcVar7;
  char acStack_840 [2048];
  undefined1 auStack_40 [28];
  undefined4 local_24;
  
  memset(acStack_840,0,0x800);
  get_memory(auStack_40);
  pcVar1 = (char *)nvram_get("upgrade_version_name");
  pcVar7 = "";
  if (pcVar1 != (char *)0x0) {
    pcVar7 = pcVar1;
  }
  puVar2 = (undefined2 *)nvram_get("backup_firmware_status");
  if (puVar2 == (undefined2 *)0x0) {
    puVar2 = &DAT_00584bf0;
  }
  puVar3 = (undefined2 *)nvram_get("upgrade_auto_en");
  puVar6 = &DAT_00584bf0;
  if (puVar3 != (undefined2 *)0x0) {
    puVar6 = puVar3;
  }
  pcVar4 = (char *)nvram_get("upgrade_auto_time");
  pcVar1 = "";
  if (pcVar4 != (char *)0x0) {
    pcVar1 = pcVar4;
  }
  pcVar4 = (char *)nvram_get("upgrade_auto_info");
  if (pcVar4 == (char *)0x0) {
    pcVar4 = "";
  }
  iVar5 = sprintf(acStack_840,
                  "{jffs2_on:\'0\' ,totalfreeram:%u ,vtm:\'%s\' ,version:\'%s%s%s  R(%s)\',tmp_version:\'%s\',back_show:\'%s\',back_state:\'%s\',upgrade_auto_en:\'%s\',upgrade_auto_time:\'%s\',upgrade_auto_info:\'%s\'}"
                  ,local_24,tomato_buildtime,"DI-8100-","",wayos_version,wys_svn_info,pcVar7,
                  &DAT_00584bf0,puVar2,puVar6,pcVar1,pcVar4);
  httpd_cgi_ret(param_1,acStack_840,iVar5,4);
  return;
}

