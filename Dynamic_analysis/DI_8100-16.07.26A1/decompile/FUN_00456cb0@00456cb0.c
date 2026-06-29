/* 
 * Function: FUN_00456cb0 
 * Address: 0x456cb0 
 * Callers:  
 * Callees: 0x40cca0(httpd_get_parm), 0x40f5f4(httpd_cgi_ret) 
 */

void FUN_00456cb0(undefined4 param_1)

{
  int iVar1;
  undefined4 local_410;
  undefined4 local_40c;
  undefined4 local_408;
  undefined4 local_404;
  undefined1 local_400;
  
  iVar1 = httpd_get_parm(param_1,"wysLanguage");
  if (iVar1 != 0) {
    jhl_parm_set("wysLanguage",iVar1);
  }
  jhl_parm_commit();
  local_410 = 0x7465727b;
  local_40c = 0x6d2c303a;
  local_404 = 0x7d276b6f;
  local_400 = 0;
  local_408 = 0x273a6773;
  httpd_cgi_ret(param_1,&local_410,0x10,4);
  return;
}

