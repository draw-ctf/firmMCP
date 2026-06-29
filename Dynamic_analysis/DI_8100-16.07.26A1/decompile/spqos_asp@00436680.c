/* 
 * Function: spqos_asp 
 * Address: 0x436680 
 * Callers:  
 * Callees: 0x40cca0(httpd_get_parm), 0x40f5f4(httpd_cgi_ret), 0x4363e0(spqos_data) 
 */

void spqos_asp(int param_1,undefined4 param_2)

{
  char *pcVar1;
  char *pcVar2;
  char *pcVar3;
  char *pcVar4;
  char *pcVar5;
  char *__s1;
  int iVar6;
  int iVar7;
  undefined4 uVar8;
  undefined4 uVar9;
  undefined4 uVar10;
  undefined4 uVar11;
  undefined4 *puVar12;
  int iStack_320f0;
  char *pcStack_320ec;
  char *pcStack_320e8;
  char *pcStack_320e4;
  char *pcStack_320e0;
  char *pcStack_320dc;
  char *pcStack_320d8;
  char *pcStack_320d4;
  char *pcStack_320d0;
  char *pcStack_320cc;
  char *pcStack_320c8;
  char *pcStack_320c4;
  char *pcStack_320c0;
  char *pcStack_320bc;
  char *pcStack_320b8;
  char *pcStack_320b4;
  char *pcStack_320b0;
  char acStack_320a0 [4];
  char acStack_3209c [4];
  char acStack_32098 [4];
  char acStack_32094 [4];
  char acStack_32090 [4];
  char acStack_3208c [4];
  char cStack_32088;
  char acStack_190a0 [102400];
  char acStack_a0 [64];
  int local_60;
  int local_5c;
  char *local_58;
  char *local_54;
  char *local_50;
  char *local_4c;
  char *local_48;
  char *local_44;
  char *local_40;
  char *local_3c;
  char *local_38;
  char *local_34;
  char *local_30;
  
  memset(acStack_a0,0,0x40);
  local_5c = httpd_get_parm(param_2,"name");
  local_60 = 0;
  pcVar1 = (char *)httpd_get_parm(param_2,"en");
  pcVar2 = (char *)httpd_get_parm(param_2,&DAT_00583508);
  pcVar3 = (char *)httpd_get_parm(param_2,"dev_prio");
  pcVar4 = (char *)httpd_get_parm(param_2,"hi_prio");
  pcVar5 = (char *)httpd_get_parm(param_2,&DAT_00583524);
  local_58 = (char *)httpd_get_parm(param_2,"type");
  local_54 = (char *)httpd_get_parm(param_2,"thd_type");
  local_50 = (char *)httpd_get_parm(param_2,&DAT_00583534);
  local_4c = (char *)httpd_get_parm(param_2,&DAT_00583538);
  local_48 = (char *)httpd_get_parm(param_2,"ips");
  local_44 = (char *)httpd_get_parm(param_2,&DAT_0058015c);
  local_40 = (char *)httpd_get_parm(param_2,&DAT_0058353c);
  local_3c = (char *)httpd_get_parm(param_2,"shibie_id");
  local_38 = (char *)httpd_get_parm(param_2,"ipport");
  local_34 = (char *)httpd_get_parm(param_2,"time");
  local_30 = (char *)httpd_get_parm(param_2,"flowed_val");
  __s1 = (char *)httpd_get_parm(param_2,&DAT_0057e6f4);
  if (param_1 == 0) {
    uVar8 = 0x18;
    acStack_320a0[0] = '{';
    acStack_320a0[1] = '\"';
    acStack_320a0[2] = 'e';
    acStack_320a0[3] = 'r';
    cStack_32088 = '\0';
    acStack_3209c[0] = 'r';
    acStack_3209c[1] = '\"';
    acStack_3209c[2] = ':';
    acStack_3209c[3] = '\"';
    acStack_32098[0] = 'n';
    acStack_32098[1] = 'o';
    acStack_32098[2] = 't';
    acStack_32098[3] = ' ';
    acStack_32094[0] = 't';
    acStack_32094[1] = 'y';
    acStack_32094[2] = 'p';
    acStack_32094[3] = 'e';
    acStack_32090[0] = ' ';
    acStack_32090[1] = 'p';
    acStack_32090[2] = 'a';
    acStack_32090[3] = 'r';
    acStack_3208c[0] = 'a';
    acStack_3208c[1] = 'm';
    acStack_3208c[2] = '\"';
    acStack_3208c[3] = '}';
    goto LAB_00436bdc;
  }
  if ((__s1 == (char *)0x0) ||
     ((((iVar6 = strcmp(__s1,"add"), iVar6 != 0 && (iVar6 = strcmp(__s1,"mod"), iVar6 != 0)) &&
       (iVar6 = strcmp(__s1,"del"), iVar6 != 0)) && (iVar6 = strcmp(__s1,"delall"), iVar6 != 0)))) {
    uVar8 = 0x11;
    acStack_320a0[0] = '{';
    acStack_320a0[1] = '\"';
    acStack_320a0[2] = 'e';
    acStack_320a0[3] = 'r';
    acStack_3209c[0] = 'r';
    acStack_3209c[1] = '\"';
    acStack_3209c[2] = ':';
    acStack_3209c[3] = '\"';
    acStack_32098[0] = 'n';
    acStack_32098[1] = 'o';
    acStack_32098[2] = 't';
    acStack_32098[3] = ' ';
    acStack_32094[0] = 'o';
    acStack_32094[1] = 'p';
    acStack_32094[2] = 't';
    acStack_32094[3] = '\"';
    acStack_32090[0] = '}';
    acStack_32090[1] = '\0';
    goto LAB_00436bdc;
  }
  snprintf(acStack_a0,0x40,"sqos_%s",param_1);
  iVar6 = strcmp(__s1,"delall");
  if (iVar6 == 0) {
    iVar6 = set_qos_to_kernel(param_1,__s1,&iStack_320f0);
    if (iVar6 != 0) goto LAB_00436afc;
  }
  else {
    if (local_5c == 0) {
      uVar8 = 0x12;
      acStack_320a0[0] = '{';
      acStack_320a0[1] = '\"';
      acStack_320a0[2] = 'e';
      acStack_320a0[3] = 'r';
      acStack_3209c[0] = 'r';
      acStack_3209c[1] = '\"';
      acStack_3209c[2] = ':';
      acStack_3209c[3] = '\"';
      acStack_32098[0] = 'n';
      acStack_32098[1] = 'o';
      acStack_32098[2] = 't';
      acStack_32098[3] = ' ';
      acStack_32094[0] = 'n';
      acStack_32094[1] = 'a';
      acStack_32094[2] = 'm';
      acStack_32094[3] = 'e';
      acStack_32090[0] = '\"';
      acStack_32090[1] = '}';
      acStack_32090[2] = '\0';
      goto LAB_00436bdc;
    }
    iStack_320f0 = local_5c;
    iVar6 = strcmp(__s1,"del");
    if ((iVar6 == 0) && (iVar6 = set_qos_to_kernel(param_1,__s1,&iStack_320f0), -1 < iVar6)) {
      jhl_parm_get(acStack_a0,acStack_320a0,0x19000);
      memset(acStack_190a0,0,0x19000);
      iVar6 = nvparm_del_str(acStack_320a0,0x3c,0x13,local_5c,0x7c,0,acStack_190a0);
      if (iVar6 != 0) {
        local_60 = 1;
      }
      iVar6 = strcmp(__s1,"add");
      if (iVar6 == 0) goto LAB_004372c8;
LAB_00436a88:
      iVar7 = strcmp(__s1,"mod");
      if (iVar7 == 0) {
        if (iVar6 == 0) goto LAB_004372c8;
        goto LAB_00436c3c;
      }
    }
    else {
      iVar6 = strcmp(__s1,"add");
      if (iVar6 != 0) goto LAB_00436a88;
LAB_004372c8:
      jhl_parm_get(acStack_a0,acStack_190a0,0x19000);
      iVar6 = nvparm_find_str(acStack_190a0,0x3c,0x13,local_5c,0x7c,0);
      if (iVar6 != 0) {
        pcVar1 = acStack_320a0;
        puVar12 = &DAT_0058057c;
        do {
          uVar8 = *puVar12;
          uVar9 = puVar12[1];
          uVar10 = puVar12[2];
          uVar11 = puVar12[3];
          puVar12 = puVar12 + 4;
          *(undefined4 *)pcVar1 = uVar8;
          *(undefined4 *)(pcVar1 + 4) = uVar9;
          *(undefined4 *)(pcVar1 + 8) = uVar10;
          *(undefined4 *)(pcVar1 + 0xc) = uVar11;
          pcVar1 = pcVar1 + 0x10;
        } while (puVar12 != (undefined4 *)&DAT_0058059c);
        uVar8 = 0x21;
        pcVar1[0] = '}';
        pcVar1[1] = '\0';
LAB_00436bdc:
        httpd_cgi_ret(param_2,acStack_320a0,uVar8,4);
        return;
      }
LAB_00436c3c:
      if ((pcVar1 == (char *)0x0) || (*pcVar1 == '\0')) {
        pcVar1 = "0";
      }
      if ((pcVar2 == (char *)0x0) || (*pcVar2 == '\0')) {
        pcVar2 = "0";
      }
      if ((pcVar3 == (char *)0x0) || (*pcVar3 == '\0')) {
        pcVar3 = "0";
      }
      if ((pcVar4 == (char *)0x0) || (*pcVar4 == '\0')) {
        pcVar4 = "0";
      }
      if ((pcVar5 == (char *)0x0) || (*pcVar5 == '\0')) {
        pcVar5 = "0";
      }
      if ((local_58 == (char *)0x0) || (*local_58 == '\0')) {
        local_58 = "0";
      }
      pcStack_320d8 = local_58;
      if ((local_54 == (char *)0x0) || (*local_54 == '\0')) {
        local_54 = "0";
      }
      pcStack_320d4 = local_54;
      if ((local_50 == (char *)0x0) || (*local_50 == '\0')) {
        local_50 = "0";
      }
      pcStack_320d0 = local_50;
      if ((local_4c == (char *)0x0) || (*local_4c == '\0')) {
        local_4c = "0";
      }
      pcStack_320cc = local_4c;
      if ((local_48 == (char *)0x0) || (*local_48 == '\0')) {
        local_48 = "";
      }
      pcStack_320c8 = local_48;
      if ((local_44 == (char *)0x0) || (*local_44 == '\0')) {
        local_44 = "";
      }
      pcStack_320c4 = local_44;
      if ((local_40 == (char *)0x0) || (*local_40 == '\0')) {
        local_40 = "";
      }
      pcStack_320c0 = local_40;
      if ((local_3c == (char *)0x0) || (*local_3c == '\0')) {
        local_3c = "00000000";
      }
      pcStack_320bc = local_3c;
      if ((local_38 == (char *)0x0) || (*local_38 == '\0')) {
        local_38 = "";
      }
      pcStack_320b8 = local_38;
      if ((local_34 == (char *)0x0) || (*local_34 == '\0')) {
        local_34 = "OFF";
      }
      pcStack_320b4 = local_34;
      if ((local_30 == (char *)0x0) || (*local_30 == '\0')) {
        local_30 = "0";
      }
      pcStack_320b0 = local_30;
      pcStack_320ec = pcVar1;
      pcStack_320e8 = pcVar2;
      pcStack_320e4 = pcVar3;
      pcStack_320e0 = pcVar4;
      pcStack_320dc = pcVar5;
      iVar6 = set_qos_to_kernel(param_1,__s1,&iStack_320f0);
      if (-1 < iVar6) {
        jhl_parm_get(acStack_a0,acStack_320a0,0x19000);
        memset(acStack_190a0,0,0x19000);
        iVar6 = nvparm_del_str(acStack_320a0,0x3c,0x13,local_5c,0x7c,0,acStack_190a0);
        if (iVar6 != 0) {
          local_60 = 1;
        }
        sprintf(acStack_320a0,"%s|%s|%s|%s|%s|%s|%s|%s|%s|%s|%s|%s|%s|%s|%s|%s|%s<",iStack_320f0,
                pcStack_320ec,pcStack_320e8,pcStack_320e4,pcStack_320e0,pcStack_320dc,pcStack_320d8,
                pcStack_320d4,pcStack_320d0,pcStack_320cc,pcStack_320c8,pcStack_320c4,pcStack_320c0,
                pcStack_320bc,pcStack_320b8,pcStack_320b4,pcStack_320b0);
        if (local_60 == 0) {
          jhl_parm_get(acStack_a0,acStack_190a0,0x19000);
          strcmp(acStack_190a0," ");
          strcat(acStack_190a0,acStack_320a0);
          goto LAB_00436abc;
        }
        strcat(acStack_190a0,acStack_320a0);
      }
    }
    if (local_60 == 0) goto LAB_00436afc;
  }
LAB_00436abc:
  jhl_parm_set(acStack_a0,acStack_190a0);
  jhl_parm_commit();
LAB_00436afc:
  spqos_data(param_1,param_2);
  return;
}

