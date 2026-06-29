/* 
 * Function: upgrade_filter_auto_data 
 * Address: 0x459ad4 
 * Callers:  
 * Callees: 0x40f5f4(httpd_cgi_ret) 
 */

void upgrade_filter_auto_data(undefined4 param_1)

{
  char *pcVar1;
  char *pcVar2;
  undefined2 *puVar3;
  char *pcVar4;
  char *pcVar5;
  int iVar6;
  undefined4 uVar7;
  int iVar8;
  char acStack_218 [512];
  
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
  iVar6 = sprintf(acStack_218,
                  "{tzktime:\'%s\',tzkname:\'%s\',enable:\'%s\',time:\'%s\',status:\'%s\'",pcVar1,
                  pcVar2,puVar3,pcVar4,pcVar5);
  uVar7 = jhl_nv_get_def("nf_dxtong");
  iVar8 = sprintf(acStack_218 + iVar6,",nf_dxtong:\'%s\'",uVar7);
  iVar6 = iVar6 + iVar8;
  acStack_218[iVar6] = '}';
  acStack_218[iVar6 + 1] = '\0';
  httpd_cgi_ret(param_1,acStack_218,iVar6 + 1,4);
  return;
}

