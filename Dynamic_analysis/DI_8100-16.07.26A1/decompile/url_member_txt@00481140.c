/* 
 * Function: url_member_txt 
 * Address: 0x481140 
 * Callers:  
 * Callees: 0x40f5f4(httpd_cgi_ret), 0x4117d8(httpd_send_mime_file), 0x413330(mem_malloc), 0x480f48(url_member_get_file) 
 */

void url_member_txt(int param_1)

{
  int iVar1;
  undefined4 uVar2;
  undefined4 local_110;
  undefined4 local_10c;
  undefined4 local_108;
  undefined4 local_104;
  undefined4 local_100;
  undefined4 local_fc;
  
  iVar1 = mem_malloc(0x100000);
  if (iVar1 != 0) {
    uVar2 = url_member_get_file(iVar1,0x100000);
    *(uint *)(param_1 + 0x10) = *(uint *)(param_1 + 0x10) & 0xfffffffd;
    httpd_send_mime_file(param_1,"application/binary-file",iVar1,uVar2);
    return;
  }
  local_108 = 0xdece203a;
  local_104 = 0xd6b7a8b7;
  local_fc = 0x21e6b4;
  local_10c = 0xedb4f6b3;
  local_110 = 0xb3cdb5cf;
  local_100 = 0xdac4e4c5;
  httpd_cgi_ret(param_1,&local_110,0x17,4);
  return;
}

