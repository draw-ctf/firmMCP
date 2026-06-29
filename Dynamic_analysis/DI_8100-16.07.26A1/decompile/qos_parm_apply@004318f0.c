/* 
 * Function: qos_parm_apply 
 * Address: 0x4318f0 
 * Callers: 0x41c430(wan_webset), 0x42b95c(save_variables), 0x43267c(FUN_0043267c), 0x46e300(vpn_client_asp) 
 * Callees:  
 */

undefined4 qos_parm_apply(int param_1,char *param_2,int param_3)

{
  bool bVar1;
  undefined4 uVar2;
  char *pcVar3;
  int iVar4;
  code *pcVar5;
  char *local_6e8;
  undefined *local_6e4;
  char *local_6e0;
  char *local_6dc;
  undefined *local_6d8;
  undefined *local_6d4;
  undefined *local_6d0;
  undefined *local_6cc;
  char *local_6c8;
  char *local_6c4;
  undefined *local_6c0;
  undefined *local_6bc;
  undefined *local_6b8;
  undefined *local_6b4;
  char *local_6a8;
  char *local_6a4;
  char acStack_668 [512];
  char acStack_468 [512];
  char acStack_268 [512];
  undefined *local_68;
  undefined *local_64;
  char *local_60;
  char *local_5c;
  char *local_58;
  undefined *local_54;
  char *local_50;
  char *local_4c;
  undefined *local_48;
  undefined *local_44;
  undefined *local_40;
  undefined *local_3c;
  char *local_38;
  char *local_34;
  undefined *local_30;
  undefined *local_2c;
  undefined *local_28;
  undefined *local_24;
  undefined4 local_20;
  
  if (param_2 == (char *)0x0) {
    return 0xffffffff;
  }
  bVar1 = param_1 < 100;
  if (bVar1) {
    uVar2 = jhl_nvget("qos_dk",param_1);
    pcVar3 = (char *)nvram_get(uVar2);
  }
  else {
    uVar2 = jhl_vpnget("vpnqos_dk",param_1 + -100);
    pcVar3 = (char *)nvram_get(uVar2);
  }
  if ((pcVar3 == (char *)0x0) || (*pcVar3 == '\0')) {
    strncpy(acStack_668,"on|hi|0|0|75|85|1000|2000|5|10|4|1500|8|16",0x200);
    iVar4 = split_string(acStack_668,0x7c,&local_6e8,0xe);
  }
  else {
    strncpy(acStack_668,pcVar3,0x200);
    iVar4 = split_string(acStack_668,0x7c,&local_6e8,0xe);
  }
  if (iVar4 < 0xe) {
    local_6e4 = &DAT_00582d90;
    local_6d8 = &DAT_00582d94;
    local_6d4 = &DAT_00582d98;
    local_6d0 = &DAT_00582d9c;
    local_6cc = &DAT_00582da4;
    local_6c8 = "5";
    local_6c4 = "10";
    local_6c0 = &DAT_00588124;
    local_6bc = &DAT_00582dac;
    local_6b8 = &DAT_00589b5c;
    local_6b4 = &DAT_0058286c;
  }
  local_6e8 = "on";
  strncpy(acStack_468,param_2,0x200);
  iVar4 = split_string(acStack_468,0x7c,&local_6a8,0xe);
  uVar2 = 0xffffffff;
  if (iVar4 == 2) {
    iVar4 = strcmp(local_6e0,local_6a8);
    if ((iVar4 == 0) && (iVar4 = strcmp(local_6dc,local_6a4), iVar4 == 0)) {
      return 0xffffffff;
    }
    local_6e0 = local_6a8;
    local_6dc = local_6a4;
    if (param_3 != 0) {
      if (bVar1) {
        pcVar3 = (char *)jhl_get_wan_name(param_1);
      }
      else {
        uVar2 = jhl_vpnget("vpn_link",param_1 + -100);
        pcVar3 = (char *)nvram_get(uVar2);
        if (pcVar3 == (char *)0x0) {
          pcVar3 = "";
        }
      }
      iVar4 = jhl_get_wan_proto(param_1);
      if (((pcVar3 != (char *)0x0) && (*pcVar3 != '\0')) && (iVar4 != 0)) {
        local_68 = &DAT_00487798;
        local_64 = &DAT_00582928;
        local_60 = "set";
        local_54 = local_6e4;
        local_58 = local_6e8;
        local_4c = local_6dc;
        local_50 = local_6e0;
        local_44 = local_6d4;
        local_48 = local_6d8;
        local_3c = local_6cc;
        local_40 = local_6d0;
        local_34 = local_6c4;
        local_38 = local_6c8;
        local_2c = local_6bc;
        local_30 = local_6c0;
        local_28 = local_6b8;
        local_24 = local_6b4;
        local_20 = 0;
        local_5c = pcVar3;
        _eval(&local_68,0,0,0);
        mr_set(param_1);
      }
    }
    sprintf(acStack_268,"%s|%s|%s|%s|%s|%s|%s|%s|%s|%s|%s|%s|%s|%s",local_6e8,local_6e4,local_6e0,
            local_6dc,local_6d8,local_6d4,local_6d0,local_6cc,local_6c8,local_6c4,local_6c0,
            local_6bc,local_6b8,local_6b4);
    if (bVar1) {
      pcVar5 = jhl_nvget;
      pcVar3 = "qos_dk";
    }
    else {
      pcVar5 = jhl_vpnget;
      param_1 = param_1 + -100;
      pcVar3 = "vpnqos_dk";
    }
    uVar2 = (*pcVar5)(pcVar3,param_1);
    nvram_set(uVar2,acStack_268);
    uVar2 = 0;
  }
  return uVar2;
}

