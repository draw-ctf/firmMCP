/* 
 * Function: wan_3g_set 
 * Address: 0x455c78 
 * Callers:  
 * Callees: 0x40cca0(httpd_get_parm), 0x4559e8(wan_3g_data) 
 */

void wan_3g_set(undefined4 param_1)

{
  int iVar1;
  int iVar2;
  char *pcVar3;
  int iVar4;
  int iVar5;
  char *pcVar6;
  int iVar7;
  undefined4 uVar8;
  char *pcVar9;
  code *pcVar10;
  char local_48 [16];
  int local_38;
  int local_34;
  int local_30;
  int local_2c;
  
  local_38 = httpd_get_parm(param_1,"wan_3g_isp");
  local_34 = httpd_get_parm(param_1,"wan_3g_apn");
  local_30 = httpd_get_parm(param_1,"wan_3g_dial");
  iVar1 = httpd_get_parm(param_1,"wan_3g_pin");
  local_2c = httpd_get_parm(param_1,"wan_3g_user");
  iVar2 = httpd_get_parm(param_1,"wan_3g_pass");
  pcVar3 = (char *)httpd_get_parm(param_1,"wan_3g_connect_mode");
  iVar4 = httpd_get_parm(param_1,"g3_warn_bytes");
  iVar5 = httpd_get_parm(param_1,"g3_warn_time");
  pcVar6 = (char *)jhl_get_3g_iface();
  iVar7 = httpd_get_parm(param_1,"wan_3g_enable_dk");
  if (iVar7 != 0) {
    nvram_set("wan_3g_enable_dk",iVar7);
    iVar7 = J_atoi(iVar7);
    if (iVar7 == 0) {
      pcVar9 = "disable";
    }
    else {
      pcVar9 = "enable";
    }
    nvram_set("wan_3g_enable",pcVar9);
  }
  if (local_38 != 0) {
    nvram_set("wan_3g_isp",local_38);
  }
  if (local_34 != 0) {
    nvram_set("wan_3g_apn",local_34);
  }
  if (local_30 != 0) {
    nvram_set("wan_3g_dial",local_30);
  }
  if (iVar1 != 0) {
    nvram_set("wan_3g_pin",iVar1);
  }
  if (local_2c != 0) {
    nvram_set("wan_3g_user",local_2c);
  }
  if (iVar2 != 0) {
    nvram_set("wan_3g_pass",iVar2);
  }
  if (pcVar3 != (char *)0x0) {
    nvram_set("wan_3g_connect_mode",pcVar3);
  }
  if (iVar4 != 0) {
    nvram_set("g3_warn_bytes",iVar4);
  }
  if (iVar5 != 0) {
    nvram_set("g3_warn_time",iVar5);
  }
  pcVar9 = "/var/lig/mdu/orayusertype%d_%d";
  if ((int)pcVar6 < 0) goto LAB_0045602c;
  pcVar9 = (char *)nvram_get("wan_3g_enable");
  if (pcVar9 == (char *)0x0) {
    pcVar9 = "";
  }
  iVar1 = strncmp(pcVar9,"enable",6);
  if (iVar1 == 0) {
    local_48[0] = '\0';
    local_48[1] = '\0';
    local_48[2] = '\0';
    local_48[3] = '\0';
    local_48[4] = '\0';
    local_48[5] = '\0';
    local_48[6] = '\0';
    local_48[7] = '\0';
    local_48[8] = '\0';
    local_48[9] = '\0';
    local_48[10] = '\0';
    local_48[0xb] = '\0';
    local_48[0xc] = '\0';
    local_48[0xd] = '\0';
    local_48[0xe] = '\0';
    local_48[0xf] = '\0';
    sprintf(local_48,"ppp%d",pcVar6);
    jhl_set_wan_name(pcVar6,local_48);
    uVar8 = jhl_nvget("wan_proto",pcVar6);
    nvram_set(uVar8,&DAT_0058275c);
    iVar1 = strncmp(pcVar3,"auto",4);
    if (iVar1 == 0) {
      pcVar10 = jhl_start_redial;
    }
    else {
      jhl_stop_redial(pcVar6);
      jhl_stop_3g(pcVar6);
      pcVar10 = system;
      pcVar6 = "echo -n \"WAN 3G manual connect\" >/var/3gstatus";
    }
  }
  else {
    jhl_stop_redial(pcVar6);
    uVar8 = jhl_nvget("wan_proto",pcVar6);
    pcVar3 = (char *)nvram_get(uVar8);
    if (pcVar3 == (char *)0x0) {
LAB_004560d8:
      pcVar10 = jhl_stop_3g;
    }
    else {
      iVar1 = strcmp(pcVar3,"4G");
      pcVar10 = jhl_stop_wan;
      if (iVar1 != 0) goto LAB_004560d8;
    }
    (*pcVar10)(pcVar6);
    pcVar10 = system;
    pcVar6 = "echo -n \"WAN 3G disable\" >/var/3gstatus";
  }
  (*pcVar10)(pcVar6);
  iVar1 = 0;
  while( true ) {
    iVar2 = sq_file_get_max_wan();
    pcVar9 = "wan_ifname";
    if (iVar2 <= iVar1) break;
    uVar8 = jhl_nvget("wan_ifname",iVar1);
    pcVar3 = (char *)nvram_get(uVar8);
    if (pcVar3 == (char *)0x0) {
      pcVar3 = "";
    }
    pcVar9 = "wan_down";
    if (*pcVar3 == '\0') break;
    uVar8 = jhl_nvget("wan_down",iVar1);
    pcVar6 = (char *)nvram_get(uVar8);
    if (((pcVar6 == (char *)0x0) || (iVar2 = strcmp(pcVar6,"1"), iVar2 != 0)) &&
       (iVar2 = jhl_iface_link_up_check(pcVar3,iVar1), iVar2 == 0)) {
      mr_set(iVar1);
      iVar1 = iVar1 + 1;
    }
    else {
      iVar1 = iVar1 + 1;
    }
  }
LAB_0045602c:
  jhl_parm_commit(pcVar9);
  wan_3g_data(param_1);
  return;
}

