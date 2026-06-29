/* 
 * Function: FUN_0043ac34 
 * Address: 0x43ac34 
 * Callers:  
 * Callees: 0x40cca0(httpd_get_parm), 0x40f5f4(httpd_cgi_ret), 0x43aaac(ddos_fy_black_list) 
 */

void FUN_0043ac34(undefined4 param_1)

{
  char *pcVar1;
  int iVar2;
  undefined2 *puVar3;
  undefined4 uVar4;
  uint uVar5;
  uint uVar6;
  char acStack_19038 [102400];
  undefined4 local_38;
  undefined4 local_34;
  undefined4 local_30;
  undefined4 local_2c;
  undefined4 local_28;
  
  local_28 = 0;
  local_38 = 0;
  local_34 = 0;
  local_30 = 0;
  local_2c = 0;
  pcVar1 = (char *)httpd_get_parm(param_1,"fy_type");
  if (pcVar1 == (char *)0x0) {
    iVar2 = atoi("0");
    puVar3 = (undefined2 *)jhl_nv_get_def("ddos_fy_en");
  }
  else {
    iVar2 = atoi(pcVar1);
    puVar3 = (undefined2 *)jhl_nv_get_def("ddos_fy_en");
  }
  if (puVar3 == (undefined2 *)0x0) {
    puVar3 = &DAT_00584bf0;
    sprintf((char *)&local_38,"ddos_fy_rule%d",iVar2);
    pcVar1 = (char *)jhl_nv_get_def(&local_38);
  }
  else {
    sprintf((char *)&local_38,"ddos_fy_rule%d",iVar2);
    pcVar1 = (char *)jhl_nv_get_def(&local_38);
  }
  if (pcVar1 == (char *)0x0) {
    pcVar1 = "0|2|1000|10";
  }
  uVar4 = jhl_nv_get_def("ddos_fy_maclist");
  uVar5 = snprintf(acStack_19038,0x19000,
                   "{\"fy_en\":\"%s\",\"fy_rule\":\"%s\",\"maclist\":\"%s\",\"all\":\"",puVar3,
                   pcVar1,uVar4);
  if (0x18fff < uVar5) {
    uVar5 = 0x18fff;
  }
  iVar2 = ddos_fy_black_list(acStack_19038 + uVar5,0x19000 - uVar5);
  uVar6 = snprintf(acStack_19038 + uVar5 + iVar2,0x19000,"\"}");
  if (0x18fff < uVar6) {
    uVar6 = 0x18fff;
  }
  httpd_cgi_ret(param_1,acStack_19038,uVar5 + iVar2 + uVar6,4);
  return;
}

