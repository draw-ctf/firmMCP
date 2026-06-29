/* 
 * Function: wx_mode_asp 
 * Address: 0x46a0e0 
 * Callers:  
 * Callees: 0x40cca0(httpd_get_parm), 0x40f5f4(httpd_cgi_ret) 
 */

void wx_mode_asp(undefined4 param_1)

{
  int iVar1;
  int iVar2;
  undefined4 local_210;
  undefined4 local_20c;
  undefined4 local_208;
  undefined4 local_204;
  undefined4 local_200;
  undefined1 local_1fc;
  
  iVar1 = httpd_get_parm(param_1,"mode");
  iVar2 = httpd_get_parm(param_1,&DAT_0057fcd0);
  if (iVar2 != 0) {
    nvram_set("dhcp_type",iVar2);
  }
  if (iVar1 == 0) {
    if (iVar2 == 0) {
      local_210 = 0x6572227b;
      local_1fc = 0;
      local_20c = 0x303a2274;
      local_208 = 0x736d222c;
      local_204 = 0x223a2267;
      local_200 = 0x7d226b6f;
      httpd_cgi_ret(param_1,&local_210,0x14,4);
      return;
    }
  }
  else {
    nvram_set("rt_wlan_ap_mode_t",iVar1);
  }
  jhl_parm_commit();
  local_210 = 0x6572227b;
  local_1fc = 0;
  local_20c = 0x303a2274;
  local_208 = 0x736d222c;
  local_204 = 0x223a2267;
  local_200 = 0x7d226b6f;
  httpd_cgi_ret(param_1,&local_210,0x14,4);
  return;
}

