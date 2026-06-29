/* 
 * Function: ovpn_def_asp 
 * Address: 0x4264b0 
 * Callers:  
 * Callees: 0x40f5f4(httpd_cgi_ret) 
 */

void ovpn_def_asp(undefined4 param_1)

{
  undefined4 local_268;
  undefined4 local_264;
  undefined4 local_260;
  undefined4 local_25c;
  undefined4 local_258;
  undefined1 local_254;
  undefined *local_68;
  undefined *local_64;
  undefined *local_60;
  undefined *local_5c;
  undefined4 local_58;
  undefined *local_50;
  undefined *local_4c;
  undefined *local_48;
  undefined *local_44;
  undefined4 local_40;
  undefined *local_38;
  undefined *local_34;
  undefined *local_30;
  undefined *local_2c;
  undefined4 local_28;
  undefined *local_20;
  undefined *local_1c;
  undefined *local_18;
  undefined *local_14;
  undefined4 local_10;
  
  local_68 = PTR_DAT_005d4580;
  local_58 = DAT_005d4590;
  local_64 = PTR_DAT_005d4584;
  local_60 = PTR_s__usr_openvpn_ca_crt_005d4588;
  local_5c = PTR_s__etc_openvpn__005d458c;
  _eval(&local_68,0,0,0);
  local_50 = PTR_DAT_005d4594;
  local_40 = DAT_005d45a4;
  local_4c = PTR_DAT_005d4598;
  local_48 = PTR_s__usr_openvpn_dh1024_pem_005d459c;
  local_44 = PTR_s__etc_openvpn__005d45a0;
  _eval(&local_50,0,0,0);
  local_38 = PTR_DAT_005d45a8;
  local_28 = DAT_005d45b8;
  local_34 = PTR_DAT_005d45ac;
  local_30 = PTR_s__usr_openvpn_server_crt_005d45b0;
  local_2c = PTR_s__etc_openvpn__005d45b4;
  _eval(&local_38,0,0,0);
  local_10 = DAT_005d45cc;
  local_20 = PTR_DAT_005d45bc;
  local_1c = PTR_DAT_005d45c0;
  local_18 = PTR_s__usr_openvpn_server_key_005d45c4;
  local_14 = PTR_s__etc_openvpn__005d45c8;
  _eval(&local_20,0,0,0);
  nvram_unset("ovpn_ca_crt");
  nvram_unset("ovpn_dh1024_pem");
  nvram_unset("ovpn_server_crt");
  nvram_unset("ovpn_server_key");
  local_268 = 0x6572227b;
  local_264 = 0x303a2274;
  local_25c = 0x223a2267;
  local_254 = 0;
  local_260 = 0x736d222c;
  local_258 = 0x7d226b6f;
  httpd_cgi_ret(param_1,&local_268,0x14,4);
  return;
}

