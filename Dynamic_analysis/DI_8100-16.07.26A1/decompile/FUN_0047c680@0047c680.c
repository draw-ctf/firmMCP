/* 
 * Function: FUN_0047c680 
 * Address: 0x47c680 
 * Callers:  
 * Callees: 0x40f5f4(httpd_cgi_ret) 
 */

void FUN_0047c680(undefined4 param_1)

{
  undefined4 local_220;
  undefined4 local_21c;
  undefined4 local_218;
  undefined4 local_214;
  undefined1 local_210;
  undefined *local_20;
  undefined *local_1c;
  undefined *local_18;
  undefined *local_14;
  undefined4 local_10;
  
  local_20 = PTR_s_iwpriv_005d4cb8;
  local_10 = DAT_005d4cc8;
  local_18 = PTR_s_set_005d4cc0;
  local_1c = PTR_DAT_005d4cbc;
  local_14 = PTR_s_SiteSurvey__005d4cc4;
  _eval(&local_20,0,0,0);
  sleep(3);
  local_220 = 0x7465727b;
  local_21c = 0x6d2c303a;
  local_214 = 0x7d276b6f;
  local_210 = 0;
  local_218 = 0x273a6773;
  httpd_cgi_ret(param_1,&local_220,0x10,4);
  return;
}

