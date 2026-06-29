/* 
 * Function: errinfo_asp 
 * Address: 0x44d5d0 
 * Callers:  
 * Callees: 0x40f5f4(httpd_cgi_ret) 
 */

void errinfo_asp(undefined4 param_1)

{
  char local_13a0 [2];
  char local_139e;
  undefined *local_18;
  undefined *local_14;
  undefined *local_10;
  undefined4 local_c;
  
  local_18 = PTR_DAT_005d4960;
  local_c = DAT_005d496c;
  local_14 = PTR_s_errinfo_005d4964;
  local_10 = PTR_s_erase_005d4968;
  _eval(&local_18,0,0,0);
  local_13a0[0] = '{';
  local_13a0[1] = '}';
  local_139e = '\0';
  httpd_cgi_ret(param_1,local_13a0,2,4);
  return;
}

