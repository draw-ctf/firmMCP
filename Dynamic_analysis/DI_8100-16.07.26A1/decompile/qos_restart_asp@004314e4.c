/* 
 * Function: qos_restart_asp 
 * Address: 0x4314e4 
 * Callers:  
 * Callees: 0x40cca0(httpd_get_parm), 0x40f5f4(httpd_cgi_ret) 
 */

void qos_restart_asp(undefined4 param_1)

{
  char *pcVar1;
  char *__s1;
  int iVar2;
  int iVar3;
  undefined4 uVar4;
  int iVar5;
  undefined4 local_120;
  undefined4 local_11c;
  undefined4 local_118;
  undefined *local_58;
  undefined *local_54;
  char *local_50;
  char *local_4c;
  undefined *local_48;
  undefined4 local_44;
  undefined *local_40;
  undefined *local_3c;
  char *local_38;
  char *local_34;
  undefined *local_30;
  undefined4 local_2c;
  
  pcVar1 = (char *)httpd_get_parm(param_1,"iface");
  __s1 = (char *)httpd_get_parm(param_1,"action");
  if ((pcVar1 == (char *)0x0) || (__s1 == (char *)0x0)) {
    local_118 = 0x7d2772;
    local_120 = 0x67736d7b;
    local_11c = 0x7265273a;
    httpd_cgi_ret(param_1,&local_120,0xb,4);
    return;
  }
  iVar2 = strcmp(pcVar1,"all");
  if (iVar2 == 0) {
    iVar5 = 0;
    iVar2 = sq_file_get_max_wan();
    if (0 < iVar2) {
      do {
        pcVar1 = (char *)jhl_get_wan_name(iVar5);
        if ((pcVar1 != (char *)0x0) && (*pcVar1 != '\0')) {
          iVar3 = strcmp(__s1,"stop");
          if ((iVar3 == 0) || (iVar3 = strcmp(__s1,"restart"), iVar3 == 0)) {
            local_58 = &DAT_00487798;
            local_50 = "set";
            local_44 = 0;
            local_54 = &DAT_00582928;
            local_4c = pcVar1;
            local_48 = &DAT_0057e6cc;
            _eval(&local_58,0,0,0);
          }
          iVar3 = strcmp(__s1,"start");
          if ((iVar3 == 0) || (iVar3 = strcmp(__s1,"restart"), iVar3 == 0)) {
            start_qos_iface(iVar5,pcVar1);
          }
        }
        iVar5 = iVar5 + 1;
      } while (iVar5 < iVar2);
    }
    goto LAB_004316ac;
  }
  iVar2 = J_atoi(pcVar1);
  if (iVar2 < 100) {
    pcVar1 = (char *)jhl_get_wan_name(iVar2);
LAB_00431888:
    if (pcVar1 == (char *)0x0) goto LAB_004316ac;
  }
  else {
    uVar4 = jhl_vpnget("vpn_link",iVar2 + -100);
    pcVar1 = (char *)nvram_get(uVar4);
    if (pcVar1 != (char *)0x0) goto LAB_00431888;
    pcVar1 = "";
  }
  if (*pcVar1 != '\0') {
    iVar5 = strcmp(__s1,"stop");
    if ((iVar5 == 0) || (iVar5 = strcmp(__s1,"restart"), iVar5 == 0)) {
      local_40 = &DAT_00487798;
      local_3c = &DAT_00582928;
      local_38 = "set";
      local_30 = &DAT_0057e6cc;
      local_2c = 0;
      local_34 = pcVar1;
      _eval(&local_40,0,0,0);
    }
    iVar5 = strcmp(__s1,"start");
    if ((iVar5 == 0) || (iVar5 = strcmp(__s1,"restart"), iVar5 == 0)) {
      start_qos_iface(iVar2,pcVar1);
    }
  }
LAB_004316ac:
  local_120 = 0x67736d7b;
  local_11c = 0x6b6f273a;
  local_118 = CONCAT22((ushort)local_118._3_1_ << 8,0x7d27);
  httpd_cgi_ret(param_1,&local_120,10,4);
  return;
}

