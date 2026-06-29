/* 
 * Function: FUN_00425b40 
 * Address: 0x425b40 
 * Callers:  
 * Callees: 0x40cca0(httpd_get_parm), 0x40f5f4(httpd_cgi_ret), 0x4117d8(httpd_send_mime_file), 0x425a84(read_file_buf) 
 */

void FUN_00425b40(int param_1)

{
  undefined4 uVar1;
  int iVar2;
  undefined4 local_e0;
  undefined4 local_dc;
  undefined4 local_d8;
  undefined4 local_d4;
  undefined4 local_d0;
  undefined4 local_cc;
  undefined4 local_18 [2];
  
  uVar1 = httpd_get_parm(param_1,&DAT_00580a00);
  iVar2 = read_file_buf(uVar1,local_18);
  if (-1 < iVar2) {
    *(uint *)(param_1 + 0x10) = *(uint *)(param_1 + 0x10) & 0xfffffffd;
    httpd_send_mime_file(param_1,"application/binary-file",local_18[0],iVar2);
    return;
  }
  if (iVar2 == -3) {
    local_cc = 0x21e6b4;
    local_d4 = 0xd6b7a8b7;
    local_e0 = 0xb3cdb5cf;
    local_dc = 0xedb4f6b3;
    local_d8 = 0xdece203a;
    local_d0 = 0xdac4e4c5;
    iVar2 = 0x17;
  }
  else if (iVar2 == -2) {
    iVar2 = sprintf((char *)&local_e0,&DAT_00580a10,uVar1);
  }
  else {
    local_dc = 0xfebcc4ce;
    local_d8 = 0x21fbc3;
    local_e0 = 0xd0d3bbc3;
    iVar2 = 0xb;
  }
  httpd_cgi_ret(param_1,&local_e0,iVar2,4);
  return;
}

