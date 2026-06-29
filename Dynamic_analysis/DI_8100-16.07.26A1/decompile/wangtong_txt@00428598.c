/* 
 * Function: wangtong_txt 
 * Address: 0x428598 
 * Callers:  
 * Callees:  
 */

void wangtong_txt(int param_1)

{
  int iVar1;
  undefined4 uStack_e0;
  undefined4 uStack_dc;
  undefined4 uStack_d8;
  undefined4 uStack_d4;
  undefined4 uStack_d0;
  undefined4 uStack_cc;
  undefined4 auStack_18 [2];
  
  iVar1 = read_file_buf("/etc/mrcl/wangtong.txt",auStack_18);
  if (-1 < iVar1) {
    *(uint *)(param_1 + 0x10) = *(uint *)(param_1 + 0x10) & 0xfffffffd;
    httpd_send_mime_file(param_1,"application/binary-file",auStack_18[0]);
    return;
  }
  if (iVar1 == -3) {
    uStack_e0 = 0xb3cdb5cf;
    uStack_dc = 0xedb4f6b3;
    uStack_d4 = 0xd6b7a8b7;
    uStack_d0 = 0xdac4e4c5;
    uStack_cc = 0x21e6b4;
    uStack_d8 = 0xdece203a;
    iVar1 = 0x17;
  }
  else if (iVar1 == -2) {
    iVar1 = sprintf((char *)&uStack_e0,&DAT_00580a10,"/etc/mrcl/wangtong.txt");
  }
  else {
    uStack_d8 = 0x21fbc3;
    uStack_e0 = 0xd0d3bbc3;
    uStack_dc = 0xfebcc4ce;
    iVar1 = 0xb;
  }
  httpd_cgi_ret(param_1,&uStack_e0,iVar1,4);
  return;
}

