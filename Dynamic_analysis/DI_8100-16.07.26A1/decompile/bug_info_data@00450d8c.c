/* 
 * Function: bug_info_data 
 * Address: 0x450d8c 
 * Callers:  
 * Callees: 0x40f5f4(httpd_cgi_ret), 0x450d84(bug_meminfo) 
 */

void bug_info_data(undefined4 param_1)

{
  undefined4 uVar1;
  undefined1 auStack_2808 [10240];
  
  uVar1 = bug_meminfo(auStack_2808,0x2800);
  httpd_cgi_ret(param_1,auStack_2808,uVar1,4);
  return;
}

