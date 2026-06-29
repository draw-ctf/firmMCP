/* 
 * Function: url_rule_asp 
 * Address: 0x481784 
 * Callers:  
 * Callees: 0x40cca0(httpd_get_parm), 0x40f5f4(httpd_cgi_ret), 0x481410(url_rule_data) 
 */

void url_rule_asp(undefined4 param_1)

{
  int iVar1;
  char *pcVar2;
  char *pcVar3;
  char *pcVar4;
  char *pcVar5;
  char *__s1;
  int iVar6;
  undefined2 *puVar7;
  undefined4 uVar8;
  char acStack_32898 [8];
  char acStack_32890 [4];
  char acStack_3288c [4];
  char cStack_32888;
  char acStack_19898 [102400];
  undefined1 auStack_898 [1024];
  undefined1 auStack_498 [1024];
  undefined *local_98;
  char *local_94;
  char *local_90;
  char *local_8c;
  char *local_88;
  undefined4 local_84;
  undefined *local_80;
  undefined4 local_7c;
  char *local_78;
  int local_74;
  undefined4 local_70;
  char *local_68;
  int local_64;
  char *local_60;
  undefined1 *local_5c;
  undefined4 local_58;
  undefined4 local_54;
  undefined1 *local_50;
  char *local_4c;
  char *local_48;
  char *local_44;
  undefined4 local_40;
  int local_38;
  char *local_34;
  undefined4 local_30;
  undefined4 local_2c;
  
  memset(auStack_498,0,0x400);
  local_38 = 0;
  iVar1 = httpd_get_parm(param_1,"name");
  local_34 = (char *)httpd_get_parm(param_1,"en");
  pcVar2 = (char *)httpd_get_parm(param_1,"ips");
  local_30 = httpd_get_parm(param_1,&DAT_0058b36c);
  local_2c = httpd_get_parm(param_1,"time");
  pcVar3 = (char *)httpd_get_parm(param_1,"act");
  pcVar4 = (char *)httpd_get_parm(param_1,&DAT_00583508);
  pcVar5 = (char *)httpd_get_parm(param_1,"log");
  __s1 = (char *)httpd_get_parm(param_1,&DAT_0057e6f4);
  if ((__s1 == (char *)0x0) ||
     ((((iVar6 = strcmp(__s1,"add"), iVar6 != 0 && (iVar6 = strcmp(__s1,"mod"), iVar6 != 0)) &&
       (iVar6 = strcmp(__s1,"del"), iVar6 != 0)) &&
      ((iVar6 = strcmp(__s1,"def"), iVar6 != 0 && (iVar6 = strcmp(__s1,"delall"), iVar6 != 0)))))) {
    pcVar2 = "{err:\'not opt\'}";
    acStack_3288c[0] = 't';
    acStack_3288c[1] = '\'';
    acStack_3288c[2] = '}';
    acStack_3288c[3] = '\0';
  }
  else {
    iVar6 = strcmp(__s1,"def");
    if (iVar6 != 0) {
      iVar6 = strcmp(__s1,"delall");
      if (iVar6 == 0) {
        local_80 = PTR_s_url_clean_sh_005d4df0;
        local_7c = DAT_005d4df4;
        _eval(&local_80,0,0,0);
      }
      else {
        if (iVar1 == 0) {
          uVar8 = 0x10;
          cStack_32888 = '\0';
          acStack_32898[4] = ':';
          acStack_32898[5] = '\'';
          acStack_32898[6] = 'n';
          acStack_32898[7] = 'o';
          acStack_32890[0] = 't';
          acStack_32890[1] = ' ';
          acStack_32890[2] = 'n';
          acStack_32890[3] = 'a';
          acStack_3288c[0] = 'm';
          acStack_3288c[1] = 'e';
          acStack_3288c[2] = '\'';
          acStack_3288c[3] = '}';
          goto LAB_00481f08;
        }
        iVar6 = strcmp(__s1,"del");
        if ((iVar6 == 0) || (iVar6 = strcmp(__s1,"mod"), iVar6 == 0)) {
          local_78 = "url_del.sh";
          local_70 = 0;
          local_74 = iVar1;
          _eval(&local_78,0,0,0);
          jhl_parm_get("url_rules",acStack_32898,0x19000);
          iVar6 = nvparm_del_str(acStack_32898,0x3c,7,iVar1,0x7c,0,acStack_19898);
          if (iVar6 != 0) {
            local_38 = 1;
          }
        }
        iVar6 = strcmp(__s1,"add");
        if ((iVar6 == 0) || (iVar6 = strcmp(__s1,"mod"), iVar6 == 0)) {
          if ((pcVar2 == (char *)0x0) || (*pcVar2 == '\0')) {
            pcVar2 = "not";
          }
          if ((pcVar5 == (char *)0x0) || (*pcVar5 == '\0')) {
            pcVar5 = "0";
          }
          if ((pcVar4 == (char *)0x0) || (*pcVar4 == '\0')) {
            pcVar4 = "100";
          }
          if ((pcVar3 == (char *)0x0) || (*pcVar3 == '\0')) {
            pcVar3 = "1";
          }
          if ((local_34 == (char *)0x0) || (*local_34 == '\0')) {
            local_34 = "1";
          }
          iVar6 = get_ip_group(pcVar2,auStack_898,0x400);
          if (iVar6 == 0) {
            local_50 = auStack_498;
            local_68 = "url_add.sh";
            local_60 = local_34;
            local_54 = local_2c;
            local_40 = 0;
            local_58 = local_30;
            local_64 = iVar1;
            local_5c = auStack_898;
            local_4c = pcVar5;
            local_48 = pcVar4;
            local_44 = pcVar3;
            _eval(&local_68,0,0,0);
          }
          sprintf(acStack_32898,"%s|%s|%s|%s|%s|%s|%s|%s<",iVar1,local_34,pcVar2,local_30,local_2c,
                  pcVar5,pcVar4,pcVar3);
          if (local_38 == 0) {
            jhl_parm_get("url_rules",acStack_19898);
            strcat(acStack_19898,acStack_32898);
            goto LAB_00481b50;
          }
          strcat(acStack_19898,acStack_32898);
        }
        if (local_38 == 0) goto LAB_00481b88;
      }
LAB_00481b50:
      jhl_parm_set("url_rules",acStack_19898);
      jhl_parm_commit();
LAB_00481b88:
      url_rule_data(param_1);
      return;
    }
    pcVar2 = (char *)httpd_get_parm(param_1,&DAT_00580634);
    puVar7 = (undefined2 *)httpd_get_parm(param_1,&DAT_0058b47c);
    pcVar3 = (char *)httpd_get_parm(param_1,"tiaozhuan");
    pcVar4 = (char *)httpd_get_parm(param_1,"block");
    if ((pcVar2 != (char *)0x0) &&
       (((iVar1 = strcmp(pcVar2,"0"), iVar1 == 0 || (iVar1 = strcmp(pcVar2,"1"), iVar1 == 0)) ||
        (iVar1 = strcmp(pcVar2,"2"), iVar1 == 0)))) {
      if (pcVar4 == (char *)0x0) {
        pcVar4 = "1";
      }
      local_98 = &DAT_00487798;
      local_94 = "url";
      local_90 = "setdef";
      local_84 = 0;
      local_8c = pcVar2;
      local_88 = pcVar4;
      _eval(&local_98,0,0,0);
      jhl_parm_set("urlAct",pcVar2);
      if (puVar7 == (undefined2 *)0x0) {
        puVar7 = &DAT_00584bf0;
      }
      if (pcVar3 == (char *)0x0) {
        pcVar3 = "";
      }
      jhl_parm_set("urlto",puVar7);
      jhl_parm_set("urltoz",pcVar3);
      jhl_parm_set("urlBlock",pcVar4);
      jhl_parm_commit();
      goto LAB_00481b88;
    }
    pcVar2 = "{err:\'def err\'}";
    acStack_3288c[0] = 'r';
    acStack_3288c[1] = '\'';
    acStack_3288c[2] = '}';
    acStack_3288c[3] = '\0';
  }
  uVar8 = 0xf;
  acStack_32898._4_4_ = *(undefined4 *)(pcVar2 + 4);
  acStack_32890 = *(char (*) [4])(pcVar2 + 8);
LAB_00481f08:
  builtin_strncpy(acStack_32898,"{err",4);
  httpd_cgi_ret(param_1,acStack_32898,uVar8,4);
  return;
}

