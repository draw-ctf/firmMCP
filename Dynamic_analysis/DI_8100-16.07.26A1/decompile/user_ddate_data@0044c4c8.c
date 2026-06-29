/* 
 * Function: user_ddate_data 
 * Address: 0x44c4c8 
 * Callers:  
 * Callees: 0x40cca0(httpd_get_parm), 0x40f5f4(httpd_cgi_ret) 
 */

void user_ddate_data(undefined4 param_1)

{
  int iVar1;
  char acStack_410 [1024];
  undefined4 local_10;
  undefined4 local_c;
  
  local_10 = 0;
  local_c = 0;
  iVar1 = httpd_get_parm(param_1,"name");
  if (iVar1 != 0) {
    user_get_ddate(iVar1,&local_10,&local_c);
  }
  iVar1 = sprintf(acStack_410,"{tm:%u,login_num:%u}",local_10,local_c);
  httpd_cgi_ret(param_1,acStack_410,iVar1,4);
  return;
}

