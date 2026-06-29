/* 
 * Function: user_sms_data 
 * Address: 0x45c04c 
 * Callers:  
 * Callees: 0x40f5f4(httpd_cgi_ret) 
 */

void user_sms_data(undefined4 param_1)

{
  undefined4 uVar1;
  undefined4 uVar2;
  undefined4 uVar3;
  undefined4 uVar4;
  undefined4 uVar5;
  undefined4 uVar6;
  undefined4 uVar7;
  undefined4 uVar8;
  undefined4 uVar9;
  undefined4 uVar10;
  uint uVar11;
  uint uVar12;
  char acStack_5040 [20480];
  undefined4 local_40;
  undefined4 local_3c;
  undefined4 local_38;
  undefined4 local_34;
  undefined4 local_30;
  
  local_40 = jhl_nv_get_def("user_sms_en");
  local_3c = jhl_nv_get_def("user_sms_mode");
  local_38 = jhl_nv_get_def("user_sms_time");
  local_34 = jhl_nv_get_def("user_sms_user");
  local_30 = jhl_nv_get_def("user_sms_pwd");
  uVar1 = jhl_nv_get_def("user_sms_msg");
  uVar2 = jhl_nv_get_def("user_sms_card_type");
  uVar3 = jhl_nv_get_def("user_sms_card_atype");
  uVar4 = jhl_nv_get_def("user_sms_card_utype");
  uVar5 = jhl_nv_get_def("user_sms_card_gtype");
  uVar6 = jhl_nv_get_def("user_sms_card_u");
  uVar7 = jhl_nv_get_def("user_sms_card_g");
  uVar8 = jhl_nv_get_def("user_sms_card_lname");
  uVar9 = jhl_nv_get_def("user_sms_card_uname");
  uVar10 = jhl_nv_get_def("user_sms_card_gname");
  uVar11 = snprintf(acStack_5040,0x5000,
                    "{\"en\":\"%s\",\"mode\":\"%s\",\"time\":\"%s\",\"user\":\"%s\",\"pwd\":\"%s\",\"msg\":\"%s\",\"card_type\":\"%s\",\"card_atype\":\"%s\",\"card_utype\":\"%s\",\"card_gtype\":\"%s\",\"card_u\":\"%s\",\"card_g\":\"%s\",\"card_lname\":\"%s\",\"card_uname\":\"%s\",\"card_gname\":\"%s\"}"
                    ,local_40,local_3c,local_38,local_34,local_30,uVar1,uVar2,uVar3,uVar4,uVar5,
                    uVar6,uVar7,uVar8,uVar9,uVar10);
  uVar12 = 0x4fff;
  if (uVar11 < 0x5000) {
    uVar12 = uVar11;
  }
  httpd_cgi_ret(param_1,acStack_5040,uVar12,4);
  return;
}

