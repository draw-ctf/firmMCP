/* 
 * Function: mail_filter_asp 
 * Address: 0x45e1cc 
 * Callers:  
 * Callees: 0x40cca0(httpd_get_parm), 0x45e0d8(mail_filter_data) 
 */

void mail_filter_asp(undefined4 param_1)

{
  undefined4 uVar1;
  undefined4 uVar2;
  undefined4 uVar3;
  undefined *local_40;
  undefined *local_3c;
  char *local_38;
  undefined4 local_34;
  undefined4 local_30;
  undefined4 local_2c;
  undefined4 local_28;
  
  uVar1 = httpd_get_parm(param_1,"email_en");
  uVar2 = httpd_get_parm(param_1,"email_to");
  uVar3 = httpd_get_parm(param_1,"smtp_server");
  nvram_set("email_en",uVar1);
  nvram_set("email_to",uVar2);
  nvram_set("smtp_server",uVar3);
  jhl_parm_commit();
  local_40 = &DAT_00487798;
  local_3c = &DAT_00587550;
  local_38 = "set";
  local_28 = 0;
  local_34 = uVar1;
  local_30 = uVar2;
  local_2c = uVar3;
  _eval(&local_40,0,0,0);
  mail_filter_data(param_1);
  return;
}

