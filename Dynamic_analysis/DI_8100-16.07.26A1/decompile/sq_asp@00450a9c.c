/* 
 * Function: sq_asp 
 * Address: 0x450a9c 
 * Callers:  
 * Callees: 0x40cca0(httpd_get_parm), 0x40f5f4(httpd_cgi_ret), 0x44ffd8(sq_file_del_fun) 
 */

void sq_asp(undefined4 param_1)

{
  char *__s1;
  int iVar1;
  undefined4 local_408;
  undefined4 local_404;
  undefined4 local_400;
  undefined4 local_3fc;
  undefined1 local_3f8;
  
  __s1 = (char *)httpd_get_parm(param_1,&DAT_0057e6f4);
  if (__s1 != (char *)0x0) {
    iVar1 = strcmp(__s1,"del");
    if (iVar1 == 0) {
      sq_file_del_fun();
      jhl_parm_set("sq_file","");
      flash_sq_file_set(0,1);
      jhl_parm_commit_real();
      local_408 = 0x7465727b;
      local_3f8 = 0;
      local_404 = 0x6d2c303a;
      local_400 = 0x273a6773;
      local_3fc = 0x7d276b6f;
      httpd_cgi_ret(param_1,&local_408,0x10,4);
      return;
    }
  }
  local_408 = 0x7465727b;
  local_3f8 = 0;
  local_404 = 0x6d2c303a;
  local_400 = 0x273a6773;
  local_3fc = 0x7d276b6f;
  httpd_cgi_ret(param_1,&local_408,0x10,4);
  return;
}

