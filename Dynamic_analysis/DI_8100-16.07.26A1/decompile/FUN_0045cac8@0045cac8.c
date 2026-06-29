/* 
 * Function: FUN_0045cac8 
 * Address: 0x45cac8 
 * Callers:  
 * Callees: 0x40f5f4(httpd_cgi_ret), 0x42c770(find_file_head), 0x42c7c8(find_file_end), 0x45c9f8(get_rcv_file_name) 
 */

void FUN_0045cac8(int param_1)

{
  int iVar1;
  char *pcVar2;
  char *pcVar3;
  int iVar4;
  int iVar5;
  undefined4 local_820;
  undefined4 local_81c;
  undefined2 local_818;
  char acStack_420 [1024];
  
  memset(acStack_420,0,0x400);
  iVar5 = *(int *)(param_1 + 0x19220);
  nvram_set("auth_pic_ext",".jpg");
  iVar1 = get_rcv_file_name(*(undefined4 *)(param_1 + 0x192a8),iVar5,acStack_420,0x400);
  if ((0 < iVar1) && (pcVar2 = strrchr(acStack_420,0x2e), pcVar2 != (char *)0x0)) {
    nvram_set("auth_pic_ext",pcVar2);
  }
  nvram_commit();
  iVar1 = find_file_head(param_1,*(undefined4 *)(param_1 + 0x192a8),iVar5);
  if (iVar1 != 0) {
    iVar5 = find_file_end(param_1,iVar1,iVar5 - (iVar1 - *(int *)(param_1 + 0x192a8)));
    if (iVar5 != 0) {
      system("rm -rf /tmp/auth_pic");
      mkdir("/tmp/auth_pic",0x1ed);
      pcVar3 = (char *)nvram_get("auth_pic_ext");
      pcVar2 = ".jpg";
      if (pcVar3 != (char *)0x0) {
        pcVar2 = pcVar3;
      }
      snprintf((char *)&local_820,0x400,"/tmp/auth_pic/auth%s",pcVar2);
      iVar4 = f_write(&local_820,iVar1,iVar5 - iVar1,0,0x180);
      if (iVar4 == iVar5 - iVar1) {
        iVar1 = check_usb_state();
        if (iVar1 != 0) {
          system("cp -rf /tmp/auth_pic /tmp/mnt/sda1/auth_pic");
        }
        jhl_parm_commit();
        local_818 = 0x21;
        local_820 = 0xbbbde1cc;
        local_81c = 0xa6b9c9b3;
        httpd_cgi_ret(param_1,&local_820,9,4);
        return;
      }
    }
  }
  iVar1 = sprintf((char *)&local_820,&DAT_00580454,"Error reading file");
  httpd_cgi_ret(param_1,&local_820,iVar1,4);
  return;
}

