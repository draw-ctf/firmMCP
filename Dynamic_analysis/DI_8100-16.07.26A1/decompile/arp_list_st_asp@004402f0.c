/* 
 * Function: arp_list_st_asp 
 * Address: 0x4402f0 
 * Callers:  
 * Callees: 0x40cca0(httpd_get_parm), 0x40f5f4(httpd_cgi_ret), 0x413330(mem_malloc), 0x4135d0(mem_free), 0x43e838(arp_st_del), 0x43e8dc(arp_st_addall), 0x43e9fc(arp_st_get), 0x43fe80(arp_list_data) 
 */

void arp_list_st_asp(undefined4 param_1)

{
  undefined2 *puVar1;
  int iVar2;
  char *pcVar3;
  undefined2 *puVar4;
  char *pcVar5;
  int iVar6;
  undefined4 *puVar7;
  code *pcVar8;
  char local_130 [4];
  char local_12c [4];
  char local_128 [4];
  char local_124 [4];
  char local_120 [4];
  undefined3 local_11c;
  char cStack_119;
  uint local_118;
  char local_114;
  undefined1 auStack_30 [8];
  
  puVar1 = (undefined2 *)httpd_get_parm(param_1,"i");
  iVar2 = httpd_get_parm(param_1,"m");
  pcVar3 = (char *)httpd_get_parm(param_1,&DAT_00580c9c);
  puVar4 = (undefined2 *)httpd_get_parm(param_1,"t");
  pcVar5 = (char *)httpd_get_parm(param_1,&DAT_0057e6f4);
  if ((pcVar5 == (char *)0x0) ||
     ((((iVar6 = strcmp(pcVar5,"add"), iVar6 != 0 && (iVar6 = strcmp(pcVar5,"del"), iVar6 != 0)) &&
       (iVar6 = strcmp(pcVar5,"mod"), iVar6 != 0)) && (iVar6 = strcmp(pcVar5,"addall"), iVar6 != 0))
     )) {
    iVar2 = 0x11;
    local_130[0] = '{';
    local_130[1] = '\"';
    local_130[2] = 'e';
    local_130[3] = 'r';
    local_12c[0] = 'r';
    local_12c[1] = '\"';
    local_12c[2] = ':';
    local_12c[3] = '\"';
    local_128[0] = 'n';
    local_128[1] = 'o';
    local_128[2] = 't';
    local_128[3] = ' ';
    local_124[0] = 'o';
    local_124[1] = 'p';
    local_124[2] = 't';
    local_124[3] = '\"';
    local_120[0] = '}';
    local_120[1] = '\0';
    goto LAB_00440494;
  }
  iVar6 = strcmp(pcVar5,"addall");
  if (iVar6 == 0) {
    if (puVar4 == (undefined2 *)0x0) {
      pcVar8 = arp_st_addall;
      puVar4 = &DAT_00584bf0;
      pcVar3 = "lan";
    }
    else {
      pcVar8 = arp_st_addall;
      pcVar3 = "lan";
    }
LAB_0044057c:
    (*pcVar8)(pcVar3,puVar4);
  }
  else {
    if (pcVar3 == (char *)0x0) {
      puVar7 = &DAT_00584260;
LAB_004406c8:
      local_120[0] = '!';
      local_120[1] = '\"';
      local_120[2] = '}';
      local_120[3] = '\0';
      local_130[0] = '{';
      local_130[1] = '\"';
      local_130[2] = 'e';
      local_130[3] = 'r';
      iVar2 = 0x13;
      local_12c = (char  [4])puVar7[1];
      local_128 = (char  [4])puVar7[2];
      local_124 = (char  [4])puVar7[3];
      goto LAB_00440494;
    }
    iVar6 = get_ip_from_str(puVar1);
    if (iVar6 == 0) {
      iVar2 = 0x16;
      local_130[0] = '{';
      local_130[1] = '\"';
      local_130[2] = 'e';
      local_130[3] = 'r';
      local_12c[0] = 'r';
      local_12c[1] = '\"';
      local_12c[2] = ':';
      local_12c[3] = '\"';
      local_128[0] = 'I';
      local_128[1] = 'P';
      local_128[2] = ' ';
      local_128[3] = -0x4b;
      local_124[0] = -0x28;
      local_124[1] = -0x2a;
      local_124[2] = -0x49;
      local_124[3] = -0x4c;
      local_120[0] = -0x13;
      local_120[1] = -0x32;
      local_120[2] = -0xd;
      local_120[3] = '!';
      local_11c = 0x7d22;
      goto LAB_00440494;
    }
    iVar6 = strcmp(pcVar5,"del");
    if (iVar6 == 0) {
      pcVar8 = arp_st_del;
      puVar4 = puVar1;
      goto LAB_0044057c;
    }
    iVar6 = strcmp(pcVar5,"add");
    if ((iVar6 == 0) || (iVar6 = strcmp(pcVar5,"mod"), iVar6 == 0)) {
      if (iVar2 == 0) {
        puVar7 = &DAT_00584144;
        goto LAB_004406c8;
      }
      iVar6 = StrToMac(iVar2,auStack_30);
      if (iVar6 != 0) {
        iVar2 = 0x17;
        local_130[0] = '{';
        local_130[1] = '\"';
        local_130[2] = 'e';
        local_130[3] = 'r';
        local_11c._0_1_ = '!';
        local_11c._1_1_ = '\"';
        local_11c._2_1_ = '}';
        cStack_119 = '\0';
        local_12c[0] = 'r';
        local_12c[1] = '\"';
        local_12c[2] = ':';
        local_12c[3] = '\"';
        local_128[0] = 'M';
        local_128[1] = 'A';
        local_128[2] = 'C';
        local_128[3] = ' ';
        local_124[0] = -0x4b;
        local_124[1] = -0x28;
        local_124[2] = -0x2a;
        local_124[3] = -0x49;
        local_120[0] = -0x4c;
        local_120[1] = -0x13;
        local_120[2] = -0x32;
        local_120[3] = -0xd;
        goto LAB_00440494;
      }
      iVar2 = arp_st_add("undefine",pcVar3,puVar1,iVar2,puVar4);
      if (iVar2 == -1) {
        iVar2 = 0x1c;
        local_130[0] = '{';
        local_130[1] = '\"';
        local_130[2] = 'e';
        local_130[3] = 'r';
        local_114 = '\0';
        local_12c[0] = 'r';
        local_12c[1] = '\"';
        local_12c[2] = ':';
        local_12c[3] = '\"';
        local_128[0] = 'g';
        local_128[1] = 'e';
        local_128[2] = 't';
        local_128[3] = '_';
        local_124[0] = 'd';
        local_124[1] = 'e';
        local_124[2] = 'v';
        local_124[3] = 'n';
        local_120[0] = 'a';
        local_120[1] = 'm';
        local_120[2] = 'e';
        local_120[3] = ' ';
        local_11c._0_1_ = 'f';
        local_11c._1_1_ = 'a';
        local_11c._2_1_ = 'l';
        cStack_119 = 's';
        local_118._0_1_ = 'e';
        local_118._1_1_ = '!';
        local_118._2_1_ = '\"';
        local_118._3_1_ = '}';
        goto LAB_00440494;
      }
      if (iVar2 != 0) {
        if ((0x37 < iVar2 - 1U) ||
           (pcVar3 = *(char **)(jhlret_err_str + iVar2 * 4), pcVar3 == (char *)0x0)) {
          pcVar3 = "not find err!";
        }
        iVar2 = sprintf(local_130,"{\"err\":\"%s\"}",pcVar3);
        goto LAB_00440494;
      }
    }
  }
  pcVar3 = (char *)mem_malloc(0x100000);
  if (pcVar3 != (char *)0x0) {
    iVar2 = arp_st_get(pcVar3,0x100000);
    pcVar5 = pcVar3;
    if (iVar2 == 0) {
      pcVar5 = " ";
    }
    nvram_set("arp_st",pcVar5);
    mem_free(pcVar3);
    jhl_parm_commit();
    arp_list_data(param_1);
    return;
  }
  iVar2 = 0x18;
  local_130[0] = '{';
  local_130[1] = '\"';
  local_130[2] = 'e';
  local_130[3] = 'r';
  local_12c[0] = 'r';
  local_12c[1] = '\"';
  local_12c[2] = ':';
  local_12c[3] = '\"';
  local_128[0] = 'm';
  local_128[1] = 'e';
  local_128[2] = 'm';
  local_128[3] = '_';
  local_124[0] = 'm';
  local_124[1] = 'a';
  local_124[2] = 'l';
  local_124[3] = 'l';
  local_120[0] = 'o';
  local_120[1] = 'c';
  local_120[2] = ' ';
  local_120[3] = 'e';
  local_11c._0_1_ = 'r';
  local_11c._1_1_ = 'r';
  local_11c._2_1_ = '\"';
  cStack_119 = '}';
  local_118 = local_118 & 0xffffff00;
LAB_00440494:
  httpd_cgi_ret(param_1,local_130,iVar2,4);
  return;
}

