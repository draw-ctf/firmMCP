/* 
 * Function: ipsec_state_asp 
 * Address: 0x46d188 
 * Callers:  
 * Callees: 0x40cca0(httpd_get_parm), 0x40f5f4(httpd_cgi_ret) 
 */

void ipsec_state_asp(undefined4 param_1)

{
  char *__s1;
  int iVar1;
  int iVar2;
  char **ppcVar3;
  undefined4 uVar4;
  undefined4 local_478;
  undefined4 local_474;
  undefined4 local_470;
  uint local_46c;
  ushort local_468 [504];
  char *local_78;
  undefined *local_74;
  char *local_70;
  char *local_6c;
  int local_68;
  undefined4 local_64;
  char *local_60;
  undefined *local_5c;
  char *local_58;
  char *local_54;
  int local_50;
  undefined4 local_4c;
  char *local_48;
  undefined *local_44;
  char *local_40;
  char *local_3c;
  int local_38;
  undefined4 local_34;
  char *local_30;
  undefined *local_2c;
  char *local_28;
  char *local_24;
  int local_20;
  undefined4 local_1c;
  
  __s1 = (char *)httpd_get_parm(param_1,&DAT_0057e6f4);
  iVar1 = httpd_get_parm(param_1,&DAT_00582880);
  if (__s1 == (char *)0x0) {
LAB_0046d300:
    local_478._0_1_ = '{';
    local_478._1_1_ = '\"';
    local_478._2_1_ = 'e';
    local_478._3_1_ = 'r';
    local_468[0]._0_1_ = '}';
    local_468[0]._1_1_ = '\0';
    local_474._0_1_ = 'r';
    local_474._1_1_ = '\"';
    local_474._2_1_ = ':';
    local_474._3_1_ = '\"';
    local_46c._0_1_ = 'o';
    local_46c._1_1_ = 'p';
    local_46c._2_1_ = 't';
    local_46c._3_1_ = '\"';
    local_470._0_1_ = 'n';
    local_470._1_1_ = 'o';
    local_470._2_1_ = 't';
    local_470._3_1_ = ' ';
    httpd_cgi_ret(param_1,&local_478,0x11,4);
    return;
  }
  iVar2 = strcmp(__s1,"disconn");
  if (iVar2 != 0) {
    iVar2 = strcmp(__s1,"conn");
    if (iVar2 != 0) {
      iVar2 = strcmp(__s1,"reboot");
      if (iVar2 != 0) goto LAB_0046d300;
    }
  }
  if (iVar1 == 0) {
    uVar4 = 0x10;
    local_478 = 0x7265227b;
    local_474 = 0x223a2272;
    local_470 = 0x20746f6e;
    local_46c = 0x7d227069;
    local_468[0] = local_468[0] & 0xff00;
    goto LAB_0046d28c;
  }
  iVar2 = strcmp(__s1,"disconn");
  if (iVar2 == 0) {
    local_78 = "racoonctl";
    local_74 = &DAT_00582764;
    local_70 = "/var/run/racoon.sock";
    local_6c = "vpn-disconnect";
    local_64 = 0;
    ppcVar3 = &local_78;
    local_68 = iVar1;
LAB_0046d3b0:
    _eval_nowait(ppcVar3,0,0,0);
  }
  else {
    iVar2 = strcmp(__s1,"conn");
    if (iVar2 == 0) {
      local_60 = "racoonctl";
      local_5c = &DAT_00582764;
      ppcVar3 = &local_60;
      local_58 = "/var/run/racoon.sock";
      local_54 = "vpn-connect";
      local_4c = 0;
      local_50 = iVar1;
      goto LAB_0046d3b0;
    }
    iVar2 = strcmp(__s1,"reboot");
    if (iVar2 == 0) {
      local_3c = "vpn-disconnect";
      local_34 = 0;
      local_48 = "racoonctl";
      local_44 = &DAT_00582764;
      local_40 = "/var/run/racoon.sock";
      local_38 = iVar1;
      _eval_nowait(&local_48,0,0,0);
      ppcVar3 = &local_30;
      local_24 = "vpn-connect";
      local_1c = 0;
      local_30 = "racoonctl";
      local_2c = &DAT_00582764;
      local_28 = "/var/run/racoon.sock";
      local_20 = iVar1;
      goto LAB_0046d3b0;
    }
  }
  uVar4 = 0xc;
  local_478 = 0x736d227b;
  local_474 = 0x223a2267;
  local_470 = 0x7d226b6f;
  local_46c = local_46c & 0xffffff00;
LAB_0046d28c:
  httpd_cgi_ret(param_1,&local_478,uVar4,4);
  return;
}

