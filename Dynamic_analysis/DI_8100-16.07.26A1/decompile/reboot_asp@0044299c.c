/* 
 * Function: reboot_asp 
 * Address: 0x44299c 
 * Callers:  
 * Callees: 0x40f5f4(httpd_cgi_ret), 0x42b73c(jhl_gl_reboot_timer), 0x46a858(user_opt_log_add) 
 */

void reboot_asp(undefined4 param_1)

{
  char local_208 [4];
  char local_204 [4];
  char local_200 [4];
  char local_1fc [4];
  char local_1f8 [496];
  
  user_opt_log_add(param_1,&DAT_0058462c);
  local_208[0] = '/';
  local_208[1] = 'u';
  local_208[2] = 'p';
  local_208[3] = 'g';
  local_1f8[0] = 'm';
  local_1f8[1] = '\0';
  local_204[0] = 'r';
  local_204[1] = 'a';
  local_204[2] = 'd';
  local_204[3] = 'e';
  local_200[0] = '_';
  local_200[1] = 'i';
  local_200[2] = 'n';
  local_200[3] = 'f';
  local_1fc[0] = 'o';
  local_1fc[1] = '.';
  local_1fc[2] = 'h';
  local_1fc[3] = 't';
  jhl_gl_reboot_timer(2000);
  httpd_cgi_ret(param_1,local_208,0,2);
  return;
}

