/* 
 * Function: auto_reboot_asp 
 * Address: 0x42a180 
 * Callers:  
 * Callees: 0x40cca0(httpd_get_parm) 
 */

void auto_reboot_asp(undefined4 param_1)

{
  bool bVar1;
  undefined4 uVar2;
  undefined4 uVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  char acStack_90 [104];
  
  iVar4 = httpd_get_parm(param_1,"enable");
  iVar5 = httpd_get_parm(param_1,"time");
  bVar1 = false;
  if (iVar4 != 0) {
    iVar6 = nvram_match_def("auto_reboot_enable",iVar4);
    bVar1 = iVar6 == 0;
    if (bVar1) {
      nvram_set("auto_reboot_enable",iVar4);
    }
  }
  if ((iVar5 == 0) || (iVar4 = nvram_match_def("auto_reboot_time",iVar5), iVar4 != 0)) {
    if (!bVar1) goto auto_reboot_data;
  }
  else {
    nvram_set("auto_reboot_time",iVar5);
  }
  jhl_parm_commit();
  start_auto_reboot(0);
auto_reboot_data:
  memset(acStack_90,0,0x80);
  uVar2 = jhl_nv_get_def("auto_reboot_enable");
  uVar3 = jhl_nv_get_def("auto_reboot_time");
  iVar4 = sprintf(acStack_90,"{\"enable\":\"%s\",\"time\":\"%s\",\"display\":\"%d\"",uVar2,uVar3,1);
  acStack_90[iVar4] = '}';
  acStack_90[iVar4 + 1] = '\0';
  httpd_cgi_ret(param_1,acStack_90,iVar4 + 1,4);
  return;
}

