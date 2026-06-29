/* 
 * Function: FUN_0044aec4 
 * Address: 0x44aec4 
 * Callers:  
 * Callees: 0x40cca0(httpd_get_parm), 0x40f5f4(httpd_cgi_ret) 
 */

void FUN_0044aec4(undefined4 param_1)

{
  int iVar1;
  undefined4 local_408;
  undefined4 local_404;
  undefined4 local_400;
  undefined4 local_3fc;
  undefined1 local_3f8;
  
  iVar1 = httpd_get_parm(param_1,&DAT_0058542c);
  if (iVar1 != 0) {
    jhl_parm_set("rzglLx",iVar1);
    jhl_parm_commit();
    local_408 = 0x7465727b;
    local_404 = 0x6d2c303a;
    local_3fc = 0x7d276b6f;
    local_3f8 = 0;
    local_400 = 0x273a6773;
    httpd_cgi_ret(param_1,&local_408,0x10,4);
    return;
  }
  jhl_parm_set("rzglLx"," ");
  jhl_parm_commit();
  local_408 = 0x7465727b;
  local_404 = 0x6d2c303a;
  local_3fc = 0x7d276b6f;
  local_3f8 = 0;
  local_400 = 0x273a6773;
  httpd_cgi_ret(param_1,&local_408,0x10,4);
  return;
}

