/* 
 * Function: FUN_0042e5d0 
 * Address: 0x42e5d0 
 * Callers:  
 * Callees: 0x40cca0(httpd_get_parm), 0x40f5f4(httpd_cgi_ret) 
 */

void FUN_0042e5d0(undefined4 param_1)

{
  bool bVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  char *pcVar6;
  int iVar7;
  undefined4 local_240;
  undefined4 local_23c;
  undefined2 local_238;
  undefined *local_40;
  undefined4 local_3c;
  char *local_38;
  int local_34;
  int local_30;
  undefined4 local_2c;
  
  iVar2 = httpd_get_parm(param_1,"time_upgrade_en");
  iVar3 = httpd_get_parm(param_1,"time_upgrade_bb");
  bVar1 = false;
  iVar4 = httpd_get_parm(param_1,"time_upgrade_path");
  iVar5 = httpd_get_parm(param_1,"time");
  if (iVar2 != 0) {
    pcVar6 = (char *)nvram_get(iVar2);
    if (pcVar6 != (char *)0x0) {
      iVar7 = strcmp(pcVar6,"time_upgrade_en");
      if (iVar7 == 0) goto LAB_0042e6b4;
    }
    nvram_set("time_upgrade_en",iVar2);
    bVar1 = true;
  }
LAB_0042e6b4:
  if (iVar3 != 0) {
    pcVar6 = (char *)nvram_get(iVar3);
    if (pcVar6 != (char *)0x0) {
      iVar7 = strcmp(pcVar6,"time_upgrade_bb");
      if (iVar7 == 0) goto LAB_0042e700;
    }
    nvram_set("time_upgrade_bb",iVar3);
    bVar1 = true;
  }
LAB_0042e700:
  if (iVar4 != 0) {
    pcVar6 = (char *)nvram_get(iVar4);
    if (pcVar6 != (char *)0x0) {
      iVar3 = strcmp(pcVar6,"time_upgrade_path");
      if (iVar3 == 0) goto LAB_0042e74c;
    }
    nvram_set("time_upgrade_path",iVar4);
    bVar1 = true;
  }
LAB_0042e74c:
  if (iVar5 == 0) {
LAB_0042e880:
    if (!bVar1) {
      local_240 = 0x6572227b;
      local_23c = 0x303a2274;
      local_238 = 0x7d;
      httpd_cgi_ret(param_1,&local_240,9,4);
      return;
    }
  }
  else {
    pcVar6 = (char *)nvram_get(iVar5);
    if (pcVar6 != (char *)0x0) {
      iVar3 = strcmp(pcVar6,"time_upgrade_time");
      if (iVar3 == 0) goto LAB_0042e880;
    }
    nvram_set("time_upgrade_time",iVar5);
  }
  local_40 = PTR_s_time_version_upgrade_del_sh_005d4810;
  local_3c = DAT_005d4814;
  _eval(&local_40,0,0,0);
  if (iVar2 != 0) {
    iVar2 = J_atoi(iVar2);
    if (iVar2 == 1) {
      local_38 = "time_version_upgrade_add.sh";
      local_2c = 0;
      local_34 = iVar5;
      local_30 = iVar4;
      _eval(&local_38,0,0,0);
    }
  }
  jhl_parm_commit();
  local_240 = 0x6572227b;
  local_23c = 0x303a2274;
  local_238 = 0x7d;
  httpd_cgi_ret(param_1,&local_240,9,4);
  return;
}

