/* 
 * Function: mrprot_asp 
 * Address: 0x4632d4 
 * Callers:  
 * Callees: 0x40cca0(httpd_get_parm), 0x40f5f4(httpd_cgi_ret), 0x462f80(mrprot_data) 
 */

void mrprot_asp(undefined4 param_1)

{
  bool bVar1;
  int iVar2;
  char *pcVar3;
  char *pcVar4;
  char *__s1;
  char *pcVar5;
  char *pcVar6;
  char *pcVar7;
  char *pcVar8;
  int iVar9;
  int iStack_32090;
  char *pcStack_3208c;
  char *pcStack_32088;
  char *pcStack_32084;
  char *pcStack_32080;
  char *pcStack_3207c;
  char *pcStack_32078;
  char *pcStack_32074;
  char *pcStack_32070;
  char *pcStack_3206c;
  char *pcStack_32068;
  char *pcStack_32064;
  char *pcStack_32060;
  char *pcStack_3205c;
  char acStack_32050 [4];
  char acStack_3204c [4];
  char acStack_32048 [4];
  char acStack_32044 [4];
  char acStack_32040 [2];
  char cStack_3203e;
  char acStack_19050 [102408];
  char *local_48;
  char *local_44;
  char *local_40;
  char *local_3c;
  char *local_38;
  char *local_34;
  char *local_30;
  
  iVar2 = httpd_get_parm(param_1,"name");
  bVar1 = false;
  pcVar3 = (char *)httpd_get_parm(param_1,"en");
  pcVar4 = (char *)httpd_get_parm(param_1,"ips");
  local_48 = (char *)httpd_get_parm(param_1,&DAT_00581594);
  local_44 = (char *)httpd_get_parm(param_1,&DAT_0057f798);
  local_40 = (char *)httpd_get_parm(param_1,&DAT_00582918);
  local_3c = (char *)httpd_get_parm(param_1,"time");
  local_38 = (char *)httpd_get_parm(param_1,&DAT_0058015c);
  local_34 = (char *)httpd_get_parm(param_1,&DAT_00583508);
  local_30 = (char *)httpd_get_parm(param_1,"log");
  __s1 = (char *)httpd_get_parm(param_1,&DAT_0057e6f4);
  pcVar5 = (char *)httpd_get_parm(param_1,"type");
  pcVar6 = (char *)httpd_get_parm(param_1,"thd_type");
  pcVar7 = (char *)httpd_get_parm(param_1,&DAT_0058353c);
  pcVar8 = (char *)httpd_get_parm(param_1,"type_fei");
  if ((__s1 == (char *)0x0) ||
     ((((iVar9 = strcmp(__s1,"add"), iVar9 != 0 && (iVar9 = strcmp(__s1,"mod"), iVar9 != 0)) &&
       (iVar9 = strcmp(__s1,"del"), iVar9 != 0)) && (iVar9 = strcmp(__s1,"delall"), iVar9 != 0)))) {
    iVar2 = 0x11;
    acStack_32050[0] = '{';
    acStack_32050[1] = '\"';
    acStack_32050[2] = 'e';
    acStack_32050[3] = 'r';
    acStack_32040[0] = '}';
    acStack_32040[1] = '\0';
    acStack_3204c[0] = 'r';
    acStack_3204c[1] = '\"';
    acStack_3204c[2] = ':';
    acStack_3204c[3] = '\"';
    acStack_32048[0] = 'n';
    acStack_32048[1] = 'o';
    acStack_32048[2] = 't';
    acStack_32048[3] = ' ';
    acStack_32044[0] = 'o';
    acStack_32044[1] = 'p';
    acStack_32044[2] = 't';
    acStack_32044[3] = '\"';
LAB_00463a84:
    httpd_cgi_ret(param_1,acStack_32050,iVar2,4);
    return;
  }
  iVar9 = strcmp(__s1,"delall");
  if (iVar9 == 0) {
    iVar2 = set_rule_to_kernel(&DAT_0057fdac,__s1,&iStack_32090);
    if (iVar2 != 0) goto LAB_004639b8;
  }
  else {
    if (iVar2 == 0) {
      iVar2 = 0x12;
      acStack_32050[0] = '{';
      acStack_32050[1] = '\"';
      acStack_32050[2] = 'e';
      acStack_32050[3] = 'r';
      cStack_3203e = '\0';
      acStack_3204c[0] = 'r';
      acStack_3204c[1] = '\"';
      acStack_3204c[2] = ':';
      acStack_3204c[3] = '\"';
      acStack_32048[0] = 'n';
      acStack_32048[1] = 'o';
      acStack_32048[2] = 't';
      acStack_32048[3] = ' ';
      acStack_32044[0] = 'n';
      acStack_32044[1] = 'a';
      acStack_32044[2] = 'm';
      acStack_32044[3] = 'e';
      acStack_32040[0] = '\"';
      acStack_32040[1] = '}';
      goto LAB_00463a84;
    }
    iStack_32090 = iVar2;
    iVar9 = strcmp(__s1,"del");
    if ((iVar9 == 0) && (iVar9 = set_rule_to_kernel(&DAT_0057fdac,__s1,&iStack_32090), iVar9 == 0))
    {
      jhl_parm_get("mrprot",acStack_32050,0x19000);
      iVar9 = nvparm_del_str(acStack_32050,0x3c,0x10,iVar2,0x7c,0,acStack_19050);
      bVar1 = iVar9 != 0;
    }
    iVar9 = strcmp(__s1,"add");
    if ((iVar9 == 0) || (iVar9 = strcmp(__s1,"mod"), iVar9 == 0)) {
      if ((pcVar3 == (char *)0x0) || (*pcVar3 == '\0')) {
        pcVar3 = "1";
      }
      if ((pcVar4 == (char *)0x0) || (*pcVar4 == '\0')) {
        pcVar4 = "";
      }
      if ((local_48 == (char *)0x0) || (*local_48 == '\0')) {
        local_48 = "";
      }
      pcStack_32084 = local_48;
      if ((local_44 == (char *)0x0) || (*local_44 == '\0')) {
        local_44 = "";
      }
      pcStack_32080 = local_44;
      if ((local_40 == (char *)0x0) || (*local_40 == '\0')) {
        local_40 = "";
      }
      pcStack_3207c = local_40;
      if ((local_3c == (char *)0x0) || (*local_3c == '\0')) {
        local_3c = "OFF";
      }
      pcStack_32078 = local_3c;
      if ((pcVar5 == (char *)0x0) || (*pcVar5 == '\0')) {
        pcVar5 = "0";
      }
      if ((local_34 == (char *)0x0) || (*local_34 == '\0')) {
        local_34 = "1";
      }
      pcStack_32070 = local_34;
      if ((local_30 == (char *)0x0) || (*local_30 == '\0')) {
        local_30 = "1";
      }
      pcStack_32074 = local_30;
      if ((local_38 == (char *)0x0) || (*local_38 == '\0')) {
        local_38 = "";
      }
      pcStack_3206c = local_38;
      if ((pcVar6 == (char *)0x0) || (*pcVar6 == '\0')) {
        pcVar6 = "0";
      }
      if ((pcVar7 == (char *)0x0) || (*pcVar7 == '\0')) {
        pcVar7 = "";
      }
      if ((pcVar8 == (char *)0x0) || (*pcVar8 == '\0')) {
        pcVar8 = "0";
      }
      pcStack_3208c = pcVar3;
      pcStack_32088 = pcVar4;
      pcStack_32068 = pcVar5;
      pcStack_32064 = pcVar6;
      pcStack_32060 = pcVar7;
      pcStack_3205c = pcVar8;
      iVar9 = set_rule_to_kernel(&DAT_0057fdac,__s1,&iStack_32090);
      if (iVar9 != 0) {
        iVar2 = sprintf(acStack_32050,"{\"err\":\"%s\"}",__s1);
        goto LAB_00463a84;
      }
      iVar9 = strcmp(__s1,"mod");
      if (iVar9 == 0) {
        jhl_parm_get("mrprot",acStack_32050,0x19000);
        iVar2 = nvparm_del_str(acStack_32050,0x3c,0x10,iVar2,0x7c,0,acStack_19050);
        if (iVar2 != 0) {
          bVar1 = true;
        }
      }
      sprintf(acStack_32050,"%s|%s|%s|%s|%s|%s|%s|%s|%s|%s|%s|%s|%s|%s<",iStack_32090,pcStack_3208c,
              pcStack_32088,pcStack_32084,pcStack_32080,pcStack_3207c,pcStack_32078,pcStack_32074,
              pcStack_32070,pcStack_3206c,pcStack_32068,pcStack_32064,pcStack_32060,pcStack_3205c);
      if (!bVar1) {
        jhl_parm_get("mrprot",acStack_19050,0x19000);
        strcmp(acStack_19050," ");
        strcat(acStack_19050,acStack_32050);
        goto LAB_00463980;
      }
      strcat(acStack_19050,acStack_32050);
    }
    if (!bVar1) goto LAB_004639b8;
  }
LAB_00463980:
  jhl_parm_set("mrprot",acStack_19050);
  jhl_parm_commit();
LAB_004639b8:
  mrprot_data(param_1);
  return;
}

