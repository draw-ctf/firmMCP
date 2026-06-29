/* 
 * Function: wayosparm_cfg 
 * Address: 0x4421c4 
 * Callers:  
 * Callees: 0x40f5f4(httpd_cgi_ret), 0x4117d8(httpd_send_mime_file), 0x413330(mem_malloc), 0x424a28(do_file) 
 */

void wayosparm_cfg(undefined4 param_1)

{
  int iVar1;
  int iVar2;
  undefined4 uVar3;
  undefined4 local_98;
  undefined4 local_94;
  undefined4 local_90;
  undefined4 local_8c;
  undefined4 local_88;
  undefined4 local_84;
  char cStack_58;
  char acStack_57 [63];
  
  iVar1 = mem_malloc(0x100000);
  if (iVar1 == 0) {
    local_98 = 0xb3cdb5cf;
    local_94 = 0xedb4f6b3;
    local_8c = 0xd6b7a8b7;
    local_84 = 0x21e6b4;
    local_90 = 0xdece203a;
    local_88 = 0xdac4e4c5;
    httpd_cgi_ret(param_1,&local_98,0x17,4);
    return;
  }
  local_98._0_1_ = '/';
  local_98._1_1_ = 't';
  local_98._2_1_ = 'm';
  local_98._3_1_ = 'p';
  local_8c._0_1_ = 'X';
  local_8c._1_1_ = 'X';
  local_8c._2_1_ = 'X';
  local_8c._3_1_ = 'X';
  local_90._0_1_ = 'k';
  local_90._1_1_ = 'u';
  local_90._2_1_ = 'p';
  local_90._3_1_ = 'X';
  local_94._0_1_ = '/';
  local_94._1_1_ = 'b';
  local_94._2_1_ = 'a';
  local_94._3_1_ = 'c';
  local_88 = CONCAT22(local_88._2_2_,0x58);
  mkstemp((char *)&local_98);
  DAT_005d4920 = (char *)&local_98;
  sprintf(&cStack_58,">%s.msg",&local_98);
  _eval(&PTR_s_nvram_005d4918,&cStack_58,0,0);
  iVar2 = f_exists(&local_98);
  if (iVar2 != 0) {
    uVar3 = do_file(&local_98,iVar1,0x100000);
    unlink((char *)&local_98);
    unlink(acStack_57);
    httpd_send_mime_file(param_1,"application/binary-file",iVar1,uVar3);
    return;
  }
  uVar3 = do_file(acStack_57,iVar1,0x100000);
  unlink(acStack_57);
  httpd_cgi_ret(param_1,iVar1,uVar3,8);
  return;
}

