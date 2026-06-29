/* 
 * Function: auto_reboot_data 
 * Address: 0x42a098 
 * Callers:  
 * Callees: 0x40f5f4(httpd_cgi_ret) 
 */

void auto_reboot_data(undefined4 param_1)

{
  undefined4 uVar1;
  undefined4 uVar2;
  int iVar3;
  char acStack_90 [128];
  
  memset(acStack_90,0,0x80);
  uVar1 = jhl_nv_get_def("auto_reboot_enable");
  uVar2 = jhl_nv_get_def("auto_reboot_time");
  iVar3 = sprintf(acStack_90,"{\"enable\":\"%s\",\"time\":\"%s\",\"display\":\"%d\"",uVar1,uVar2,1);
  acStack_90[iVar3] = '}';
  acStack_90[iVar3 + 1] = '\0';
  httpd_cgi_ret(param_1,acStack_90,iVar3 + 1,4);
  return;
}

