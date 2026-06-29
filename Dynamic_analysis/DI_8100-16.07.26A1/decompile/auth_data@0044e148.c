/* 
 * Function: auth_data 
 * Address: 0x44e148 
 * Callers:  
 * Callees: 0x40f5f4(httpd_cgi_ret) 
 */

void auth_data(undefined4 param_1)

{
  uint uVar1;
  int iVar2;
  char *pcVar3;
  uint uVar4;
  undefined4 uVar5;
  undefined4 uVar6;
  undefined4 uVar7;
  undefined4 uVar8;
  undefined4 uVar9;
  undefined4 uVar10;
  undefined4 uVar11;
  char acStack_2ac8 [256];
  char acStack_29c8 [10240];
  stat sStack_1c8;
  char acStack_130 [256];
  undefined4 local_30;
  
  memset(acStack_2ac8,0,0x100);
  memset(acStack_29c8,0,0x2800);
  uVar1 = time((time_t *)0x0);
  iVar2 = stat("/tmp/auth_pic",&sStack_1c8);
  if ((iVar2 != 0) && (iVar2 = check_usb_state(), iVar2 != 0)) {
    memset(acStack_130,0,0x100);
    pcVar3 = (char *)nvram_get("auth_pic_ext");
    if (pcVar3 == (char *)0x0) {
      pcVar3 = ".jpg";
    }
    snprintf(acStack_130,0x100,"/tmp/mnt/sda1/auth_pic/auth%s",pcVar3);
    iVar2 = stat(acStack_130,&sStack_1c8);
    if (iVar2 == 0) {
      system("cp -rf /tmp/mnt/sda1/auth_pic /tmp/auth_pic");
    }
  }
  pcVar3 = (char *)nvram_get("auth_pic_ext");
  if (pcVar3 == (char *)0x0) {
    pcVar3 = ".jpg";
  }
  snprintf(acStack_2ac8,0x100,"/tmp/auth_pic/auth%s",pcVar3);
  iVar2 = stat(acStack_2ac8,&sStack_1c8);
  srandom(uVar1);
  local_30 = jhl_nv_get_def("user_sms_time");
  uVar1 = random();
  uVar4 = random();
  uVar5 = jhl_nv_get_def("user_sms_card_type");
  uVar6 = jhl_nv_get_def("user_sms_card_atype");
  uVar7 = jhl_nv_get_def("user_sms_card_utype");
  uVar8 = jhl_nv_get_def("user_sms_card_gtype");
  uVar9 = jhl_nv_get_def("user_sms_card_lname");
  uVar10 = jhl_nv_get_def("user_sms_card_uname");
  uVar11 = jhl_nv_get_def("user_sms_card_gname");
  iVar2 = sprintf(acStack_29c8,
                  "{\"time\":\"%s\",\"pic_en\":\"%d\",\"card_pos\":\"%c%c\",\"card_type\":\"%s\",\"card_atype\":\"%s\",\"card_utype\":\"%s\",\"card_gtype\":\"%s\",\"card_lname\":\"%s\",\"card_uname\":\"%s\",\"card_gname\":\"%s\"}"
                  ,local_30,(uint)(iVar2 == 0),(uVar1 & 0xff) % 10 + 0x41,(uVar4 & 0xff) % 9 + 0x31,
                  uVar5,uVar6,uVar7,uVar8,uVar9,uVar10,uVar11);
  httpd_cgi_ret(param_1,acStack_29c8,iVar2,4);
  return;
}

