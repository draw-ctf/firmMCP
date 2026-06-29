/* 
 * Function: FUN_0045e83c 
 * Address: 0x45e83c 
 * Callers:  
 * Callees: 0x40cca0(httpd_get_parm), 0x40f5f4(httpd_cgi_ret), 0x45e77c(mail_white_list_data) 
 */

void FUN_0045e83c(undefined4 param_1)

{
  undefined4 uVar1;
  int iVar2;
  char *pcVar3;
  int iVar4;
  int iVar5;
  char acStack_324a8 [102400];
  char acStack_194a8 [1024];
  char acStack_190a8 [102400];
  undefined *local_a8;
  undefined *local_a4;
  char *local_a0;
  char *local_9c;
  undefined4 local_98;
  undefined4 local_94;
  undefined *local_90;
  undefined *local_8c;
  char *local_88;
  undefined *local_84;
  int local_80;
  undefined4 local_7c;
  undefined *local_78;
  undefined *local_74;
  char *local_70;
  undefined *local_6c;
  int local_68;
  undefined4 local_64;
  undefined *local_60;
  undefined *local_5c;
  char *local_58;
  undefined *local_54;
  int local_50;
  undefined4 local_4c;
  undefined *local_48;
  undefined *local_44;
  char *local_40;
  undefined *local_3c;
  int local_38;
  undefined4 local_34;
  int local_30;
  
  uVar1 = httpd_get_parm(param_1,"en");
  local_30 = httpd_get_parm(param_1,"name");
  iVar2 = httpd_get_parm(param_1,"url");
  pcVar3 = (char *)httpd_get_parm(param_1,&DAT_0057e6f4);
  iVar4 = httpd_get_parm(param_1,"url_old");
  if ((pcVar3 == (char *)0x0) ||
     ((((iVar5 = strcmp(pcVar3,"add"), iVar5 != 0 && (iVar5 = strcmp(pcVar3,"mod"), iVar5 != 0)) &&
       (iVar5 = strcmp(pcVar3,"del"), iVar5 != 0)) && (iVar5 = strcmp(pcVar3,"en"), iVar5 != 0)))) {
LAB_0045ebd4:
    uVar1 = 0x11;
LAB_0045ebf4:
    httpd_cgi_ret(param_1,acStack_324a8,uVar1,4);
    return;
  }
  iVar5 = strcmp(pcVar3,"en");
  if (iVar5 == 0) {
    local_a8 = &DAT_00487798;
    local_a4 = &DAT_00587550;
    local_a0 = "except";
    local_9c = "switch";
    local_94 = 0;
    local_98 = uVar1;
    _eval(&local_a8,0,0,0);
    jhl_parm_set("mail_white_list_en",uVar1);
    jhl_parm_commit();
    goto LAB_0045eb28;
  }
  if (local_30 == 0) {
    uVar1 = 0x12;
    goto LAB_0045ebf4;
  }
  if (iVar2 == 0) goto LAB_0045ebd4;
  iVar5 = strcmp(pcVar3,"add");
  if (iVar5 == 0) {
    pcVar3 = acStack_324a8;
    local_90 = &DAT_00487798;
    local_8c = &DAT_00587550;
    local_84 = &DAT_0057fdc4;
    local_88 = "except";
    local_7c = 0;
    local_80 = iVar2;
    _eval(&local_90,0,0,0);
    sprintf(pcVar3,"%s|%s<",local_30,iVar2);
    jhl_parm_get("mail_white_list_rules",acStack_190a8,0x19000);
LAB_0045eadc:
    strcat(acStack_190a8,pcVar3);
  }
  else {
    iVar5 = strcmp(pcVar3,"mod");
    if (iVar5 == 0) {
      if (iVar4 == 0) {
        uVar1 = 0x15;
        goto LAB_0045ebf4;
      }
      local_6c = &DAT_0057fda8;
      local_64 = 0;
      local_78 = &DAT_00487798;
      local_74 = &DAT_00587550;
      local_70 = "except";
      local_68 = iVar4;
      _eval(&local_78,0,0,0);
      local_54 = &DAT_0057fdc4;
      local_4c = 0;
      local_60 = &DAT_00487798;
      local_5c = &DAT_00587550;
      local_58 = "except";
      local_50 = iVar2;
      _eval(&local_60,0,0,0);
      jhl_parm_get("mail_white_list_rules",acStack_324a8,0x19000);
      nvparm_del_str(acStack_324a8,0x3c,4,iVar4,0x7c,1,acStack_190a8);
      pcVar3 = acStack_194a8;
      sprintf(pcVar3,"%s|%s<",local_30,iVar2);
      goto LAB_0045eadc;
    }
    iVar4 = strcmp(pcVar3,"del");
    if (iVar4 != 0) goto LAB_0045eb28;
    local_48 = &DAT_00487798;
    local_44 = &DAT_00587550;
    local_3c = &DAT_0057fda8;
    local_40 = "except";
    local_34 = 0;
    local_38 = iVar2;
    _eval(&local_48,0,0,0);
    jhl_parm_get("mail_white_list_rules",acStack_324a8,0x19000);
    nvparm_del_str(acStack_324a8,0x3c,4,iVar2,0x7c,1,acStack_190a8);
  }
  jhl_parm_set("mail_white_list_rules",acStack_190a8);
  jhl_parm_commit();
LAB_0045eb28:
  mail_white_list_data(param_1);
  return;
}

