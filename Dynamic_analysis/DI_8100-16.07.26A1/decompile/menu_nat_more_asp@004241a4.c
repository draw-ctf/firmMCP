/* 
 * Function: menu_nat_more_asp 
 * Address: 0x4241a4 
 * Callers:  
 * Callees: 0x40cca0(httpd_get_parm), 0x40f5f4(httpd_cgi_ret), 0x423664(menu_nat_more_data), 0x423900(jhl_nat_more_add_iface), 0x4239f8(jhl_nat_more_del_iface), 0x423af0(jhl_nat_more_add_wanip), 0x423e60(jhl_nat_more_del_wanip) 
 */

void menu_nat_more_asp(undefined4 param_1)

{
  int iVar1;
  char *pcVar2;
  char *pcVar3;
  char *__s1;
  char *pcVar4;
  int iVar5;
  int iVar6;
  undefined4 uVar7;
  char *pcVar8;
  undefined4 uVar9;
  undefined4 uVar10;
  undefined4 uVar11;
  undefined4 *puVar12;
  char *pcVar13;
  char *pcVar14;
  char *pcVar15;
  char local_5080 [4];
  char local_507c [4];
  char local_5078 [4];
  char local_5074 [4];
  char local_5070 [2];
  char local_506e;
  char local_2880 [10240];
  char *local_80;
  char *local_7c;
  char *local_78;
  char *local_74;
  char *local_70;
  char *local_6c;
  char *local_68;
  char *local_64;
  char *local_60;
  int local_5c;
  int local_50;
  char *local_4c;
  char *local_48;
  char *local_44;
  char *local_40;
  char *local_3c;
  char *local_38;
  char *local_30;
  int local_2c;
  
  iVar1 = httpd_get_parm(param_1,&DAT_00580538);
  local_50 = 0;
  local_4c = (char *)httpd_get_parm(param_1,"en");
  local_48 = (char *)httpd_get_parm(param_1,"nat_inter_en");
  local_44 = (char *)httpd_get_parm(param_1,"src_addr");
  local_40 = (char *)httpd_get_parm(param_1,"src_netmask");
  pcVar2 = (char *)httpd_get_parm(param_1,"target_addr_type");
  pcVar3 = (char *)httpd_get_parm(param_1,"target_addr");
  local_3c = (char *)httpd_get_parm(param_1,"target_netmask");
  local_38 = (char *)httpd_get_parm(param_1,"to_address");
  __s1 = (char *)httpd_get_parm(param_1,"interface");
  pcVar4 = (char *)httpd_get_parm(param_1,&DAT_0057e6f4);
  if ((pcVar4 == (char *)0x0) ||
     (((iVar5 = strcmp(pcVar4,"add"), iVar5 != 0 && (iVar5 = strcmp(pcVar4,"mod"), iVar5 != 0)) &&
      (iVar5 = strcmp(pcVar4,"del"), iVar5 != 0)))) {
    uVar7 = 0x11;
    local_5080[0] = '{';
    local_5080[1] = '\"';
    local_5080[2] = 'e';
    local_5080[3] = 'r';
    local_5070[0] = '}';
    local_5070[1] = '\0';
    local_507c[0] = 'r';
    local_507c[1] = '\"';
    local_507c[2] = ':';
    local_507c[3] = '\"';
    local_5078[0] = 'n';
    local_5078[1] = 'o';
    local_5078[2] = 't';
    local_5078[3] = ' ';
    local_5074[0] = 'o';
    local_5074[1] = 'p';
    local_5074[2] = 't';
    local_5074[3] = '\"';
    goto LAB_00424760;
  }
  if (iVar1 == 0) {
    uVar7 = 0x12;
    local_5080[0] = '{';
    local_5080[1] = '\"';
    local_5080[2] = 'e';
    local_5080[3] = 'r';
    local_506e = '\0';
    local_507c[0] = 'r';
    local_507c[1] = '\"';
    local_507c[2] = ':';
    local_507c[3] = '\"';
    local_5078[0] = 'n';
    local_5078[1] = 'o';
    local_5078[2] = 't';
    local_5078[3] = ' ';
    local_5074[0] = 'n';
    local_5074[1] = 'a';
    local_5074[2] = 'm';
    local_5074[3] = 'e';
    local_5070[0] = '\"';
    local_5070[1] = '}';
    goto LAB_00424760;
  }
  iVar5 = strcmp(pcVar4,"del");
  if ((iVar5 == 0) || (iVar5 = strcmp(pcVar4,"mod"), iVar5 == 0)) {
    jhl_parm_get("nat_list_more",local_5080,0x2800);
    iVar5 = nvparm_get_str(local_5080,0x3c,0xc,iVar1,0x7c,9,&local_80);
    if ((iVar5 != 0) && (iVar5 = strcmp(local_80,"1"), iVar5 == 0)) {
      iVar5 = strcmp(local_7c,"1");
      if (iVar5 == 0) {
        jhl_nat_more_del_iface(local_78,local_74);
      }
      pcVar15 = local_64;
      iVar5 = strcmp(local_64,"255");
      if (iVar5 != 0) {
        uVar7 = J_atoi(pcVar15);
        jhl_nat_more_del_wanip(uVar7,local_60);
      }
    }
    memset(local_5080,0,0x2800);
    jhl_parm_get("nat_list_more",local_5080,0x2800);
    iVar5 = nvparm_del_str(local_5080,0x3c,0xc,iVar1,0x7c,9,local_2880);
    if (iVar5 != 0) {
      local_50 = 1;
    }
  }
  iVar5 = strcmp(pcVar4,"add");
  if (iVar5 == 0) {
LAB_004248e8:
    jhl_parm_get("nat_list_more",local_2880,0x2800);
    iVar5 = nvparm_find_str(local_2880,0x3c,0xc,iVar1,0x7c,9);
    if (iVar5 != 0) {
      pcVar3 = local_5080;
      puVar12 = &DAT_0058057c;
      do {
        uVar7 = *puVar12;
        uVar9 = puVar12[1];
        uVar10 = puVar12[2];
        uVar11 = puVar12[3];
        puVar12 = puVar12 + 4;
        *(undefined4 *)pcVar3 = uVar7;
        *(undefined4 *)(pcVar3 + 4) = uVar9;
        *(undefined4 *)(pcVar3 + 8) = uVar10;
        *(undefined4 *)(pcVar3 + 0xc) = uVar11;
        pcVar3 = pcVar3 + 0x10;
      } while (puVar12 != (undefined4 *)&DAT_0058059c);
      uVar7 = 0x21;
      pcVar3[0] = '}';
      pcVar3[1] = '\0';
LAB_00424760:
      httpd_cgi_ret(param_1,local_5080,uVar7,4);
      return;
    }
LAB_0042449c:
    if ((local_4c == (char *)0x0) || (*local_4c == '\0')) {
      local_4c = "0";
    }
    local_80 = local_4c;
    if ((local_48 == (char *)0x0) || (*local_48 == '\0')) {
      local_48 = "0";
    }
    local_7c = local_48;
    if ((local_44 == (char *)0x0) || (*local_44 == '\0')) {
      local_44 = "0.0.0.0";
    }
    pcVar4 = local_44;
    local_78 = local_44;
    if ((local_40 == (char *)0x0) || (*local_40 == '\0')) {
      local_40 = "0.0.0.0";
    }
    pcVar15 = local_40;
    local_74 = local_40;
    if ((pcVar2 == (char *)0x0) || (*pcVar2 == '\0')) {
      pcVar2 = "0";
    }
    if ((pcVar3 == (char *)0x0) || (*pcVar3 == '\0')) {
      pcVar3 = "0.0.0.0";
    }
    if ((local_3c == (char *)0x0) || (*local_3c == '\0')) {
      local_3c = "0.0.0.0";
    }
    pcVar14 = local_3c;
    local_68 = local_3c;
    if ((__s1 == (char *)0x0) || (*__s1 == '\0')) {
      __s1 = "255";
    }
    if ((local_38 == (char *)0x0) || (*local_38 == '\0')) {
      local_38 = "";
    }
    pcVar13 = local_38;
    local_30 = local_48;
    local_60 = local_38;
    local_70 = pcVar2;
    local_6c = pcVar3;
    local_64 = __s1;
    local_5c = iVar1;
    local_2c = iVar1;
    iVar5 = strcmp(local_4c,"1");
    pcVar8 = local_30;
    iVar1 = local_2c;
    if (iVar5 == 0) {
      iVar1 = strcmp(local_48,"1");
      if (iVar1 == 0) {
        jhl_nat_more_add_iface(local_44,local_40);
        __s1 = local_64;
      }
      iVar5 = strcmp(__s1,"255");
      pcVar8 = local_7c;
      iVar1 = local_5c;
      pcVar13 = local_60;
      pcVar14 = local_68;
      pcVar3 = local_6c;
      pcVar2 = local_70;
      pcVar15 = local_74;
      pcVar4 = local_78;
      if (iVar5 != 0) {
        uVar7 = J_atoi(__s1);
        jhl_nat_more_add_wanip(uVar7,local_60);
        pcVar8 = local_7c;
        iVar1 = local_5c;
        pcVar13 = local_60;
        pcVar14 = local_68;
        pcVar3 = local_6c;
        __s1 = local_64;
        pcVar2 = local_70;
        pcVar15 = local_74;
        pcVar4 = local_78;
      }
    }
    local_80 = local_4c;
    sprintf(local_5080,"%s|%s|%s|%s|%s|%s|%s|%s|%s|%s<",local_4c,pcVar8,pcVar4,pcVar15,pcVar2,pcVar3
            ,pcVar14,__s1,pcVar13,iVar1);
    if (local_50 != 0) {
      strcat(local_2880,local_5080);
      goto LAB_00424670;
    }
    jhl_parm_get("nat_list_more",local_2880,0x2800);
    iVar1 = strcmp(local_2880," ");
    if (iVar1 == 0) {
      local_2880[0] = '\0';
    }
    strcat(local_2880,local_5080);
  }
  else {
    iVar6 = strcmp(pcVar4,"mod");
    if (iVar6 == 0) {
      if (iVar5 == 0) goto LAB_004248e8;
      goto LAB_0042449c;
    }
LAB_00424670:
    if (local_50 == 0) goto LAB_004246a8;
  }
  jhl_parm_set("nat_list_more",local_2880);
  jhl_parm_commit();
LAB_004246a8:
  jhl_start_firewall();
  menu_nat_more_data(param_1);
  return;
}

