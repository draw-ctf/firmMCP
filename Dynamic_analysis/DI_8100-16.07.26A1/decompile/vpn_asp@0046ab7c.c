/* 
 * Function: vpn_asp 
 * Address: 0x46ab7c 
 * Callers:  
 * Callees: 0x40f5f4(httpd_cgi_ret), 0x41b77c(jhl_web_save_parms) 
 */

void vpn_asp(undefined4 param_1)

{
  int iVar1;
  int iVar2;
  undefined4 local_d8;
  undefined4 local_d4;
  undefined4 local_d0;
  undefined4 local_cc;
  undefined4 local_c8;
  undefined1 local_c4;
  
  iVar1 = jhl_web_save_parms(param_1,pptp_parms,1);
  if (iVar1 != 0) {
    jhl_stop_pptpd_srv();
    jhl_start_pptpd_srv();
  }
  iVar2 = jhl_web_save_parms(param_1,l2tp_parms,1);
  if (iVar2 == 0) {
    if (iVar1 != 0) {
      jhl_setwanxx();
    }
  }
  else {
    jhl_stop_l2tpd_srv();
    jhl_start_l2tpd_srv();
    jhl_setwanxx();
  }
  jhl_parm_commit();
  local_d8 = 0x6572227b;
  local_d4 = 0x303a2274;
  local_cc = 0x223a2267;
  local_c4 = 0;
  local_d0 = 0x736d222c;
  local_c8 = 0x7d226b6f;
  httpd_cgi_ret(param_1,&local_d8,0x14,4);
  return;
}

