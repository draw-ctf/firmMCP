/* 
 * Function: httpd_send_auth_pic_file 
 * Address: 0x410534 
 * Callers: 0x410c48(httpd_send_file) 
 * Callees: 0x40e9d0(httpd_send_big_file), 0x40f5f4(httpd_cgi_ret) 
 */

undefined4 httpd_send_auth_pic_file(int param_1)

{
  int iVar1;
  char *pcVar2;
  undefined4 uVar3;
  undefined4 local_2b0;
  undefined4 local_2ac;
  undefined2 local_2a8;
  undefined1 local_2a6;
  stat sStack_1b0;
  char acStack_118 [256];
  
  memset(&local_2b0,0,0x100);
  iVar1 = strncmp(*(char **)(param_1 + 0x1c),"/auth_pic/auth.",0xf);
  if (iVar1 == 0) {
    iVar1 = stat("/tmp/auth_pic",&sStack_1b0);
    if ((iVar1 != 0) && (iVar1 = check_usb_state(), iVar1 != 0)) {
      memset(acStack_118,0,0x100);
      pcVar2 = (char *)nvram_get("auth_pic_ext");
      if (pcVar2 == (char *)0x0) {
        pcVar2 = ".jpg";
      }
      snprintf(acStack_118,0x100,"/tmp/mnt/sda1/auth_pic/auth%s",pcVar2);
      iVar1 = stat(acStack_118,&sStack_1b0);
      if (iVar1 == 0) {
        system("cp -rf /tmp/mnt/sda1/auth_pic /tmp/auth_pic");
      }
    }
    pcVar2 = (char *)nvram_get("auth_pic_ext");
    if (pcVar2 == (char *)0x0) {
      pcVar2 = ".jpg";
    }
    snprintf((char *)&local_2b0,0x100,"/tmp/auth_pic/auth%s",pcVar2);
    iVar1 = stat((char *)&local_2b0,&sStack_1b0);
    if (iVar1 == 0) {
      httpd_send_big_file(param_1,&local_2b0,sStack_1b0.st_atim.tv_sec);
      return 0;
    }
    local_2b0 = 0xcfc9b4ce;
    local_2ac = 0xbccdabb4;
    local_2a8 = -0x533a;
    local_2a6 = 0;
    uVar3 = 10;
  }
  else {
    local_2b0 = 0xcacec3b7;
    local_2ac = 0xf3ceedb4;
    local_2a8 = (ushort)local_2a8._1_1_ << 8;
    uVar3 = 8;
  }
  httpd_cgi_ret(param_1,&local_2b0,uVar3,4);
  return 0;
}

