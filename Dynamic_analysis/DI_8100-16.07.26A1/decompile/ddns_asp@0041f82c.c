/* 
 * Function: ddns_asp 
 * Address: 0x41f82c 
 * Callers:  
 * Callees: 0x40cca0(httpd_get_parm), 0x40f5f4(httpd_cgi_ret) 
 */

void ddns_asp(undefined4 param_1)

{
  char *pcVar1;
  int iVar2;
  int iVar3;
  undefined4 uVar4;
  undefined4 uVar5;
  char *pcVar6;
  char *pcVar7;
  char *pcVar8;
  char *pcVar9;
  char *pcVar10;
  char *pcVar11;
  undefined4 local_4e0;
  undefined4 local_4dc;
  undefined4 local_4d8;
  undefined4 local_4d4;
  undefined4 local_4d0;
  uint local_4cc;
  undefined4 local_4c8 [250];
  char acStack_e0 [128];
  char *local_60;
  undefined *local_5c;
  undefined *local_58;
  int local_54;
  undefined4 local_50;
  char *local_48;
  undefined *local_44;
  char *local_40;
  undefined2 *local_3c;
  undefined4 local_38;
  undefined2 *local_30;
  char *local_2c;
  
  pcVar1 = (char *)httpd_get_parm(param_1,&DAT_0057e6f4);
  if (pcVar1 == (char *)0x0) {
LAB_0041fd28:
    local_4e0._0_1_ = '{';
    local_4e0._1_1_ = '\"';
    local_4e0._2_1_ = 'r';
    local_4e0._3_1_ = 'e';
    local_4dc._0_1_ = 't';
    local_4dc._1_1_ = '\"';
    local_4dc._2_1_ = ':';
    local_4dc._3_1_ = '1';
    local_4d4._0_1_ = 'g';
    local_4d4._1_1_ = '\"';
    local_4d4._2_1_ = ':';
    local_4d4._3_1_ = '\"';
    local_4d0._0_1_ = 'n';
    local_4d0._1_1_ = 'o';
    local_4d0._2_1_ = 't';
    local_4d0._3_1_ = ' ';
    local_4d8._0_1_ = ',';
    local_4d8._1_1_ = '\"';
    local_4d8._2_1_ = 'm';
    local_4d8._3_1_ = 's';
    local_4cc._0_1_ = 'o';
    local_4cc._1_1_ = 'p';
    local_4cc._2_1_ = 't';
    local_4cc._3_1_ = '\"';
    local_4c8[0] = CONCAT22(local_4c8[0]._2_2_,0x7d);
    httpd_cgi_ret(param_1,&local_4e0,0x19,4);
    return;
  }
  iVar2 = strcmp(pcVar1,"add");
  if (iVar2 != 0) {
    iVar2 = strcmp(pcVar1,"del");
    if (iVar2 != 0) {
      iVar2 = strcmp(pcVar1,"mod");
      if (iVar2 != 0) goto LAB_0041fd28;
    }
  }
  iVar2 = strcmp(pcVar1,"del");
  if (iVar2 == 0) {
LAB_0041f8dc:
    iVar2 = httpd_get_parm(param_1,"oldwans");
    iVar3 = httpd_get_parm(param_1,"oldid");
    if ((iVar2 == 0) || (iVar3 == 0)) {
      local_4e0 = 0x6572227b;
      local_4dc = 0x313a2274;
      local_4d4 = 0x223a2267;
      local_4d0 = 0xfdcaceb2;
      local_4c8[0] = 0x7d2221;
      local_4d8 = 0x736d222c;
      local_4cc = 0xf3ceedb4;
      httpd_cgi_ret(param_1,&local_4e0,0x1b,4);
      return;
    }
    uVar4 = J_atoi(iVar2);
    uVar5 = J_atoi(iVar3);
    sprintf(acStack_e0,"%d",uVar5);
    nvram_set("action_p1",acStack_e0);
    local_60 = "service";
    local_5c = &DAT_00580154;
    local_58 = &DAT_0057ea70;
    local_50 = 0;
    local_54 = iVar2;
    _eval(&local_60,0,0,0);
    jhl_ddns_del(uVar4,uVar5);
  }
  else {
    iVar2 = strcmp(pcVar1,"mod");
    if (iVar2 == 0) goto LAB_0041f8dc;
  }
  iVar2 = strcmp(pcVar1,"add");
  if (iVar2 != 0) {
    iVar2 = strcmp(pcVar1,"mod");
    if (iVar2 != 0) goto LAB_0041fc5c;
  }
  local_30 = (undefined2 *)httpd_get_parm(param_1,&DAT_0058015c);
  pcVar1 = (char *)httpd_get_parm(param_1,&DAT_00580164);
  local_2c = (char *)httpd_get_parm(param_1,"user");
  pcVar6 = (char *)httpd_get_parm(param_1,&DAT_0048716c);
  pcVar7 = (char *)httpd_get_parm(param_1,&DAT_0058016c);
  pcVar8 = (char *)httpd_get_parm(param_1,"mx");
  pcVar9 = (char *)httpd_get_parm(param_1,&DAT_00580174);
  pcVar10 = (char *)httpd_get_parm(param_1,&DAT_00580178);
  pcVar11 = (char *)httpd_get_parm(param_1,&DAT_00582880);
  if (local_30 == (undefined2 *)0x0) {
    local_30 = &DAT_00584bf0;
  }
  if (pcVar1 == (char *)0x0) {
    pcVar1 = "";
  }
  if (local_2c == (char *)0x0) {
    local_2c = "";
  }
  if (pcVar6 == (char *)0x0) {
    pcVar6 = "";
  }
  if (pcVar7 == (char *)0x0) {
    pcVar7 = "";
  }
  if (pcVar8 == (char *)0x0) {
    pcVar8 = "";
  }
  if (pcVar9 == (char *)0x0) {
    pcVar9 = "";
  }
  if (pcVar10 == (char *)0x0) {
    pcVar10 = "";
  }
  if (pcVar11 == (char *)0x0) {
    pcVar11 = "";
  }
  iVar2 = strcmp(pcVar1,"oray");
  if (iVar2 == 0) {
    pcVar6 = "";
  }
  uVar4 = J_atoi(local_30);
  sprintf((char *)&local_4e0,"%s|%s|%s|%s|%s|%s|%s|%s",pcVar1,local_2c,pcVar6,pcVar7,pcVar8,pcVar9,
          pcVar10,pcVar11);
  uVar4 = jhl_ddns_add(uVar4,&local_4e0);
  sprintf(acStack_e0,"%d",uVar4);
  nvram_set("action_p1",acStack_e0);
  local_38 = 0;
  local_48 = "service";
  local_44 = &DAT_00580154;
  local_40 = "start";
  local_3c = local_30;
  _eval(&local_48,0,0,0);
LAB_0041fc5c:
  jhl_parm_commit();
  local_4e0 = 0x6572227b;
  local_4dc = 0x303a2274;
  local_4d4 = 0x223a2267;
  local_4d0 = 0x7d226b6f;
  local_4d8 = 0x736d222c;
  local_4cc = local_4cc & 0xffffff00;
  httpd_cgi_ret(param_1,&local_4e0,0x14,4);
  return;
}

