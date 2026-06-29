/* 
 * Function: FUN_00450bfc 
 * Address: 0x450bfc 
 * Callers:  
 * Callees: 0x40f5f4(httpd_cgi_ret) 
 */

void FUN_00450bfc(undefined4 param_1)

{
  undefined4 local_408;
  undefined4 local_404;
  undefined4 local_400;
  undefined4 local_3fc;
  undefined4 local_3f8;
  undefined4 local_3f4;
  undefined4 local_3f0;
  
  jhl_parm_commit_real();
  local_408 = 0x7465727b;
  local_404 = 0x652c303a;
  local_3fc = 0xfdcaceb2;
  local_3f0 = 0x7d2721;
  local_400 = 0x273a7272;
  local_3f8 = 0xe6b4a3b1;
  local_3f4 = 0xa6b9c9b3;
  httpd_cgi_ret(param_1,&local_408,0x1b,4);
  return;
}

