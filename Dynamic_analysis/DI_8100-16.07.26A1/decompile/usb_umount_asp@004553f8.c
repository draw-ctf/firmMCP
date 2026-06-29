/* 
 * Function: usb_umount_asp 
 * Address: 0x4553f8 
 * Callers:  
 * Callees: 0x40cca0(httpd_get_parm), 0x40f5f4(httpd_cgi_ret) 
 */

void usb_umount_asp(undefined4 param_1)

{
  FILE *__stream;
  char *pcVar1;
  int iVar2;
  undefined4 local_560;
  undefined4 local_55c;
  undefined4 local_558;
  undefined4 local_554;
  undefined4 local_550;
  undefined1 local_54c;
  char acStack_160 [256];
  undefined4 local_60;
  undefined4 local_5c;
  undefined4 local_58;
  undefined4 local_54;
  undefined4 local_50;
  undefined4 local_4c;
  char *local_48;
  char *local_44;
  undefined4 local_40;
  char *local_38;
  undefined4 *local_34;
  undefined4 local_30;
  
  memset(acStack_160,0,0x100);
  local_60 = 0;
  local_5c = 0;
  local_58 = 0;
  local_54 = 0;
  local_50 = 0;
  local_4c = 0;
  local_44 = (char *)httpd_get_parm(param_1,"disk_name");
  iVar2 = 0;
  if ((local_44 != (char *)0x0) && (*local_44 != '\0')) {
    local_48 = "umount";
    local_40 = 0;
    _eval(&local_48,0,0,0);
    local_560 = 0x6572227b;
    local_55c = 0x303a2274;
    local_554 = 0x223a2267;
    local_54c = 0;
    local_558 = 0x736d222c;
    local_550 = 0x7d226b6f;
    httpd_cgi_ret(param_1,&local_560,0x14,4);
    return;
  }
  jhl_system("df > /tmp/df_file");
  __stream = fopen("/tmp/df_file","r");
  if (__stream != (FILE *)0x0) {
    fgets(acStack_160,0x100,__stream);
    memset(acStack_160,0,0x100);
    while( true ) {
      pcVar1 = fgets(acStack_160,0x100,__stream);
      if (pcVar1 == (char *)0x0) break;
      pcVar1 = strstr(acStack_160,"/dev");
      if (pcVar1 != (char *)0x0) {
        iVar2 = iVar2 + 1;
        if (iVar2 == 1) {
          killall_tk(&DAT_00586548);
          sleep(1);
        }
        sscanf(acStack_160,"%s",&local_60);
        local_30 = 0;
        local_38 = "umount";
        local_34 = &local_60;
        _eval(&local_38,0,0,0);
      }
      local_60 = 0;
      local_5c = 0;
      local_58 = 0;
      local_54 = 0;
      local_50 = 0;
      local_4c = 0;
      memset(acStack_160,0,0x100);
    }
    fclose(__stream);
  }
  remove("/tmp/df_file");
  local_560 = 0x6572227b;
  local_55c = 0x303a2274;
  local_554 = 0x223a2267;
  local_54c = 0;
  local_558 = 0x736d222c;
  local_550 = 0x7d226b6f;
  httpd_cgi_ret(param_1,&local_560,0x14,4);
  return;
}

