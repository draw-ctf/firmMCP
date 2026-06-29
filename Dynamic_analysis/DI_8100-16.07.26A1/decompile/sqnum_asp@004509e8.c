/* 
 * Function: sqnum_asp 
 * Address: 0x4509e8 
 * Callers:  
 * Callees: 0x40cca0(httpd_get_parm), 0x40f5f4(httpd_cgi_ret) 
 */

void sqnum_asp(undefined4 param_1)

{
  int iVar1;
  undefined4 local_408;
  undefined4 local_404;
  undefined4 local_400;
  undefined4 local_3fc;
  undefined4 local_3f8;
  undefined1 local_3f4;
  
  iVar1 = httpd_get_parm(param_1,"num");
  if (iVar1 != 0) {
    sq2_file_send_sq_num(2,iVar1);
  }
  local_408 = 0x6572227b;
  local_404 = 0x303a2274;
  local_3fc = 0x223a2267;
  local_3f4 = 0;
  local_400 = 0x736d222c;
  local_3f8 = 0x7d226b6f;
  httpd_cgi_ret(param_1,&local_408,0x14,4);
  return;
}

