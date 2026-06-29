/* 
 * Function: arp_st_asp 
 * Address: 0x43f658 
 * Callers:  
 * Callees: 0x40cca0(httpd_get_parm), 0x40f5f4(httpd_cgi_ret), 0x413330(mem_malloc), 0x4135d0(mem_free), 0x43e838(arp_st_del), 0x43e990(arp_st_delall), 0x43e9fc(arp_st_get), 0x43f49c(arp_st_data) 
 */

void arp_st_asp(undefined4 param_1)

{
  int iVar1;
  int iVar2;
  int iVar3;
  undefined2 *puVar4;
  char *pcVar5;
  int iVar6;
  undefined4 *puVar7;
  char *pcVar8;
  undefined4 uVar9;
  undefined1 auStack_138 [8];
  char local_130 [8];
  char local_128 [4];
  char local_124 [4];
  char local_120 [4];
  undefined3 local_11c;
  char cStack_119;
  uint local_118;
  char local_114;
  int local_30;
  int local_2c;
  
  local_30 = httpd_get_parm(param_1,&DAT_0058a5c0);
  iVar1 = httpd_get_parm(param_1,"i");
  iVar2 = httpd_get_parm(param_1,"m");
  iVar3 = httpd_get_parm(param_1,&DAT_00580c9c);
  local_2c = httpd_get_parm(param_1,"t");
  puVar4 = (undefined2 *)httpd_get_parm(param_1,"disonline");
  pcVar5 = (char *)httpd_get_parm(param_1,&DAT_0057e6f4);
  if ((pcVar5 == (char *)0x0) ||
     ((((iVar6 = strcmp(pcVar5,"add"), iVar6 != 0 && (iVar6 = strcmp(pcVar5,"del"), iVar6 != 0)) &&
       (iVar6 = strcmp(pcVar5,"delall"), iVar6 != 0)) &&
      ((iVar6 = strcmp(pcVar5,"mod"), iVar6 != 0 && (iVar6 = strcmp(pcVar5,"disonline"), iVar6 != 0)
       ))))) {
    uVar9 = 0x11;
    local_130[4] = 'r';
    local_130[5] = '\"';
    local_130[6] = ':';
    local_130[7] = '\"';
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
    goto LAB_0043f9d0;
  }
  iVar6 = strcmp(pcVar5,"delall");
  if (iVar6 == 0) {
    arp_st_delall();
LAB_0043fa64:
    pcVar5 = (char *)mem_malloc(0x100000);
    if (pcVar5 != (char *)0x0) {
      iVar1 = arp_st_get(pcVar5,0x100000);
      pcVar8 = pcVar5;
      if (iVar1 == 0) {
        pcVar8 = " ";
      }
      nvram_set("arp_st",pcVar8);
      mem_free(pcVar5);
LAB_0043f93c:
      jhl_parm_commit();
      arp_st_data(param_1);
      return;
    }
    uVar9 = 0x18;
    local_130[4] = 'r';
    local_130[5] = '\"';
    local_130[6] = ':';
    local_130[7] = '\"';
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
  }
  else {
    iVar6 = strcmp(pcVar5,"disonline");
    if (iVar6 == 0) {
      if (puVar4 == (undefined2 *)0x0) {
        puVar4 = &DAT_00584bf0;
      }
      nvram_set("arp_st_disonline",puVar4);
      arp_st_disonline(puVar4);
      goto LAB_0043f93c;
    }
    if (((iVar1 == 0) || (local_30 == 0)) || (iVar3 == 0)) {
      puVar7 = &DAT_005840c8;
    }
    else {
      iVar6 = get_ip_from_str(iVar1);
      if (iVar6 == 0) {
        uVar9 = 0x16;
        local_130[4] = 'r';
        local_130[5] = '\"';
        local_130[6] = ':';
        local_130[7] = '\"';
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
        goto LAB_0043f9d0;
      }
      iVar6 = strcmp(pcVar5,"del");
      if (iVar6 == 0) {
        iVar1 = arp_st_del(iVar3,iVar1);
LAB_0043faf0:
        if (iVar1 == -1) {
          uVar9 = 0x1c;
          local_114 = '\0';
          local_130[4] = 'r';
          local_130[5] = '\"';
          local_130[6] = ':';
          local_130[7] = '\"';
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
          goto LAB_0043f9d0;
        }
        goto LAB_0043fa64;
      }
      iVar6 = strcmp(pcVar5,"add");
      if ((iVar6 != 0) && (iVar6 = strcmp(pcVar5,"mod"), iVar6 != 0)) goto LAB_0043fa64;
      if (iVar2 != 0) {
        iVar6 = StrToMac(iVar2,auStack_138);
        if (iVar6 == 0) {
          if (local_2c != 0) {
            iVar1 = arp_st_add(local_30,iVar3,iVar1,iVar2,local_2c);
            goto LAB_0043faf0;
          }
          puVar7 = &DAT_00584114;
        }
        else {
          puVar7 = &DAT_0058412c;
        }
        local_11c._0_1_ = '!';
        local_11c._1_1_ = '\"';
        local_11c._2_1_ = '}';
        cStack_119 = '\0';
        uVar9 = 0x17;
        local_130._4_4_ = puVar7[1];
        local_128 = (char  [4])puVar7[2];
        local_124 = (char  [4])puVar7[3];
        local_120 = (char  [4])puVar7[4];
        goto LAB_0043f9d0;
      }
      puVar7 = &DAT_00584144;
    }
    local_120[0] = '!';
    local_120[1] = '\"';
    local_120[2] = '}';
    local_120[3] = '\0';
    uVar9 = 0x13;
    local_130._4_4_ = puVar7[1];
    local_128 = (char  [4])puVar7[2];
    local_124 = (char  [4])puVar7[3];
  }
LAB_0043f9d0:
  builtin_strncpy(local_130,"{\"er",4);
  httpd_cgi_ret(param_1,local_130,uVar9,4);
  return;
}

