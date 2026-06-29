/* 
 * Function: usernamedown_asp 
 * Address: 0x44f308 
 * Callers:  
 * Callees: 0x40cca0(httpd_get_parm), 0x40f5f4(httpd_cgi_ret), 0x449070(user_data), 0x44b854(namedown_set) 
 */

void usernamedown_asp(undefined4 param_1)

{
  int iVar1;
  char local_208 [4];
  char local_204 [4];
  char local_200 [4];
  char local_1fc [4];
  char local_1f8 [4];
  char local_1f4 [492];
  
  iVar1 = httpd_get_parm(param_1,"name");
  if (iVar1 == 0) {
    local_1f4[0] = '}';
    local_1f4[1] = '\0';
    local_200[0] = 'e';
    local_200[1] = 'r';
    local_200[2] = ' ';
    local_200[3] = 'n';
    local_1fc[0] = 'a';
    local_1fc[1] = 'm';
    local_1fc[2] = 'e';
    local_1fc[3] = ' ';
    local_208[0] = '{';
    local_208[1] = 'e';
    local_208[2] = 'r';
    local_208[3] = 'r';
    local_204[0] = ':';
    local_204[1] = '\'';
    local_204[2] = 'u';
    local_204[3] = 's';
    local_1f8[0] = 'e';
    local_1f8[1] = 'r';
    local_1f8[2] = 'r';
    local_1f8[3] = '\'';
    httpd_cgi_ret(param_1,local_208,0x15,4);
  }
  else {
    namedown_set(iVar1);
    user_data(param_1);
  }
  return;
}

