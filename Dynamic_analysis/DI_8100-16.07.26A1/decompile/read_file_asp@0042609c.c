/* 
 * Function: read_file_asp 
 * Address: 0x42609c 
 * Callers:  
 * Callees: 0x40f5f4(httpd_cgi_ret), 0x4117d8(httpd_send_mime_file), 0x425a84(read_file_buf) 
 */

void read_file_asp(int param_1,undefined4 param_2,char *param_3)

{
  int iVar1;
  undefined4 local_e0;
  undefined4 local_dc;
  undefined4 local_d8;
  undefined4 local_d4;
  undefined4 local_d0;
  undefined4 local_cc;
  undefined4 local_18 [2];
  
  if (param_3 == (char *)0x0) {
    param_3 = "application/binary-file";
  }
  iVar1 = read_file_buf(param_2,local_18);
  if (-1 < iVar1) {
    *(uint *)(param_1 + 0x10) = *(uint *)(param_1 + 0x10) & 0xfffffffd;
    httpd_send_mime_file(param_1,param_3,local_18[0]);
    return;
  }
  if (iVar1 == -3) {
    local_e0 = 0xb3cdb5cf;
    local_dc = 0xedb4f6b3;
    local_d4 = 0xd6b7a8b7;
    local_d0 = 0xdac4e4c5;
    local_cc = 0x21e6b4;
    local_d8 = 0xdece203a;
    iVar1 = 0x17;
  }
  else if (iVar1 == -2) {
    iVar1 = sprintf((char *)&local_e0,&DAT_00580a10,param_2);
  }
  else {
    local_d8 = 0x21fbc3;
    local_e0 = 0xd0d3bbc3;
    local_dc = 0xfebcc4ce;
    iVar1 = 0xb;
  }
  httpd_cgi_ret(param_1,&local_e0,iVar1,4);
  return;
}

