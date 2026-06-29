/* 
 * Function: FUN_00422ae0 
 * Address: 0x422ae0 
 * Callers:  
 * Callees: 0x40cca0(httpd_get_parm), 0x40f5f4(httpd_cgi_ret), 0x421cd4(jhl_nat_onebyone_add_iface), 0x421f44(jhl_nat_onebyone_del_iface) 
 */

void FUN_00422ae0(undefined4 param_1)

{
  byte bVar1;
  char *pcVar2;
  char *pcVar3;
  int iVar4;
  char *pcVar5;
  char *pcVar6;
  char *pcVar7;
  int iVar8;
  char *pcVar9;
  undefined4 uVar10;
  char cVar11;
  char *pcVar12;
  char *pcVar13;
  undefined4 local_5078;
  undefined4 local_5074;
  undefined4 local_5070;
  byte local_506c [4];
  uint local_5068;
  uint local_5064;
  undefined1 local_5060;
  char local_2878 [10240];
  char *local_78;
  char *local_74;
  char *local_70;
  char *local_6c;
  char *local_68;
  char *local_64;
  int local_60;
  char *local_5c;
  char *local_58;
  int local_48;
  char *local_44;
  char *local_40;
  char *local_3c;
  char *local_38;
  char *local_30;
  char *local_2c;
  
  bVar1 = 0;
  memset(&local_5078,0,0x2800);
  local_506c[0] = bVar1;
  bVar1 = local_506c[0];
  memset(local_2878,0,0x2800);
  local_506c[0] = bVar1;
  bVar1 = local_506c[0];
  local_44 = (char *)httpd_get_parm(param_1,"en");
  local_506c[0] = bVar1;
  bVar1 = local_506c[0];
  local_48 = 0;
  local_40 = (char *)httpd_get_parm(param_1,"proto");
  local_506c[0] = bVar1;
  bVar1 = local_506c[0];
  local_3c = (char *)httpd_get_parm(param_1,&DAT_00580538);
  local_506c[0] = bVar1;
  bVar1 = local_506c[0];
  pcVar2 = (char *)httpd_get_parm(param_1,"out_port");
  local_506c[0] = bVar1;
  bVar1 = local_506c[0];
  local_38 = (char *)httpd_get_parm(param_1,"in_port");
  local_506c[0] = bVar1;
  bVar1 = local_506c[0];
  pcVar3 = (char *)httpd_get_parm(param_1,"in_addr");
  local_506c[0] = bVar1;
  bVar1 = local_506c[0];
  iVar4 = httpd_get_parm(param_1,"name");
  local_506c[0] = bVar1;
  bVar1 = local_506c[0];
  pcVar5 = (char *)httpd_get_parm(param_1,"interface");
  local_506c[0] = bVar1;
  bVar1 = local_506c[0];
  pcVar6 = (char *)httpd_get_parm(param_1,"convert_addr");
  local_506c[0] = bVar1;
  bVar1 = local_506c[0];
  pcVar7 = (char *)httpd_get_parm(param_1,&DAT_0057e6f4);
  local_506c[0] = bVar1;
  bVar1 = local_506c[0];
  if ((pcVar7 == (char *)0x0) ||
     ((((iVar8 = strcmp(pcVar7,"add"), local_506c[0] = bVar1, bVar1 = local_506c[0], iVar8 != 0 &&
        (iVar8 = strcmp(pcVar7,"mod"), local_506c[0] = bVar1, bVar1 = local_506c[0], iVar8 != 0)) &&
       (iVar8 = strcmp(pcVar7,"del"), local_506c[0] = bVar1, bVar1 = local_506c[0], iVar8 != 0)) &&
      (iVar8 = strcmp(pcVar7,"def"), local_506c[0] = bVar1, bVar1 = local_506c[0], iVar8 != 0)))) {
    uVar10 = 0xf;
    local_5078._0_1_ = '{';
    local_5078._1_1_ = 'e';
    local_5078._2_1_ = 'r';
    local_5078._3_1_ = 'r';
    local_506c[0] = 't';
    local_506c[1] = '\'';
    local_506c[2] = '}';
    local_506c[3] = '\0';
    local_5074._0_1_ = ':';
    local_5074._1_1_ = '\'';
    local_5074._2_1_ = 'n';
    local_5074._3_1_ = 'o';
    local_5070._0_1_ = 't';
    local_5070._1_1_ = ' ';
    local_5070._2_1_ = 'o';
    local_5070._3_1_ = 'p';
    goto LAB_00422d7c;
  }
  local_506c[0] = bVar1;
  local_5070._3_1_ = local_506c[0];
  iVar8 = strcmp(pcVar7,"def");
  if (iVar8 == 0) {
    iVar4 = httpd_get_parm(param_1,"nf_loopback");
    iVar8 = httpd_get_parm(param_1,"nf_dxtong");
    cVar11 = iVar4 != 0;
    if ((bool)cVar11) {
      nvram_set("nf_loopback",iVar4);
    }
    if (iVar8 != 0) {
      nvram_set("nf_dxtong",iVar8);
      cVar11 = cVar11 + '\x01';
    }
    if (cVar11 != '\0') {
      jhl_parm_commit();
      jhl_start_firewall();
    }
    local_5078 = 0x7465727b;
    local_5074 = 0x6b6f273a;
    local_5070 = CONCAT22((ushort)local_5070._3_1_ << 8,0x7d27);
    httpd_cgi_ret(param_1,&local_5078,10,4);
    return;
  }
  if (iVar4 == 0) {
    uVar10 = 0x10;
    local_5078._0_1_ = '{';
    local_5078._1_1_ = 'e';
    local_5078._2_1_ = 'r';
    local_5078._3_1_ = 'r';
    local_5074._0_1_ = ':';
    local_5074._1_1_ = '\'';
    local_5074._2_1_ = 'n';
    local_5074._3_1_ = 'o';
    local_5070._0_1_ = 't';
    local_5070._1_1_ = ' ';
    local_5070._2_1_ = 'n';
    local_5070._3_1_ = 'a';
    local_506c[0] = 'm';
    local_506c[1] = 'e';
    local_506c[2] = '\'';
    local_506c[3] = '}';
    local_5068 = local_5068 & 0xffffff00;
    goto LAB_00422d7c;
  }
  iVar8 = strcmp(pcVar7,"del");
  if ((iVar8 == 0) || (iVar8 = strcmp(pcVar7,"mod"), iVar8 == 0)) {
    jhl_parm_get(PTR_s_portward_nat_list_005cfac4,&local_5078,0x2800);
    iVar8 = nvparm_get_str(&local_5078,0x3c,0xb,iVar4,0x7c,6,&local_78);
    if (((iVar8 != 0) &&
        ((iVar8 = strcmp(local_78,"1"), iVar8 == 0 &&
         (uVar10 = J_atoi(local_5c), local_58 != (char *)0x0)))) && (*local_58 != '\0')) {
      jhl_nat_onebyone_del_iface(uVar10);
    }
    memset(&local_5078,0,0x2800);
    jhl_parm_get(PTR_s_portward_nat_list_005cfac4,&local_5078,0x2800);
    iVar8 = nvparm_del_str(&local_5078,0x3c,0xb,iVar4,0x7c,6,local_2878);
    if (iVar8 != 0) {
      local_48 = 1;
    }
  }
  iVar8 = strcmp(pcVar7,"add");
  if ((iVar8 == 0) || (iVar8 = strcmp(pcVar7,"mod"), iVar8 == 0)) {
    local_60 = iVar4;
    if ((pcVar3 == (char *)0x0) || (*pcVar3 == '\0')) {
      uVar10 = 0x18;
      local_5078._0_1_ = '{';
      local_5078._1_1_ = 'e';
      local_5078._2_1_ = 'r';
      local_5078._3_1_ = 'r';
      local_5060 = 0;
      local_5074._0_1_ = ':';
      local_5074._1_1_ = '\'';
      local_5074._2_1_ = -0x3c;
      local_5074._3_1_ = -0x26;
      local_5070._0_1_ = -0x4e;
      local_5070._1_1_ = -0x41;
      local_5070._2_1_ = -0x2a;
      local_5070._3_1_ = -9;
      local_506c[0] = -0x45;
      local_506c[1] = -6;
      local_506c[2] = -0x4b;
      local_506c[3] = -0x28;
      local_5068 = 0xd0d3b7d6;
      local_5064 = 0x7d27edb4;
      goto LAB_00422d7c;
    }
    if ((pcVar6 == (char *)0x0) || (*pcVar6 == '\0')) {
      pcVar6 = "";
    }
    if ((pcVar5 == (char *)0x0) || (*pcVar5 == '\0')) {
      pcVar5 = "0";
    }
    if (local_40 == (char *)0x0) {
      local_40 = "";
    }
    pcVar7 = local_40;
    local_74 = local_40;
    if ((pcVar2 == (char *)0x0) || (*pcVar2 == '\0')) {
      pcVar2 = "";
    }
    if ((local_38 == (char *)0x0) || (*local_38 == '\0')) {
      local_38 = "";
    }
    pcVar13 = local_38;
    if ((local_3c == (char *)0x0) || (pcVar12 = local_3c, *local_3c == '\0')) {
      pcVar12 = "";
    }
    pcVar9 = pcVar5;
    local_70 = pcVar12;
    local_6c = pcVar2;
    local_68 = local_38;
    local_64 = pcVar3;
    local_5c = pcVar5;
    local_58 = pcVar6;
    if ((local_44 == (char *)0x0) ||
       (local_30 = pcVar5, local_2c = pcVar3, iVar8 = strcmp(local_44,"1"), pcVar9 = local_30,
       pcVar3 = local_2c, iVar8 != 0)) {
      local_44 = "0";
    }
    else {
      uVar10 = J_atoi(pcVar5);
      pcVar9 = local_5c;
      pcVar3 = local_64;
      pcVar12 = local_70;
      pcVar13 = local_68;
      pcVar2 = local_6c;
      pcVar6 = local_58;
      iVar4 = local_60;
      pcVar7 = local_74;
      if (((local_58 != (char *)0x0) && (*local_58 != '\0')) &&
         (iVar8 = jhl_nat_onebyone_add_iface(uVar10,local_58), pcVar9 = local_5c, pcVar3 = local_64,
         pcVar12 = local_70, pcVar13 = local_68, pcVar2 = local_6c, pcVar6 = local_58,
         iVar4 = local_60, pcVar7 = local_74, iVar8 != 0)) {
        uVar10 = 0x14;
        local_5078._0_1_ = '{';
        local_5078._1_1_ = 'e';
        local_5078._2_1_ = 'r';
        local_5078._3_1_ = 'r';
        local_5074._0_1_ = ':';
        local_5074._1_1_ = '\'';
        local_5074._2_1_ = -0x33;
        local_5074._3_1_ = -0x1e;
        local_5070._0_1_ = -0x4e;
        local_5070._1_1_ = -0x41;
        local_5070._2_1_ = -0x4b;
        local_5070._3_1_ = -0x28;
        local_506c[0] = -0x2a;
        local_506c[1] = -0x49;
        local_506c[2] = -0x2d;
        local_506c[3] = -0x30;
        local_5068 = 0x7d27edb4;
        local_5064 = local_5064 & 0xffffff00;
        goto LAB_00422d7c;
      }
    }
    local_78 = local_44;
    sprintf((char *)&local_5078,"%s|%s|%s|%s|%s|%s|%s|%s|%s<",local_44,pcVar7,pcVar12,pcVar2,pcVar13
            ,pcVar3,iVar4,pcVar9,pcVar6);
    if (local_48 != 0) {
      strcat(local_2878,(char *)&local_5078);
      goto LAB_00423180;
    }
    jhl_parm_get(PTR_s_portward_nat_list_005cfac4,local_2878,0x2800);
    iVar4 = strcmp(local_2878," ");
    if (iVar4 == 0) {
      local_2878[0] = '\0';
    }
    strcat(local_2878,(char *)&local_5078);
LAB_0042318c:
    jhl_parm_set(PTR_s_portward_nat_list_005cfac4,local_2878);
    jhl_parm_commit();
  }
  else {
LAB_00423180:
    if (local_48 != 0) goto LAB_0042318c;
  }
  jhl_start_firewall();
  uVar10 = 10;
  local_5078._0_1_ = '{';
  local_5078._1_1_ = 'r';
  local_5078._2_1_ = 'e';
  local_5078._3_1_ = 't';
  local_5074._0_1_ = ':';
  local_5074._1_1_ = '\'';
  local_5074._2_1_ = 'o';
  local_5074._3_1_ = 'k';
  local_5070._0_3_ = 0x7d27;
LAB_00422d7c:
  httpd_cgi_ret(param_1,&local_5078,uVar10,4);
  return;
}

