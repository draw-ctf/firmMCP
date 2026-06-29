/* 
 * Function: wx_mode_data 
 * Address: 0x46a020 
 * Callers:  
 * Callees: 0x40f5f4(httpd_cgi_ret) 
 */

void wx_mode_data(undefined4 param_1)

{
  int iVar1;
  undefined4 uVar2;
  char acStack_210 [512];
  
  iVar1 = nvram_get("rt_wlan_ap_mode_t");
  if (iVar1 == 0) {
    iVar1 = jhl_nv_get_def("rt_wlan_ap_mode");
  }
  uVar2 = jhl_nv_get_def("dhcp_type");
  iVar1 = sprintf(acStack_210,"{\"mode\":\"%s\",\"dhcp\":\"%s\"}",iVar1,uVar2);
  httpd_cgi_ret(param_1,acStack_210,iVar1,4);
  return;
}

