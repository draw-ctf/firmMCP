/* 
 * Function: dlink_sys_log_asp 
 * Address: 0x4534d8 
 * Callers:  
 * Callees: 0x40f5f4(httpd_cgi_ret) 
 */

void dlink_sys_log_asp(undefined4 param_1)

{
  int iVar1;
  int iVar2;
  undefined4 local_78 [26];
  
  log_del_file_all("/var/log/messages");
  iVar1 = 1;
  do {
    iVar2 = iVar1 + 1;
    del_log_data(iVar1);
    iVar1 = iVar2;
  } while (iVar2 < 0x21);
  local_78[0] = 0x5d205b;
  httpd_cgi_ret(param_1,local_78,3,4);
  return;
}

