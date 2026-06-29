/* 
 * Function: httpd_dowith_get 
 * Address: 0x410e48 
 * Callers:  
 * Callees: 0x40c860(FUN_0040c860), 0x40ca38(httpd_formdata_parse), 0x40d83c(httpd_do_wwwparm), 0x40f5f4(httpd_cgi_ret), 0x410c48(httpd_send_file) 
 */

undefined4 httpd_dowith_get(int param_1)

{
  int iVar1;
  char cVar2;
  char *pcVar3;
  char *pcVar4;
  char *pcVar5;
  undefined4 uVar6;
  undefined4 local_58;
  undefined1 local_54;
  undefined *local_38;
  char *local_34;
  char *local_30;
  char *local_2c;
  undefined4 *local_28;
  char *local_24;
  undefined4 local_20;
  
  cVar2 = *(char *)(param_1 + 0x224);
  pcVar3 = (char *)(param_1 + 0x224);
  *(char **)(param_1 + 0x1c) = pcVar3;
  uVar6 = 0;
  if (cVar2 == ' ') {
    cVar2 = *pcVar3;
  }
  else if ((cVar2 != '?') && (cVar2 != '\0')) {
    while( true ) {
      pcVar3 = pcVar3 + 1;
      cVar2 = *pcVar3;
      if (cVar2 == ' ') break;
      if ((cVar2 == '?') || (cVar2 == '\0')) break;
    }
  }
  pcVar4 = pcVar3 + 1;
  pcVar5 = (char *)0x0;
  if (cVar2 == '?') {
    pcVar5 = pcVar4;
  }
  *pcVar3 = '\0';
  pcVar3 = *(char **)(param_1 + 0x1c);
  iVar1 = strncmp(pcVar3,"/usb/",5);
  if (iVar1 == 0) {
    uVar6 = 1;
  }
  else {
    iVar1 = strcmp(pcVar3,"/welcome/ioswificheck.php");
    if (iVar1 == 0) {
      IpToStr(&local_58,*(undefined4 *)(param_1 + 0x1924c));
      local_38 = &DAT_00487798;
      local_34 = "third";
      local_30 = "redirct_flag";
      local_20 = 0;
      local_2c = "set";
      local_24 = "1";
      local_28 = &local_58;
      _eval(&local_38,0,0,0);
      local_58 = 0x7d6b6f7b;
      local_54 = 0;
      uVar6 = httpd_cgi_ret(param_1,&local_58,4,4);
      return uVar6;
    }
    FUN_0040c860(pcVar3);
    *(undefined4 *)(param_1 + 0x20) = 0;
    if (pcVar5 != (char *)0x0) {
      cVar2 = *pcVar4;
      while ((cVar2 != '\0' && (cVar2 != ' '))) {
        pcVar4 = pcVar4 + 1;
        cVar2 = *pcVar4;
      }
      *pcVar4 = '\0';
      httpd_formdata_parse(param_1,pcVar5,0);
      pcVar4 = pcVar4 + 1;
    }
  }
  httpd_do_wwwparm(param_1,pcVar4);
  *(undefined1 *)(param_1 + 0x19) = 2;
  httpd_send_file(param_1,uVar6);
  return 0;
}

