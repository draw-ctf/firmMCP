/* 
 * Function: user_sms_asp 
 * Address: 0x45c2ac 
 * Callers:  
 * Callees: 0x40cca0(httpd_get_parm), 0x40cd8c(httpd_get_parm_uncode), 0x40f5f4(httpd_cgi_ret) 
 */

void user_sms_asp(undefined4 param_1)

{
  int iVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  char *pcVar7;
  int iVar8;
  int iVar9;
  uint __seed;
  undefined4 local_88;
  undefined4 local_84;
  undefined4 local_80;
  undefined4 local_7c;
  undefined1 local_78;
  int local_48;
  int local_44;
  int local_40;
  int local_3c;
  int local_38;
  int local_34;
  int local_30;
  int local_2c;
  
  memset(&local_88,0,0x40);
  iVar1 = httpd_get_parm(param_1,"en");
  iVar2 = httpd_get_parm(param_1,"mode");
  local_48 = 0;
  iVar3 = httpd_get_parm(param_1,"time");
  local_44 = 0;
  iVar4 = httpd_get_parm(param_1,"user");
  iVar5 = httpd_get_parm(param_1,&DAT_00585b94);
  iVar6 = httpd_get_parm_uncode(param_1,"msg");
  pcVar7 = (char *)httpd_get_parm(param_1,&DAT_0057e6f4);
  iVar8 = httpd_get_parm(param_1,"card_type");
  local_40 = httpd_get_parm(param_1,"card_atype");
  local_3c = httpd_get_parm(param_1,"card_utype");
  local_38 = httpd_get_parm(param_1,"card_gtype");
  local_34 = httpd_get_parm(param_1,"card_lname");
  local_30 = httpd_get_parm(param_1,"card_uname");
  local_2c = httpd_get_parm(param_1,"card_gname");
  if ((pcVar7 == (char *)0x0) || (iVar9 = strcmp(pcVar7,"reset"), iVar9 != 0)) {
    if ((iVar1 != 0) && (iVar9 = nvram_match_def("user_sms_en",iVar1), iVar9 == 0)) {
      nvram_set("user_sms_en",iVar1);
      local_48 = 1;
    }
    if ((iVar2 != 0) && (iVar1 = nvram_match_def("user_sms_mode",iVar2), iVar1 == 0)) {
      nvram_set("user_sms_mode",iVar2);
      local_48 = 1;
    }
    if ((iVar3 != 0) && (iVar1 = nvram_match_def("user_sms_time",iVar3), iVar1 == 0)) {
      nvram_set("user_sms_time",iVar3);
      local_48 = 1;
    }
    if ((iVar4 != 0) && (iVar1 = nvram_match_def("user_sms_user",iVar4), iVar1 == 0)) {
      nvram_set("user_sms_user",iVar4);
      local_44 = 1;
    }
    if ((iVar5 != 0) && (iVar1 = nvram_match_def("user_sms_pwd",iVar5), iVar1 == 0)) {
      nvram_set("user_sms_pwd",iVar5);
      local_44 = 1;
    }
    if ((iVar6 != 0) && (iVar1 = nvram_match_def("user_sms_msg",iVar6), iVar1 == 0)) {
      nvram_set("user_sms_msg",iVar6);
      local_44 = 1;
    }
    if ((iVar8 != 0) && (iVar1 = nvram_match_def("user_sms_card_type",iVar8), iVar1 == 0)) {
      nvram_set("user_sms_card_type",iVar8);
      local_44 = 1;
    }
    if ((local_40 != 0) && (iVar1 = nvram_match_def("user_sms_card_atype",local_40), iVar1 == 0)) {
      nvram_set("user_sms_card_atype",local_40);
      local_44 = 1;
    }
    if ((local_3c != 0) && (iVar1 = nvram_match_def("user_sms_card_utype",local_3c), iVar1 == 0)) {
      nvram_set("user_sms_card_utype",local_3c);
      local_44 = 1;
    }
    if ((local_38 != 0) && (iVar1 = nvram_match_def("user_sms_card_gtype",local_38), iVar1 == 0)) {
      nvram_set("user_sms_card_gtype",local_38);
      local_44 = 1;
    }
    if ((local_34 != 0) && (iVar1 = nvram_match_def("user_sms_card_lname",local_34), iVar1 == 0)) {
      nvram_set("user_sms_card_lname",local_34);
      local_44 = 1;
    }
    if ((local_30 != 0) && (iVar1 = nvram_match_def("user_sms_card_uname",local_30), iVar1 == 0)) {
      nvram_set("user_sms_card_uname",local_30);
      local_44 = 1;
    }
    if ((local_2c != 0) && (iVar1 = nvram_match_def("user_sms_card_gname",local_2c), iVar1 == 0)) {
      nvram_set("user_sms_card_gname",local_2c);
      local_44 = 1;
    }
    if ((local_48 == 0) && (local_44 == 0)) goto LAB_0045c6a0;
  }
  else {
    pcVar7 = (char *)httpd_get_parm(param_1,"type");
    __seed = time((time_t *)0x0);
    srandom(__seed);
    iVar1 = strcmp(pcVar7,"user");
    if (iVar1 == 0) {
      local_48 = 1;
      user_sms_card_reset("user_sms_card_u");
    }
    else {
      iVar1 = strcmp(pcVar7,"guest");
      if (iVar1 != 0) goto LAB_0045c6a0;
      local_48 = 1;
      user_sms_card_reset("user_sms_card_g");
    }
  }
  jhl_parm_commit();
  if (local_48 != 0) {
    start_rzgl(0);
    local_88 = 0x7465727b;
    local_84 = 0x6d2c303a;
    local_7c = 0x7d276b6f;
    local_78 = 0;
    local_80 = 0x273a6773;
    httpd_cgi_ret(param_1,&local_88,0x10,4);
    return;
  }
LAB_0045c6a0:
  local_88 = 0x7465727b;
  local_84 = 0x6d2c303a;
  local_7c = 0x7d276b6f;
  local_78 = 0;
  local_80 = 0x273a6773;
  httpd_cgi_ret(param_1,&local_88,0x10,4);
  return;
}

