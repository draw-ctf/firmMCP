/* 
 * Function: acc_asp 
 * Address: 0x460324 
 * Callers:  
 * Callees: 0x40cca0(httpd_get_parm), 0x40f5f4(httpd_cgi_ret), 0x460184(acc_data) 
 */

void acc_asp(undefined4 param_1)

{
  bool bVar1;
  char *pcVar2;
  char *pcVar3;
  undefined **ppuVar4;
  char *pcVar5;
  char *pcVar6;
  char *__s1;
  char *pcVar7;
  char *pcVar8;
  int iVar9;
  char *pcStack_32080;
  char *pcStack_3207c;
  undefined **ppuStack_32078;
  char *pcStack_32074;
  char *pcStack_32070;
  char *pcStack_3206c;
  char *pcStack_32068;
  char *pcStack_32064;
  char *pcStack_32060;
  char *pcStack_3205c;
  char *pcStack_32058;
  char *pcStack_32054;
  char acStack_32048 [4];
  char acStack_32044 [4];
  char acStack_32040 [4];
  char acStack_3203c [4];
  char acStack_32038 [2];
  char cStack_32036;
  char acStack_19048 [102408];
  char *local_40;
  char *local_3c;
  char *local_38;
  char *local_34;
  char *local_30;
  
  pcVar2 = (char *)httpd_get_parm(param_1,"name");
  bVar1 = false;
  pcVar3 = (char *)httpd_get_parm(param_1,"en");
  ppuVar4 = (undefined **)httpd_get_parm(param_1,"ips");
  pcVar5 = (char *)httpd_get_parm(param_1,&DAT_00581594);
  pcVar6 = (char *)httpd_get_parm(param_1,&DAT_0057f798);
  local_40 = (char *)httpd_get_parm(param_1,&DAT_00582918);
  local_3c = (char *)httpd_get_parm(param_1,"time");
  local_38 = (char *)httpd_get_parm(param_1,"act");
  local_34 = (char *)httpd_get_parm(param_1,&DAT_00583508);
  local_30 = (char *)httpd_get_parm(param_1,"log");
  __s1 = (char *)httpd_get_parm(param_1,&DAT_0057e6f4);
  pcVar7 = (char *)httpd_get_parm(param_1,"thd_type");
  pcVar8 = (char *)httpd_get_parm(param_1,&DAT_0058353c);
  if ((__s1 == (char *)0x0) ||
     ((((iVar9 = strcmp(__s1,"add"), iVar9 != 0 && (iVar9 = strcmp(__s1,"mod"), iVar9 != 0)) &&
       (iVar9 = strcmp(__s1,"del"), iVar9 != 0)) &&
      ((iVar9 = strcmp(__s1,"def"), iVar9 != 0 && (iVar9 = strcmp(__s1,"delall"), iVar9 != 0)))))) {
    pcVar2 = "{\"err\":\"not opt\"}";
LAB_00460a80:
    acStack_32038[0] = '}';
    acStack_32038[1] = '\0';
    acStack_32048[0] = '{';
    acStack_32048[1] = '\"';
    acStack_32048[2] = 'e';
    acStack_32048[3] = 'r';
    iVar9 = 0x11;
    acStack_32044 = *(char (*) [4])(pcVar2 + 4);
    acStack_32040 = *(char (*) [4])(pcVar2 + 8);
    acStack_3203c = *(char (*) [4])(pcVar2 + 0xc);
LAB_00460aa0:
    httpd_cgi_ret(param_1,acStack_32048,iVar9,4);
    return;
  }
  iVar9 = strcmp(__s1,"delall");
  if (iVar9 == 0) {
    iVar9 = set_rule_to_kernel(&DAT_005849dc,__s1,&pcStack_32080);
    if (iVar9 != 0) goto LAB_00460930;
LAB_004608f4:
    pcVar2 = acStack_19048;
    pcVar3 = "accAll";
  }
  else {
    iVar9 = strcmp(__s1,"def");
    if (iVar9 != 0) {
      if (pcVar2 == (char *)0x0) {
        iVar9 = 0x12;
        acStack_32048[0] = '{';
        acStack_32048[1] = '\"';
        acStack_32048[2] = 'e';
        acStack_32048[3] = 'r';
        cStack_32036 = '\0';
        acStack_32044[0] = 'r';
        acStack_32044[1] = '\"';
        acStack_32044[2] = ':';
        acStack_32044[3] = '\"';
        acStack_32040[0] = 'n';
        acStack_32040[1] = 'o';
        acStack_32040[2] = 't';
        acStack_32040[3] = ' ';
        acStack_3203c[0] = 'n';
        acStack_3203c[1] = 'a';
        acStack_3203c[2] = 'm';
        acStack_3203c[3] = 'e';
        acStack_32038[0] = '\"';
        acStack_32038[1] = '}';
        goto LAB_00460aa0;
      }
      pcStack_32080 = pcVar2;
      iVar9 = strcmp(__s1,"del");
      if ((iVar9 == 0) &&
         (iVar9 = set_rule_to_kernel(&DAT_005849dc,__s1,&pcStack_32080), iVar9 == 0)) {
        jhl_parm_get("accAll",acStack_32048,0x19000);
        iVar9 = nvparm_del_str(acStack_32048,0x3c,0xe,pcVar2,0x7c,0,acStack_19048);
        bVar1 = iVar9 != 0;
      }
      iVar9 = strcmp(__s1,"add");
      if ((iVar9 == 0) || (iVar9 = strcmp(__s1,"mod"), iVar9 == 0)) {
        if ((pcVar3 == (char *)0x0) || (*pcVar3 == '\0')) {
          pcVar3 = "1";
        }
        if ((ppuVar4 == (undefined **)0x0) || (*(char *)ppuVar4 == '\0')) {
          ppuVar4 = &PTR_DAT_0058371c;
        }
        if ((pcVar5 == (char *)0x0) || (*pcVar5 == '\0')) {
          pcVar5 = "";
        }
        if ((pcVar6 == (char *)0x0) || (*pcVar6 == '\0')) {
          pcVar6 = "";
        }
        if ((local_40 == (char *)0x0) || (*local_40 == '\0')) {
          local_40 = "";
        }
        pcStack_3206c = local_40;
        if ((local_3c == (char *)0x0) || (*local_3c == '\0')) {
          local_3c = "OFF";
        }
        pcStack_32068 = local_3c;
        if ((local_38 == (char *)0x0) || (*local_38 == '\0')) {
          local_38 = "1";
        }
        pcStack_3205c = local_38;
        if ((local_34 == (char *)0x0) || (*local_34 == '\0')) {
          local_34 = "1";
        }
        pcStack_32060 = local_34;
        if ((local_30 == (char *)0x0) || (*local_30 == '\0')) {
          local_30 = "1";
        }
        pcStack_32064 = local_30;
        if ((pcVar7 == (char *)0x0) || (*pcVar7 == '\0')) {
          pcVar7 = "0";
        }
        if ((pcVar8 == (char *)0x0) || (*pcVar8 == '\0')) {
          pcVar8 = "";
        }
        pcStack_3207c = pcVar3;
        ppuStack_32078 = ppuVar4;
        pcStack_32074 = pcVar5;
        pcStack_32070 = pcVar6;
        pcStack_32058 = pcVar7;
        pcStack_32054 = pcVar8;
        iVar9 = set_rule_to_kernel(&DAT_005849dc,__s1,&pcStack_32080);
        if (iVar9 != 0) {
          iVar9 = sprintf(acStack_32048,"{\"err\":\"%s\"}",__s1);
          goto LAB_00460aa0;
        }
        iVar9 = strcmp(__s1,"mod");
        if (iVar9 == 0) {
          jhl_parm_get("accAll",acStack_32048,0x19000);
          iVar9 = nvparm_del_str(acStack_32048,0x3c,0xe,pcVar2,0x7c,0,acStack_19048);
          if (iVar9 != 0) {
            bVar1 = true;
          }
        }
        sprintf(acStack_32048,"%s|%s|%s|%s|%s|%s|%s|%s|%s|%s|%s|%s<",pcStack_32080,pcStack_3207c,
                ppuStack_32078,pcStack_32074,pcStack_32070,pcStack_3206c,pcStack_32068,pcStack_32064
                ,pcStack_32060,pcStack_3205c,pcStack_32058,pcStack_32054);
        if (!bVar1) {
          jhl_parm_get("accAll",acStack_19048,0x19000);
          strcmp(acStack_19048," ");
          strcat(acStack_19048,acStack_32048);
          goto LAB_004608f4;
        }
        strcat(acStack_19048,acStack_32048);
      }
      if (!bVar1) goto LAB_00460930;
      goto LAB_004608f4;
    }
    pcVar2 = (char *)httpd_get_parm(param_1,&DAT_00580634);
    if ((pcVar2 == (char *)0x0) ||
       (((iVar9 = strcmp(pcVar2,"off"), iVar9 != 0 && (iVar9 = strcmp(pcVar2,"accept"), iVar9 != 0))
        && (iVar9 = strcmp(pcVar2,"drop"), iVar9 != 0)))) {
      pcVar2 = "{\"err\":\"def err\"}";
      goto LAB_00460a80;
    }
    pcStack_32080 = pcVar2;
    iVar9 = set_rule_to_kernel(&DAT_005849dc,__s1,&pcStack_32080);
    if (iVar9 != 0) goto LAB_00460930;
    pcVar3 = "accAct";
  }
  jhl_parm_set(pcVar3,pcVar2);
  jhl_parm_commit();
LAB_00460930:
  acc_data(param_1);
  return;
}

