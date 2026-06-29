/* 
 * Function: tgfile_asp 
 * Address: 0x426ae4 
 * Callers:  
 * Callees: 0x40cca0(httpd_get_parm), 0x40f5f4(httpd_cgi_ret) 
 */

void tgfile_asp(undefined4 param_1)

{
  int iVar1;
  undefined4 local_88;
  undefined4 local_84;
  undefined2 local_80;
  
  iVar1 = httpd_get_parm(param_1,&DAT_00580a00);
  if (iVar1 != 0) {
    sprintf((char *)&local_88,"notify_htm_%s",iVar1);
    nvram_unset(&local_88);
  }
  local_80 = 0x7d;
  local_88 = 0x6572227b;
  local_84 = 0x303a2274;
  httpd_cgi_ret(param_1,&local_88,9,4);
  return;
}

