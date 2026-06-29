/* 
 * Function: menu_nat_asp 
 * Address: 0x4221bc 
 * Callers:  
 * Callees: 0x40cca0(httpd_get_parm), 0x40f5f4(httpd_cgi_ret), 0x421b44(menu_nat_data), 0x421cd4(jhl_nat_onebyone_add_iface), 0x421f44(jhl_nat_onebyone_del_iface) 
 */

void menu_nat_asp(undefined4 param_1)

{
  int iVar1;
  char *pcVar2;
  char *pcVar3;
  char *pcVar4;
  char *pcVar5;
  int iVar6;
  int iVar7;
  undefined4 uVar8;
  undefined4 uVar9;
  undefined4 uVar10;
  undefined4 uVar11;
  undefined4 *puVar12;
  char *pcVar13;
  char local_5060 [4];
  char local_505c [4];
  char local_5058 [4];
  char local_5054 [4];
  undefined4 local_5050;
  undefined2 local_504c;
  undefined1 local_504a;
  char local_2860 [10240];
  char *local_60;
  char *local_5c;
  char *local_58;
  char *local_54;
  int local_50;
  char *local_4c;
  char *local_48;
  int local_38;
  char *local_34;
  char *local_30;
  char *local_2c;
  
  pcVar13 = local_5060;
  memset(pcVar13,0,0x2800);
  memset(local_2860,0,0x2800);
  iVar1 = httpd_get_parm(param_1,&DAT_00580538);
  local_38 = 0;
  local_34 = (char *)httpd_get_parm(param_1,"en");
  pcVar2 = (char *)httpd_get_parm(param_1,"in_addr");
  pcVar3 = (char *)httpd_get_parm(param_1,"out_addr");
  pcVar4 = (char *)httpd_get_parm(param_1,"interface");
  local_30 = (char *)httpd_get_parm(param_1,"out_port");
  local_2c = (char *)httpd_get_parm(param_1,"proto");
  pcVar5 = (char *)httpd_get_parm(param_1,&DAT_0057e6f4);
  if ((pcVar5 == (char *)0x0) ||
     (((iVar6 = strcmp(pcVar5,"add"), iVar6 != 0 && (iVar6 = strcmp(pcVar5,"mod"), iVar6 != 0)) &&
      (iVar6 = strcmp(pcVar5,"del"), iVar6 != 0)))) {
    uVar8 = 0x11;
    local_5060[0] = '{';
    local_5060[1] = '\"';
    local_5060[2] = 'e';
    local_5060[3] = 'r';
    local_505c[0] = 'r';
    local_505c[1] = '\"';
    local_505c[2] = ':';
    local_505c[3] = '\"';
    local_5058[0] = 'n';
    local_5058[1] = 'o';
    local_5058[2] = 't';
    local_5058[3] = ' ';
    local_5054[0] = 'o';
    local_5054[1] = 'p';
    local_5054[2] = 't';
    local_5054[3] = '\"';
    local_5050 = CONCAT22(local_5050._2_2_,0x7d);
    goto LAB_00422690;
  }
  if (iVar1 == 0) {
    uVar8 = 0x12;
    local_5060[0] = '{';
    local_5060[1] = '\"';
    local_5060[2] = 'e';
    local_5060[3] = 'r';
    local_505c[0] = 'r';
    local_505c[1] = '\"';
    local_505c[2] = ':';
    local_505c[3] = '\"';
    local_5058[0] = 'n';
    local_5058[1] = 'o';
    local_5058[2] = 't';
    local_5058[3] = ' ';
    local_5054[0] = 'n';
    local_5054[1] = 'a';
    local_5054[2] = 'm';
    local_5054[3] = 'e';
    local_5050 = CONCAT13(local_5050._3_1_,0x7d22);
    goto LAB_00422690;
  }
  iVar6 = strcmp(pcVar5,"del");
  if ((iVar6 == 0) || (iVar6 = strcmp(pcVar5,"mod"), iVar6 == 0)) {
    jhl_parm_get("nat_list_onebyone",local_5060,0x2800);
    iVar6 = nvparm_get_str(local_5060,0x3c,9,iVar1,0x7c,4,&local_60);
    if ((iVar6 != 0) && (iVar6 = strcmp(local_60,"1"), iVar6 == 0)) {
      uVar8 = J_atoi(local_54);
      jhl_nat_onebyone_del_iface(uVar8,local_58);
    }
    memset(pcVar13,0,0x2800);
    jhl_parm_get("nat_list_onebyone",pcVar13,0x2800);
    iVar6 = nvparm_del_str(pcVar13,0x3c,9,iVar1,0x7c,4,local_2860);
    if (iVar6 != 0) {
      local_38 = 1;
    }
  }
  iVar6 = strcmp(pcVar5,"add");
  if (iVar6 == 0) {
LAB_00422780:
    jhl_parm_get("nat_list_onebyone",local_2860,0x2800);
    iVar6 = nvparm_find_str(local_2860,0x3c,9,iVar1,0x7c,4);
    if (iVar6 != 0) {
      puVar12 = &DAT_0058057c;
      do {
        uVar8 = *puVar12;
        uVar9 = puVar12[1];
        uVar10 = puVar12[2];
        uVar11 = puVar12[3];
        puVar12 = puVar12 + 4;
        *(undefined4 *)pcVar13 = uVar8;
        *(undefined4 *)(pcVar13 + 4) = uVar9;
        *(undefined4 *)(pcVar13 + 8) = uVar10;
        *(undefined4 *)(pcVar13 + 0xc) = uVar11;
        pcVar13 = pcVar13 + 0x10;
      } while (puVar12 != (undefined4 *)&DAT_0058059c);
      uVar8 = 0x21;
      pcVar13[0] = '}';
      pcVar13[1] = '\0';
      goto LAB_00422690;
    }
LAB_00422494:
    if ((pcVar2 == (char *)0x0) || (*pcVar2 == '\0')) {
      pcVar2 = "0.0.0.0";
    }
    if ((pcVar3 == (char *)0x0) || (*pcVar3 == '\0')) {
      pcVar3 = "0.0.0.0";
    }
    if ((pcVar4 == (char *)0x0) || (*pcVar4 == '\0')) {
      pcVar4 = "0";
    }
    if (local_2c == (char *)0x0) {
      local_2c = "";
    }
    if (local_30 == (char *)0x0) {
      local_30 = "";
    }
    pcVar5 = local_30;
    if (*local_30 == '\0') {
      local_2c = "";
    }
    pcVar13 = local_2c;
    local_4c = local_30;
    local_48 = local_2c;
    local_5c = pcVar2;
    local_58 = pcVar3;
    local_54 = pcVar4;
    local_50 = iVar1;
    iVar6 = strcmp(local_34,"1");
    if (iVar6 == 0) {
      uVar8 = J_atoi(pcVar4);
      iVar6 = jhl_nat_onebyone_add_iface(uVar8,local_58);
      pcVar13 = local_48;
      pcVar5 = local_4c;
      pcVar4 = local_54;
      pcVar3 = local_58;
      pcVar2 = local_5c;
      iVar1 = local_50;
      if (iVar6 != 0) {
        uVar8 = 0x16;
        local_5060[0] = '{';
        local_5060[1] = '\"';
        local_5060[2] = 'e';
        local_5060[3] = 'r';
        local_504a = 0;
        local_505c[0] = 'r';
        local_505c[1] = '\"';
        local_505c[2] = ':';
        local_505c[3] = '\"';
        local_5058[0] = -0x33;
        local_5058[1] = -0x1e;
        local_5058[2] = -0x4e;
        local_5058[3] = -0x41;
        local_5054[0] = -0x4b;
        local_5054[1] = -0x28;
        local_5054[2] = -0x2a;
        local_5054[3] = -0x49;
        local_5050 = 0xedb4d0d3;
        local_504c = 0x7d22;
LAB_00422690:
        httpd_cgi_ret(param_1,local_5060,uVar8,4);
        return;
      }
    }
    else {
      local_34 = "0";
    }
    local_60 = local_34;
    sprintf(local_5060,"%s|%s|%s|%s|%s|%s|%s<",local_34,pcVar2,pcVar3,pcVar4,iVar1,pcVar5,pcVar13);
    if (local_38 != 0) {
      strcat(local_2860,local_5060);
      goto LAB_004225a0;
    }
    jhl_parm_get("nat_list_onebyone",local_2860,0x2800);
    iVar1 = strcmp(local_2860," ");
    if (iVar1 == 0) {
      local_2860[0] = '\0';
    }
    strcat(local_2860,local_5060);
  }
  else {
    iVar7 = strcmp(pcVar5,"mod");
    if (iVar7 == 0) {
      if (iVar6 == 0) goto LAB_00422780;
      goto LAB_00422494;
    }
LAB_004225a0:
    if (local_38 == 0) goto LAB_004225d8;
  }
  jhl_parm_set("nat_list_onebyone",local_2860);
  jhl_parm_commit();
LAB_004225d8:
  jhl_start_firewall();
  menu_nat_data(param_1);
  return;
}

