/* 
 * Function: radius_asp 
 * Address: 0x454788 
 * Callers:  
 * Callees: 0x40cca0(httpd_get_parm), 0x413264(jhl_httpd_reset_user), 0x454598(radius_data) 
 */

void radius_asp(undefined4 param_1)

{
  char *pcVar1;
  char *pcVar2;
  int iVar3;
  undefined **ppuVar4;
  int iVar5;
  int iVar6;
  int iVar7;
  undefined *local_98;
  char *local_94;
  undefined *local_90;
  undefined4 local_8c;
  undefined4 local_88;
  undefined4 local_84;
  undefined *local_80;
  char *local_7c;
  undefined *local_78;
  undefined4 local_74;
  undefined4 local_70;
  undefined4 local_6c;
  undefined *local_68;
  char *local_64;
  undefined2 *local_60;
  undefined4 local_5c;
  undefined2 *local_58;
  undefined4 local_54;
  undefined *local_50;
  char *local_4c;
  undefined2 *local_48;
  undefined4 local_44;
  undefined2 *local_40;
  undefined4 local_3c;
  undefined *local_38;
  undefined *local_34;
  undefined *local_30;
  undefined *local_2c;
  undefined4 local_28;
  
  pcVar1 = (char *)httpd_get_parm(param_1,"en");
  iVar7 = 0;
  iVar5 = 0;
  iVar6 = 0;
  if (pcVar1 != (char *)0x0) {
    pcVar2 = (char *)nvram_get("rd_en");
    if (pcVar2 != (char *)0x0) {
      iVar3 = strcmp(pcVar2,pcVar1);
      if (iVar3 == 0) goto LAB_00454818;
    }
    nvram_set("rd_en",pcVar1);
    iVar5 = 1;
  }
LAB_00454818:
  pcVar1 = (char *)httpd_get_parm(param_1,"auth");
  if (pcVar1 != (char *)0x0) {
    pcVar2 = (char *)nvram_get("rd_auth");
    if (pcVar2 != (char *)0x0) {
      iVar3 = strcmp(pcVar2,pcVar1);
      if (iVar3 == 0) goto LAB_00454884;
    }
    nvram_set("rd_auth",pcVar1);
    iVar5 = iVar5 + 1;
  }
LAB_00454884:
  pcVar1 = (char *)httpd_get_parm(param_1,&DAT_005863c8);
  if (pcVar1 != (char *)0x0) {
    pcVar2 = (char *)nvram_get("rd_acct");
    if (pcVar2 != (char *)0x0) {
      iVar3 = strcmp(pcVar2,pcVar1);
      if (iVar3 == 0) goto LAB_004548f0;
    }
    nvram_set("rd_acct",pcVar1);
    iVar5 = iVar5 + 1;
  }
LAB_004548f0:
  pcVar1 = (char *)httpd_get_parm(param_1,"key");
  if (pcVar1 != (char *)0x0) {
    pcVar2 = (char *)nvram_get("rd_key");
    if (pcVar2 != (char *)0x0) {
      iVar3 = strcmp(pcVar2,pcVar1);
      if (iVar3 == 0) goto LAB_0045495c;
    }
    nvram_set("rd_key",pcVar1);
    iVar5 = iVar5 + 1;
  }
LAB_0045495c:
  pcVar1 = (char *)httpd_get_parm(param_1,&DAT_00582880);
  if (pcVar1 != (char *)0x0) {
    pcVar2 = (char *)nvram_get("rd_ip");
    if (pcVar2 != (char *)0x0) {
      iVar3 = strcmp(pcVar2,pcVar1);
      if (iVar3 == 0) goto LAB_004549c8;
    }
    nvram_set("rd_ip",pcVar1);
    iVar6 = 1;
  }
LAB_004549c8:
  pcVar1 = (char *)httpd_get_parm(param_1,&DAT_00580534);
  if (pcVar1 != (char *)0x0) {
    pcVar2 = (char *)nvram_get("rd_dev");
    if (pcVar2 != (char *)0x0) {
      iVar3 = strcmp(pcVar2,pcVar1);
      if (iVar3 == 0) goto LAB_00454a34;
    }
    nvram_set("rd_dev",pcVar1);
    iVar6 = iVar6 + 1;
  }
LAB_00454a34:
  pcVar1 = (char *)httpd_get_parm(param_1,"id");
  if (pcVar1 != (char *)0x0) {
    pcVar2 = (char *)nvram_get("rd_id");
    if (pcVar2 != (char *)0x0) {
      iVar3 = strcmp(pcVar2,pcVar1);
      if (iVar3 == 0) goto LAB_00454aa0;
    }
    nvram_set("rd_id",pcVar1);
    iVar5 = iVar5 + 1;
  }
LAB_00454aa0:
  pcVar1 = (char *)httpd_get_parm(param_1,&DAT_005863d0);
  if (pcVar1 != (char *)0x0) {
    pcVar2 = (char *)nvram_get("rd_coa");
    if (pcVar2 != (char *)0x0) {
      iVar3 = strcmp(pcVar2,pcVar1);
      if (iVar3 == 0) goto LAB_00454b0c;
    }
    nvram_set("rd_coa",pcVar1);
    iVar5 = iVar5 + 1;
  }
LAB_00454b0c:
  pcVar1 = (char *)httpd_get_parm(param_1,"get_user");
  if (pcVar1 != (char *)0x0) {
    pcVar2 = (char *)nvram_get("rd_get_user");
    if (pcVar2 != (char *)0x0) {
      iVar3 = strcmp(pcVar2,pcVar1);
      if (iVar3 == 0) goto LAB_00454b78;
    }
    nvram_set("rd_get_user",pcVar1);
    iVar6 = iVar6 + 1;
  }
LAB_00454b78:
  pcVar1 = (char *)httpd_get_parm(param_1,"auth_mode");
  if (pcVar1 != (char *)0x0) {
    pcVar2 = (char *)nvram_get("rd_auth_mode");
    if (pcVar2 != (char *)0x0) {
      iVar3 = strcmp(pcVar2,pcVar1);
      if (iVar3 == 0) goto LAB_00454be4;
    }
    nvram_set("rd_auth_mode",pcVar1);
    iVar6 = iVar6 + 1;
  }
LAB_00454be4:
  pcVar1 = (char *)httpd_get_parm(param_1,"user");
  if (pcVar1 != (char *)0x0) {
    pcVar2 = (char *)nvram_get("http_hadmin");
    if (pcVar2 != (char *)0x0) {
      iVar3 = strcmp(pcVar2,pcVar1);
      if (iVar3 == 0) goto LAB_00454c50;
    }
    nvram_set("http_hadmin",pcVar1);
    iVar7 = 1;
  }
LAB_00454c50:
  pcVar1 = (char *)httpd_get_parm(param_1,&DAT_00585b94);
  if (pcVar1 != (char *)0x0) {
    pcVar2 = (char *)nvram_get("http_hadminpwd");
    if (pcVar2 != (char *)0x0) {
      iVar3 = strcmp(pcVar2,pcVar1);
      if (iVar3 == 0) goto LAB_00454cbc;
    }
    nvram_set("http_hadminpwd",pcVar1);
    iVar7 = iVar7 + 1;
  }
LAB_00454cbc:
  if (((iVar7 == 0) && (iVar5 == 0)) && (iVar6 == 0)) goto LAB_00454cf0;
  jhl_parm_commit();
  if (iVar7 != 0) {
    jhl_httpd_reset_user();
  }
  if (iVar6 == 0) goto LAB_00454cf0;
  pcVar1 = (char *)nvram_get("rd_en");
  if (pcVar1 == (char *)0x0) {
LAB_00454e24:
    local_4c = "radiusset";
    local_50 = &DAT_00487798;
    local_48 = &DAT_00584bf0;
    local_5c = jhl_nv_get_def("rd_get_user");
    local_68 = local_50;
    local_64 = local_4c;
    local_60 = local_48;
    local_3c = 0;
    local_54 = 0;
    ppuVar4 = &local_68;
    local_58 = &DAT_00584bf0;
    local_44 = local_5c;
    local_40 = &DAT_00584bf0;
  }
  else {
    iVar6 = strcmp(pcVar1,"1");
    if (iVar6 != 0) goto LAB_00454e24;
    local_80 = &DAT_00487798;
    local_7c = "radiusset";
    local_78 = &DAT_00584384;
    local_74 = jhl_nv_get_def("rd_get_user");
    local_88 = jhl_nv_get_def("rd_auth_mode");
    local_94 = local_7c;
    local_98 = local_80;
    local_8c = local_74;
    local_90 = local_78;
    ppuVar4 = &local_98;
    local_6c = 0;
    local_84 = 0;
    local_70 = local_88;
  }
  _eval(ppuVar4,0,0,0);
LAB_00454cf0:
  if (iVar5 == 0) {
    radius_data(param_1);
    return;
  }
  jhl_setwanxx();
  local_28 = DAT_005d4980;
  local_38 = PTR_DAT_005d4970;
  local_34 = PTR_s_user_005d4974;
  local_30 = PTR_s_rd_down_all_005d4978;
  local_2c = PTR_s_all_005d497c;
  _eval(&local_38,0,0,0);
  sleep(1);
  radius_server_start();
  radius_data(param_1);
  return;
}

