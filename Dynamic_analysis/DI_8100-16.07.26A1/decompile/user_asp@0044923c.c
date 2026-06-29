/* 
 * Function: user_asp 
 * Address: 0x44923c 
 * Callers:  
 * Callees: 0x40cca0(httpd_get_parm), 0x40f5f4(httpd_cgi_ret), 0x413330(mem_malloc), 0x4135d0(mem_free), 0x449070(user_data) 
 */

void user_asp(undefined4 param_1)

{
  int iVar1;
  int iVar2;
  undefined2 *puVar3;
  char *pcVar4;
  char *pcVar5;
  char *__s1;
  int iVar6;
  int iVar7;
  uint uVar8;
  undefined4 uVar9;
  char local_d8 [4];
  char local_d4 [4];
  char local_d0 [4];
  char local_cc [4];
  undefined2 local_c8 [2];
  char local_c4 [4];
  char local_c0;
  undefined4 local_70;
  undefined4 local_6c;
  undefined4 local_68;
  int local_64;
  int local_60;
  int local_5c;
  int local_58;
  undefined4 local_54;
  undefined4 local_50;
  undefined4 local_4c;
  undefined4 local_48;
  undefined4 local_44;
  undefined4 local_40;
  undefined4 local_3c;
  int local_38;
  uint local_34;
  uint local_30;
  
  local_40 = httpd_get_parm(param_1,"id");
  local_38 = 0;
  iVar1 = httpd_get_parm(param_1,"user");
  local_68 = httpd_get_parm(param_1,&DAT_00585b94);
  iVar2 = httpd_get_parm(param_1,"ip_start");
  local_64 = httpd_get_parm(param_1,"ip_end");
  local_5c = httpd_get_parm(param_1,"mac");
  local_60 = httpd_get_parm(param_1,"state");
  local_58 = httpd_get_parm(param_1,&DAT_00589404);
  puVar3 = (undefined2 *)httpd_get_parm(param_1,"ddate");
  pcVar4 = (char *)httpd_get_parm(param_1,"mem");
  pcVar5 = (char *)httpd_get_parm(param_1,"num");
  local_50 = httpd_get_parm(param_1,"speed_up");
  local_4c = httpd_get_parm(param_1,"speed_down");
  local_48 = httpd_get_parm(param_1,"speed_mode");
  local_54 = httpd_get_parm(param_1,"mod_pwd");
  local_44 = httpd_get_parm(param_1,"vlan");
  local_3c = httpd_get_parm(param_1,"vlan2");
  __s1 = (char *)httpd_get_parm(param_1,&DAT_0057e6f4);
  if ((__s1 == (char *)0x0) ||
     ((((iVar6 = strcmp(__s1,"add"), iVar6 != 0 && (iVar6 = strcmp(__s1,"mod"), iVar6 != 0)) &&
       (iVar6 = strcmp(__s1,"del"), iVar6 != 0)) && (iVar6 = strcmp(__s1,"delall"), iVar6 != 0)))) {
    iVar1 = 0x11;
    local_d8[0] = '{';
    local_d8[1] = '\"';
    local_d8[2] = 'e';
    local_d8[3] = 'r';
    local_d4[0] = 'r';
    local_d4[1] = '\"';
    local_d4[2] = ':';
    local_d4[3] = '\"';
    local_d0[0] = 'n';
    local_d0[1] = 'o';
    local_d0[2] = 't';
    local_d0[3] = ' ';
    local_cc[0] = 'o';
    local_cc[1] = 'p';
    local_cc[2] = 't';
    local_cc[3] = '\"';
    local_c8[0]._0_1_ = '}';
    local_c8[0]._1_1_ = '\0';
    goto LAB_00449840;
  }
  iVar6 = mem_malloc(0x100000);
  if (iVar6 == 0) {
    iVar1 = 0x18;
    local_d8[0] = '{';
    local_d8[1] = '\"';
    local_d8[2] = 'e';
    local_d8[3] = 'r';
    local_c0 = '\0';
    local_d4[0] = 'r';
    local_d4[1] = '\"';
    local_d4[2] = ':';
    local_d4[3] = '\"';
    local_d0[0] = 'm';
    local_d0[1] = 'e';
    local_d0[2] = 'm';
    local_d0[3] = '_';
    local_cc[0] = 'm';
    local_cc[1] = 'a';
    local_cc[2] = 'l';
    local_cc[3] = 'l';
    local_c8[0]._0_1_ = 'o';
    local_c8[0]._1_1_ = 'c';
    local_c8[1]._0_1_ = ' ';
    local_c8[1]._1_1_ = 'e';
    local_c4[0] = 'r';
    local_c4[1] = 'r';
    local_c4[2] = '\"';
    local_c4[3] = '}';
    goto LAB_00449840;
  }
  iVar7 = strcmp(__s1,"delall");
  if (iVar7 == 0) {
    iVar7 = user_delall(&PTR_DAT_0058371c,local_40);
    if (iVar7 == -1) {
LAB_004498a4:
      iVar1 = 0x18;
      local_d8[0] = '{';
      local_d8[1] = '\"';
      local_d8[2] = 'e';
      local_d8[3] = 'r';
      local_c0 = '\0';
      local_d4[0] = 'r';
      local_d4[1] = '\"';
      local_d4[2] = ':';
      local_d4[3] = '\"';
      local_d0[0] = 's';
      local_d0[1] = 'e';
      local_d0[2] = 't';
      local_d0[3] = '_';
      local_cc[0] = 'o';
      local_cc[1] = 'p';
      local_cc[2] = 't';
      local_cc[3] = ' ';
      local_c8[0]._0_1_ = 'f';
      local_c8[0]._1_1_ = 'a';
      local_c8[1]._0_1_ = 'l';
      local_c8[1]._1_1_ = 's';
      local_c4[0] = 'e';
      local_c4[1] = '!';
      local_c4[2] = '\"';
      local_c4[3] = '}';
    }
    else {
      if (iVar7 == 0) goto LAB_004494e8;
      uVar8 = iVar7 - 1;
LAB_004497ec:
      if ((0x37 < uVar8) || (pcVar4 = *(char **)(jhlret_err_str + iVar7 * 4), pcVar4 == (char *)0x0)
         ) {
        pcVar4 = "not find err!";
      }
      iVar1 = sprintf(local_d8,"{\"err\":\"%s\"}",pcVar4);
    }
  }
  else {
LAB_004494e8:
    iVar7 = strcmp(__s1,"del");
    if (iVar7 == 0) {
      if (iVar1 != 0) {
        iVar7 = user_del(iVar1);
        if (iVar7 == -1) goto LAB_004498a4;
        uVar8 = iVar7 - 1;
        if (iVar7 != 0) goto LAB_004497ec;
        goto LAB_00449528;
      }
LAB_0044996c:
      iVar1 = 0x12;
      local_d8[0] = '{';
      local_d8[1] = '\"';
      local_d8[2] = 'e';
      local_d8[3] = 'r';
      local_d4[0] = 'r';
      local_d4[1] = '\"';
      local_d4[2] = ':';
      local_d4[3] = '\"';
      local_d0[0] = 'n';
      local_d0[1] = 'o';
      local_d0[2] = 't';
      local_d0[3] = ' ';
      local_cc[0] = 'u';
      local_cc[1] = 's';
      local_cc[2] = 'e';
      local_cc[3] = 'r';
      local_c8._0_3_ = 0x7d22;
    }
    else {
LAB_00449528:
      iVar7 = strcmp(__s1,"add");
      if ((iVar7 != 0) && (iVar7 = strcmp(__s1,"mod"), iVar7 != 0)) goto LAB_004496e8;
      if (iVar1 == 0) goto LAB_0044996c;
      if (iVar2 != 0) {
        local_38 = get_ip_from_str(iVar2);
      }
      iVar2 = local_38;
      if (local_64 == 0) {
LAB_004495b0:
        if (local_5c != 0) goto LAB_004495bc;
LAB_00449898:
        local_70 = 0;
        local_6c = 0;
      }
      else {
        iVar2 = get_ip_from_str(local_64);
        if (iVar2 != 0) {
          if (local_38 == 0) {
            local_38 = iVar2;
          }
          goto LAB_004495b0;
        }
        iVar2 = local_38;
        if (local_5c == 0) goto LAB_00449898;
LAB_004495bc:
        iVar7 = StrToMac(local_5c,&local_70);
        if (iVar7 != 0) {
          iVar1 = 0x17;
          local_d8[0] = '{';
          local_d8[1] = '\"';
          local_d8[2] = 'e';
          local_d8[3] = 'r';
          local_c4[0] = '!';
          local_c4[1] = '\"';
          local_c4[2] = '}';
          local_c4[3] = '\0';
          local_d4[0] = 'r';
          local_d4[1] = '\"';
          local_d4[2] = ':';
          local_d4[3] = '\"';
          local_d0[0] = 'M';
          local_d0[1] = 'A';
          local_d0[2] = 'C';
          local_d0[3] = ' ';
          local_cc[0] = -0x4b;
          local_cc[1] = -0x28;
          local_cc[2] = -0x2a;
          local_cc[3] = -0x49;
          local_c8[0]._0_1_ = -0x4c;
          local_c8[0]._1_1_ = -0x13;
          local_c8[1]._0_1_ = -0x32;
          local_c8[1]._1_1_ = -0xd;
          goto LAB_0044982c;
        }
      }
      if (local_60 == 0) {
        iVar1 = 0x13;
        local_d8[0] = '{';
        local_d8[1] = '\"';
        local_d8[2] = 'e';
        local_d8[3] = 'r';
        local_c8[0]._0_1_ = 'e';
        local_c8[0]._1_1_ = '\"';
        local_c8[1]._0_1_ = '}';
        local_c8[1]._1_1_ = '\0';
        local_d4[0] = 'r';
        local_d4[1] = '\"';
        local_d4[2] = ':';
        local_d4[3] = '\"';
        local_d0[0] = 'n';
        local_d0[1] = 'o';
        local_d0[2] = 't';
        local_d0[3] = ' ';
        local_cc[0] = 's';
        local_cc[1] = 't';
        local_cc[2] = 'a';
        local_cc[3] = 't';
      }
      else {
        if (local_58 != 0) {
          if (puVar3 == (undefined2 *)0x0) {
            puVar3 = &DAT_00584bf0;
          }
          if (pcVar4 == (char *)0x0) {
            pcVar4 = " ";
          }
          if (pcVar5 == (char *)0x0) {
            pcVar5 = "1";
          }
          local_34 = J_atoi(local_60);
          local_34 = local_34 & 0xffff;
          local_30 = J_atoi(local_58);
          local_30 = local_30 & 0xffff;
          uVar9 = J_atoi(puVar3);
          iVar7 = strcmp(__s1,"add");
          if (iVar7 == 0) {
            iVar7 = user_add(local_34,local_30 & 0xff,iVar1,local_68,local_38,iVar2,&local_70,uVar9,
                             pcVar4,pcVar5,local_50,local_4c,local_48,local_54,0,0,local_44,local_3c
                            );
          }
          else {
            iVar7 = user_mod(local_34,local_30 & 0xff,iVar1,local_68,local_38,iVar2,&local_70,uVar9,
                             pcVar4,pcVar5,local_50,local_4c,local_48,local_54,local_44,local_3c);
          }
          if (iVar7 == -1) goto LAB_004498a4;
          uVar8 = iVar7 - 1;
          if (iVar7 == 0) {
LAB_004496e8:
            jhl_parm_commit();
            if (iVar6 != 0) {
              mem_free(iVar6);
            }
            user_data(param_1);
            return;
          }
          goto LAB_004497ec;
        }
        iVar1 = 0x11;
        local_d8[0] = '{';
        local_d8[1] = '\"';
        local_d8[2] = 'e';
        local_d8[3] = 'r';
        local_d4[0] = 'r';
        local_d4[1] = '\"';
        local_d4[2] = ':';
        local_d4[3] = '\"';
        local_d0[0] = 'n';
        local_d0[1] = 'o';
        local_d0[2] = 't';
        local_d0[3] = ' ';
        local_cc[0] = 'g';
        local_cc[1] = 'i';
        local_cc[2] = 'd';
        local_cc[3] = '\"';
        local_c8[0] = 0x7d;
      }
    }
  }
LAB_0044982c:
  if (iVar6 != 0) {
    mem_free(iVar6);
  }
LAB_00449840:
  httpd_cgi_ret(param_1,local_d8,iVar1,4);
  return;
}

