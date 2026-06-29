/* 
 * Function: ips_group_asp 
 * Address: 0x470744 
 * Callers:  
 * Callees: 0x40cca0(httpd_get_parm), 0x40f5f4(httpd_cgi_ret), 0x46eb70(group_template_data) 
 */

void ips_group_asp(undefined4 param_1)

{
  char *pcVar1;
  undefined **ppuVar2;
  char *pcVar3;
  char *pcVar4;
  char *__s1;
  int iVar5;
  int iVar6;
  undefined4 uVar7;
  char acStack_32060 [12];
  char acStack_32054 [4];
  char cStack_32050;
  char acStack_19060 [102400];
  int local_60;
  char *local_5c;
  char *local_58;
  undefined4 local_54;
  char *local_50;
  undefined **local_4c;
  char *local_48;
  char *local_44;
  int local_40;
  int local_3c;
  undefined4 local_38;
  char *local_34;
  undefined4 local_30;
  char *local_2c;
  
  local_3c = httpd_get_parm(param_1,"name");
  local_40 = 0;
  local_38 = httpd_get_parm(param_1,"ips");
  pcVar1 = (char *)httpd_get_parm(param_1,"ports");
  ppuVar2 = (undefined **)httpd_get_parm(param_1,"dns_name");
  local_34 = (char *)httpd_get_parm(param_1,"dns_id");
  local_30 = httpd_get_parm(param_1,"old_dns_id");
  pcVar3 = (char *)httpd_get_parm(param_1,&DAT_0058797c);
  pcVar4 = (char *)httpd_get_parm(param_1,&DAT_00589370);
  local_2c = (char *)httpd_get_parm(param_1,"id");
  __s1 = (char *)httpd_get_parm(param_1,&DAT_0057e6f4);
  if ((__s1 == (char *)0x0) ||
     (((iVar5 = strcmp(__s1,"add"), iVar5 != 0 && (iVar5 = strcmp(__s1,"mod"), iVar5 != 0)) &&
      (iVar5 = strcmp(__s1,"del"), iVar5 != 0)))) {
    uVar7 = 0xf;
    acStack_32054[0] = 't';
    acStack_32054[1] = '\'';
    acStack_32054[2] = '}';
    acStack_32054[3] = '\0';
    acStack_32060[8] = 't';
    acStack_32060[9] = ' ';
    acStack_32060[10] = 'o';
    acStack_32060[0xb] = 'p';
LAB_00470cc4:
    builtin_strncpy(acStack_32060,"{err:\'no",8);
    httpd_cgi_ret(param_1,acStack_32060,uVar7,4);
    return;
  }
  if (local_3c == 0) {
    uVar7 = 0x10;
    cStack_32050 = '\0';
    acStack_32060[8] = 't';
    acStack_32060[9] = ' ';
    acStack_32060[10] = 'n';
    acStack_32060[0xb] = 'a';
    acStack_32054[0] = 'm';
    acStack_32054[1] = 'e';
    acStack_32054[2] = '\'';
    acStack_32054[3] = '}';
    goto LAB_00470cc4;
  }
  local_60 = local_3c;
  iVar5 = strcmp(__s1,"del");
  if (iVar5 == 0) {
    iVar5 = set_group_to_kernel(PTR_s_ips_group_005cfadc,__s1,&local_60);
    if (iVar5 < 0) goto LAB_00470c08;
    jhl_parm_get(PTR_s_ips_group_005cfadc,acStack_32060,0x19000);
    iVar5 = nvparm_del_str(acStack_32060,0x3c,10,local_3c,0x7c,0,acStack_19060);
    if (iVar5 == 0) goto LAB_00470c08;
    mod_dns_group_act(local_34,&DAT_00584bf0);
  }
  else {
    iVar5 = strcmp(__s1,"add");
    if ((iVar5 != 0) && (iVar5 = strcmp(__s1,"mod"), iVar5 != 0)) goto LAB_00470c08;
    local_54 = local_38;
    if ((pcVar1 == (char *)0x0) || (*pcVar1 == '\0')) {
      pcVar1 = "not";
    }
    if ((ppuVar2 == (undefined **)0x0) || (*(char *)ppuVar2 == '\0')) {
      ppuVar2 = &PTR_DAT_0058371c;
    }
    if ((local_34 == (char *)0x0) || (*local_34 == '\0')) {
      local_34 = "0";
    }
    local_48 = local_34;
    if ((pcVar3 == (char *)0x0) || (*pcVar3 == '\0')) {
      pcVar3 = "1";
    }
    if ((pcVar4 == (char *)0x0) || (*pcVar4 == '\0')) {
      pcVar4 = "all";
    }
    if ((local_2c == (char *)0x0) || (*local_2c == '\0')) {
      local_2c = "0";
    }
    local_5c = local_2c;
    local_58 = pcVar4;
    local_50 = pcVar1;
    local_4c = ppuVar2;
    local_44 = pcVar3;
    iVar5 = set_group_to_kernel(PTR_s_ips_group_005cfadc,__s1,&local_60);
    if (iVar5 < 0) goto LAB_00470c08;
    iVar6 = strcmp(__s1,"mod");
    if (iVar6 == 0) {
      jhl_parm_get(PTR_s_ips_group_005cfadc,acStack_32060,0x19000);
      iVar6 = nvparm_del_str(acStack_32060,0x3c,10,local_3c,0x7c,0,acStack_19060);
      if (iVar6 != 0) {
        local_40 = 1;
        mod_dns_group_act(local_30,&DAT_00584bf0);
      }
    }
    sprintf(acStack_32060,"%s|%d|%s|%s|%s|%s|%s|%s<",local_60,iVar5,local_58,local_54,local_50,
            local_4c,local_48,local_44);
    if (local_40 == 0) {
      jhl_parm_get(PTR_s_ips_group_005cfadc,acStack_19060);
      strcmp(acStack_19060," ");
      strcat(acStack_19060,acStack_32060);
      local_40 = 1;
    }
    else {
      strcat(acStack_19060,acStack_32060);
    }
    mod_dns_group_act(local_34,"1");
    if (local_40 == 0) goto LAB_00470c08;
  }
  jhl_parm_set(PTR_s_ips_group_005cfadc,acStack_19060);
  jhl_parm_commit();
LAB_00470c08:
  group_template_data(param_1,PTR_s_ips_group_005cfadc);
  return;
}

