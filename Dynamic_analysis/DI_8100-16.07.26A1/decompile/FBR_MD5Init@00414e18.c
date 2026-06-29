/* 
 * Function: FBR_MD5Init 
 * Address: 0x414e18 
 * Callers: 0x4150d0(httpd_passwd_md5), 0x415a08(httpd_user_check), 0x415eb0(httpd_send_realm_admin), 0x4162bc(httpd_user_check_cookie), 0x416954(httpd_cgi_user_check), 0x416d14(httpd_cgi_user_check_admin) 
 * Callees:  
 */

void FBR_MD5Init(undefined4 *param_1)

{
  param_1[5] = 0x30325476;
  param_1[2] = 0x87452301;
  param_1[3] = 0xcfcdab89;
  param_1[4] = 0x28badcfe;
  param_1[1] = 0;
  *param_1 = 0;
  return;
}

