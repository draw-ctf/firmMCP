/* 
 * Function: usb_paswd_asp 
 * Address: 0x455754 
 * Callers:  
 * Callees: 0x40cca0(httpd_get_parm), 0x40f5f4(httpd_cgi_ret) 
 */

void usb_paswd_asp(undefined4 param_1)

{
  char *pcVar1;
  int iVar2;
  char *pcVar3;
  char *pcVar4;
  undefined4 uVar5;
  char local_530 [4];
  char local_52c [4];
  char local_528 [4];
  char local_524 [4];
  char local_520 [4];
  undefined2 local_51c;
  char acStack_130 [256];
  char *local_30;
  undefined *local_2c;
  char *local_28;
  int local_24;
  undefined4 local_20;
  
  killall_tk(&DAT_00586548);
  pcVar1 = (char *)httpd_get_parm(param_1,"share_enable");
  iVar2 = httpd_get_parm(param_1,"passwd");
  pcVar3 = (char *)httpd_get_parm(param_1,"name");
  if (*pcVar1 == '1') {
    _xstart(&DAT_00586548,0);
  }
  if (iVar2 == 0) {
    uVar5 = 0x15;
    local_530[0] = '{';
    local_530[1] = '\"';
    local_530[2] = 'e';
    local_530[3] = 'r';
    local_51c._0_1_ = '}';
    local_51c._1_1_ = '\0';
    local_52c[0] = 'r';
    local_52c[1] = '\"';
    local_52c[2] = ':';
    local_52c[3] = '\"';
    local_528[0] = 'p';
    local_528[1] = 'a';
    local_528[2] = 's';
    local_528[3] = 's';
    local_524[0] = 'w';
    local_524[1] = 'd';
    local_524[2] = ' ';
    local_524[3] = 'e';
    local_520[0] = 'r';
    local_520[1] = 'r';
    local_520[2] = '!';
    local_520[3] = '\"';
  }
  else {
    if ((pcVar3 == (char *)0x0) || (*pcVar3 == '\0')) {
      pcVar3 = "login";
    }
    pcVar4 = (char *)nvram_get("http_username");
    if (pcVar4 == (char *)0x0) {
      pcVar4 = "";
    }
    local_30 = "smbpasswd";
    local_2c = &DAT_00586574;
    local_20 = 0;
    local_28 = pcVar4;
    local_24 = iVar2;
    _eval(&local_30,0,0,0);
    nvram_set("usb_share_enable",pcVar1);
    nvram_set("usb_passwd",iVar2);
    nvram_set("usb_username",pcVar3);
    uVar5 = jhl_nv_get_def("usb_username");
    sprintf(acStack_130,"echo \"%s = %s\" > /etc/smbusers",pcVar4,uVar5);
    system(acStack_130);
    jhl_parm_commit();
    uVar5 = 0x14;
    local_530[0] = '{';
    local_530[1] = '\"';
    local_530[2] = 'r';
    local_530[3] = 'e';
    local_52c[0] = 't';
    local_52c[1] = '\"';
    local_52c[2] = ':';
    local_52c[3] = '0';
    local_528[0] = ',';
    local_528[1] = '\"';
    local_528[2] = 'm';
    local_528[3] = 's';
    local_524[0] = 'g';
    local_524[1] = '\"';
    local_524[2] = ':';
    local_524[3] = '\"';
    local_520[0] = 'o';
    local_520[1] = 'k';
    local_520[2] = '\"';
    local_520[3] = '}';
    local_51c = (ushort)local_51c._1_1_ << 8;
  }
  httpd_cgi_ret(param_1,local_530,uVar5,4);
  return;
}

