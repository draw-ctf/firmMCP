/* 
 * Function: jhl_httpd_reset_user 
 * Address: 0x413264 
 * Callers: 0x413b14(main), 0x419514(webgl_asp), 0x4198ac(huser_asp), 0x454788(radius_asp) 
 * Callees: 0x412d6c(set_jhttpd_info) 
 */

void jhl_httpd_reset_user(void)

{
  set_jhttpd_info(gl_httpd_user,gl_httpd_password,&gl_httpd_port,gl_httpd_admin,gl_httpd_adminpwd,
                  &gl_httpd_tggl_port);
  return;
}

