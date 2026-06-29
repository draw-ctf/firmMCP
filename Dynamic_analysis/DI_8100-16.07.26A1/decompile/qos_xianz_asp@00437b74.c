/* 
 * Function: qos_xianz_asp 
 * Address: 0x437b74 
 * Callers:  
 * Callees:  
 */

/* WARNING: Removing unreachable block (ram,0x0043740c) */

void qos_xianz_asp(undefined4 param_1)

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
  undefined2 auStack_32090 [51192];
  char acStack_190a0 [102400];
  char acStack_a0 [64];
  int iStack_60;
  int iStack_5c;
  char *pcStack_58;
  char *pcStack_54;
  char *pcStack_50;
  char *pcStack_4c;
  char *pcStack_48;
  char *pcStack_44;
  char *pcStack_40;
  char *pcStack_3c;
  char *pcStack_38;
  char *pcStack_34;
  char *pcStack_30;
  
  memset(acStack_a0,0,0x40);
  iStack_5c = httpd_get_parm(param_1,"name");
  iStack_60 = 0;
  pcVar1 = (char *)httpd_get_parm(param_1,"en");
  pcVar2 = (char *)httpd_get_parm(param_1,&DAT_00583508);
  pcVar3 = (char *)httpd_get_parm(param_1,"dev_prio");
  pcVar4 = (char *)httpd_get_parm(param_1,"hi_prio");
  pcVar5 = (char *)httpd_get_parm(param_1,&DAT_00583524);
  pcStack_58 = (char *)httpd_get_parm(param_1,"type");
  pcStack_54 = (char *)httpd_get_parm(param_1,"thd_type");
  pcStack_50 = (char *)httpd_get_parm(param_1,&DAT_00583534);
  pcStack_4c = (char *)httpd_get_parm(param_1,&DAT_00583538);
  pcStack_48 = (char *)httpd_get_parm(param_1,"ips");
  pcStack_44 = (char *)httpd_get_parm(param_1,&DAT_0058015c);
  pcStack_40 = (char *)httpd_get_parm(param_1,&DAT_0058353c);
  pcStack_3c = (char *)httpd_get_parm(param_1,"shibie_id");
  pcStack_38 = (char *)httpd_get_parm(param_1,"ipport");
  pcStack_34 = (char *)httpd_get_parm(param_1,"time");
  pcStack_30 = (char *)httpd_get_parm(param_1,"flowed_val");
  __s1 = (char *)httpd_get_parm(param_1,&DAT_0057e6f4);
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
    goto LAB_00436bdc;
  }
  snprintf(acStack_a0,0x40,"sqos_%s",&DAT_005835d0);
  iVar6 = strcmp(__s1,"delall");
  if (iVar6 == 0) {
    iVar6 = set_qos_to_kernel(&DAT_005835d0,__s1,&iStack_320f0);
    if (iVar6 != 0) goto LAB_00436afc;
  }
  else {
    if (iStack_5c == 0) {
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
      goto LAB_00436bdc;
    }
    iStack_320f0 = iStack_5c;
    iVar6 = strcmp(__s1,"del");
    if ((iVar6 == 0) && (iVar6 = set_qos_to_kernel(&DAT_005835d0,__s1,&iStack_320f0), -1 < iVar6)) {
      jhl_parm_get(acStack_a0,acStack_320a0,0x19000);
      memset(acStack_190a0,0,0x19000);
      iVar6 = nvparm_del_str(acStack_320a0,0x3c,0x13,iStack_5c,0x7c,0,acStack_190a0);
      if (iVar6 != 0) {
        iStack_60 = 1;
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
      iVar6 = nvparm_find_str(acStack_190a0,0x3c,0x13,iStack_5c,0x7c,0);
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
        httpd_cgi_ret(param_1,acStack_320a0,uVar8,4);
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
      if ((pcStack_58 == (char *)0x0) || (*pcStack_58 == '\0')) {
        pcStack_58 = "0";
      }
      pcStack_320d8 = pcStack_58;
      if ((pcStack_54 == (char *)0x0) || (*pcStack_54 == '\0')) {
        pcStack_54 = "0";
      }
      pcStack_320d4 = pcStack_54;
      if ((pcStack_50 == (char *)0x0) || (*pcStack_50 == '\0')) {
        pcStack_50 = "0";
      }
      pcStack_320d0 = pcStack_50;
      if ((pcStack_4c == (char *)0x0) || (*pcStack_4c == '\0')) {
        pcStack_4c = "0";
      }
      pcStack_320cc = pcStack_4c;
      if ((pcStack_48 == (char *)0x0) || (*pcStack_48 == '\0')) {
        pcStack_48 = "";
      }
      pcStack_320c8 = pcStack_48;
      if ((pcStack_44 == (char *)0x0) || (*pcStack_44 == '\0')) {
        pcStack_44 = "";
      }
      pcStack_320c4 = pcStack_44;
      if ((pcStack_40 == (char *)0x0) || (*pcStack_40 == '\0')) {
        pcStack_40 = "";
      }
      pcStack_320c0 = pcStack_40;
      if ((pcStack_3c == (char *)0x0) || (*pcStack_3c == '\0')) {
        pcStack_3c = "00000000";
      }
      pcStack_320bc = pcStack_3c;
      if ((pcStack_38 == (char *)0x0) || (*pcStack_38 == '\0')) {
        pcStack_38 = "";
      }
      pcStack_320b8 = pcStack_38;
      if ((pcStack_34 == (char *)0x0) || (*pcStack_34 == '\0')) {
        pcStack_34 = "OFF";
      }
      pcStack_320b4 = pcStack_34;
      if ((pcStack_30 == (char *)0x0) || (*pcStack_30 == '\0')) {
        pcStack_30 = "0";
      }
      pcStack_320b0 = pcStack_30;
      pcStack_320ec = pcVar1;
      pcStack_320e8 = pcVar2;
      pcStack_320e4 = pcVar3;
      pcStack_320e0 = pcVar4;
      pcStack_320dc = pcVar5;
      iVar6 = set_qos_to_kernel(&DAT_005835d0,__s1,&iStack_320f0);
      if (-1 < iVar6) {
        jhl_parm_get(acStack_a0,acStack_320a0,0x19000);
        memset(acStack_190a0,0,0x19000);
        iVar6 = nvparm_del_str(acStack_320a0,0x3c,0x13,iStack_5c,0x7c,0,acStack_190a0);
        if (iVar6 != 0) {
          iStack_60 = 1;
        }
        sprintf(acStack_320a0,"%s|%s|%s|%s|%s|%s|%s|%s|%s|%s|%s|%s|%s|%s|%s|%s|%s<",iStack_320f0,
                pcStack_320ec,pcStack_320e8,pcStack_320e4,pcStack_320e0,pcStack_320dc,pcStack_320d8,
                pcStack_320d4,pcStack_320d0,pcStack_320cc,pcStack_320c8,pcStack_320c4,pcStack_320c0,
                pcStack_320bc,pcStack_320b8,pcStack_320b4,pcStack_320b0);
        if (iStack_60 == 0) {
          jhl_parm_get(acStack_a0,acStack_190a0,0x19000);
          strcmp(acStack_190a0," ");
          strcat(acStack_190a0,acStack_320a0);
          goto LAB_00436abc;
        }
        strcat(acStack_190a0,acStack_320a0);
      }
    }
    if (iStack_60 == 0) goto LAB_00436afc;
  }
LAB_00436abc:
  jhl_parm_set(acStack_a0,acStack_190a0);
  jhl_parm_commit();
LAB_00436afc:
  spqos_data(&DAT_005835d0,param_1);
  return;
}

