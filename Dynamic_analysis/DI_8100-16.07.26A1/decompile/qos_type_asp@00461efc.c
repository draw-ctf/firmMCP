/* 
 * Function: qos_type_asp 
 * Address: 0x461efc 
 * Callers:  
 * Callees: 0x40cca0(httpd_get_parm), 0x40f5f4(httpd_cgi_ret), 0x461d40(qos_type_data) 
 */

void qos_type_asp(undefined4 param_1)

{
  bool bVar1;
  int iVar2;
  char *pcVar3;
  char *pcVar4;
  char *pcVar5;
  char *pcVar6;
  char *pcVar7;
  char *pcVar8;
  char *pcVar9;
  char *__s1;
  int iVar10;
  int iVar11;
  undefined4 uVar12;
  int iStack_32088;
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
  char *pcStack_32058;
  char *pcStack_32054;
  char acStack_32048 [8];
  char acStack_32040 [4];
  char acStack_3203c [4];
  char cStack_32038;
  char acStack_19048 [102408];
  char *local_40;
  char *local_3c;
  char *local_38;
  char *local_34;
  char *local_30;
  char *local_2c;
  
  iVar2 = httpd_get_parm(param_1,"name");
  bVar1 = false;
  pcVar3 = (char *)httpd_get_parm(param_1,"id");
  local_40 = (char *)httpd_get_parm(param_1,"f_ips_id");
  local_3c = (char *)httpd_get_parm(param_1,"f_dns_id");
  local_38 = (char *)httpd_get_parm(param_1,"prot_id");
  pcVar4 = (char *)httpd_get_parm(param_1,"ips_en");
  pcVar5 = (char *)httpd_get_parm(param_1,"shibie_id");
  pcVar6 = (char *)httpd_get_parm(param_1,"shibie_en");
  pcVar7 = (char *)httpd_get_parm(param_1,"shibie_gid");
  pcVar8 = (char *)httpd_get_parm(param_1,"thd_type");
  pcVar9 = (char *)httpd_get_parm(param_1,&DAT_0058353c);
  local_34 = (char *)httpd_get_parm(param_1,&DAT_00584f88);
  local_30 = (char *)httpd_get_parm(param_1,&DAT_0058797c);
  local_2c = (char *)httpd_get_parm(param_1,&DAT_00583508);
  __s1 = (char *)httpd_get_parm(param_1,&DAT_0057e6f4);
  if ((__s1 == (char *)0x0) ||
     ((((iVar10 = strcmp(__s1,"add"), iVar10 != 0 && (iVar10 = strcmp(__s1,"mod"), iVar10 != 0)) &&
       (iVar10 = strcmp(__s1,"del"), iVar10 != 0)) && (iVar10 = strcmp(__s1,"def"), iVar10 != 0))))
  {
    pcVar3 = "{err:\'not opt\'}";
    acStack_3203c[0] = 't';
    acStack_3203c[1] = '\'';
    acStack_3203c[2] = '}';
    acStack_3203c[3] = '\0';
LAB_00462654:
    uVar12 = 0xf;
    acStack_32048._4_4_ = *(undefined4 *)(pcVar3 + 4);
    acStack_32040 = *(char (*) [4])(pcVar3 + 8);
LAB_0046266c:
    builtin_strncpy(acStack_32048,"{err",4);
    httpd_cgi_ret(param_1,acStack_32048,uVar12,4);
    return;
  }
  iVar10 = strcmp(__s1,"def");
  if (iVar10 == 0) {
    pcVar3 = (char *)httpd_get_parm(param_1,&DAT_00580634);
    if ((pcVar3 == (char *)0x0) ||
       (((iVar2 = strcmp(pcVar3,"1"), iVar2 != 0 && (iVar2 = strcmp(pcVar3,"2"), iVar2 != 0)) &&
        (iVar2 = strcmp(pcVar3,"3"), iVar2 != 0)))) {
      pcVar3 = "{err:\'def err\'}";
      acStack_3203c[0] = 'r';
      acStack_3203c[1] = '\'';
      acStack_3203c[2] = '}';
      acStack_3203c[3] = '\0';
      goto LAB_00462654;
    }
    pcStack_32084 = "0";
    pcStack_32058 = pcVar3;
    iVar2 = set_rule_to_kernel(&DAT_00582928,__s1,&iStack_32088);
    if (iVar2 != 0) goto LAB_004625a4;
    pcVar4 = "qostypeDef";
  }
  else {
    if (iVar2 == 0) {
      uVar12 = 0x10;
      cStack_32038 = '\0';
      acStack_32048[4] = ':';
      acStack_32048[5] = '\'';
      acStack_32048[6] = 'n';
      acStack_32048[7] = 'o';
      acStack_32040[0] = 't';
      acStack_32040[1] = ' ';
      acStack_32040[2] = 'n';
      acStack_32040[3] = 'a';
      acStack_3203c[0] = 'm';
      acStack_3203c[1] = 'e';
      acStack_3203c[2] = '\'';
      acStack_3203c[3] = '}';
      goto LAB_0046266c;
    }
    iStack_32088 = iVar2;
    if ((pcVar3 == (char *)0x0) || (*pcVar3 == '\0')) {
      pcStack_32084 = "0";
      iVar10 = strcmp(__s1,"del");
    }
    else {
      pcStack_32084 = pcVar3;
      iVar10 = strcmp(__s1,"del");
    }
    if ((iVar10 == 0) &&
       (iVar10 = set_rule_to_kernel(&DAT_00582928,__s1,&iStack_32088), iVar10 != -1)) {
      jhl_parm_get("qostypeAll",acStack_32048,0x19000);
      iVar10 = nvparm_del_str(acStack_32048,0x3c,0x10,iVar2,0x7c,0,acStack_19048);
      bVar1 = iVar10 != 0;
    }
    iVar10 = strcmp(__s1,"add");
    if ((iVar10 == 0) || (iVar10 = strcmp(__s1,"mod"), iVar10 == 0)) {
      if ((pcVar4 == (char *)0x0) || (*pcVar4 == '\0')) {
        pcVar4 = "0";
      }
      if ((local_40 == (char *)0x0) || (*local_40 == '\0')) {
        local_40 = "";
      }
      pcStack_32080 = local_40;
      if ((local_3c == (char *)0x0) || (*local_3c == '\0')) {
        local_3c = "";
      }
      pcStack_3207c = local_3c;
      if ((local_38 == (char *)0x0) || (*local_38 == '\0')) {
        local_38 = "";
      }
      pcStack_32078 = local_38;
      if ((pcVar5 == (char *)0x0) || (*pcVar5 == '\0')) {
        pcVar5 = "";
      }
      if ((pcVar6 == (char *)0x0) || (*pcVar6 == '\0')) {
        pcVar6 = "0";
      }
      if ((pcVar7 == (char *)0x0) || (*pcVar7 == '\0')) {
        pcVar7 = "";
      }
      if ((pcVar8 == (char *)0x0) || (*pcVar8 == '\0')) {
        pcVar8 = "0";
      }
      if ((pcVar9 == (char *)0x0) || (*pcVar9 == '\0')) {
        pcVar9 = "";
      }
      if ((local_34 == (char *)0x0) || (*local_34 == '\0')) {
        local_34 = "0";
      }
      pcStack_3205c = local_34;
      if ((local_30 == (char *)0x0) || (*local_30 == '\0')) {
        local_30 = "2";
      }
      pcStack_32058 = local_30;
      if ((local_2c == (char *)0x0) || (*local_2c == '\0')) {
        local_2c = "1";
      }
      pcStack_32054 = local_2c;
      pcStack_32074 = pcVar4;
      pcStack_32070 = pcVar5;
      pcStack_3206c = pcVar6;
      pcStack_32068 = pcVar7;
      pcStack_32064 = pcVar8;
      pcStack_32060 = pcVar9;
      iVar10 = set_rule_to_kernel(&DAT_00582928,__s1,&iStack_32088);
      if (iVar10 < 0) goto LAB_00462550;
      iVar11 = strcmp(__s1,"mod");
      if (iVar11 == 0) {
        jhl_parm_get("qostypeAll",acStack_32048,0x19000);
        iVar2 = nvparm_del_str(acStack_32048,0x3c,0x10,iVar2,0x7c,0,acStack_19048);
        if (iVar2 != 0) {
          bVar1 = true;
        }
      }
      sprintf(acStack_32048,"%s|%d|%s|%s|%s|%s|%s|%s|%s|%s|%s|%s|%s|%s<",iStack_32088,iVar10,
              pcStack_32080,pcStack_3207c,pcStack_32078,pcStack_32074,pcStack_32070,pcStack_3206c,
              pcStack_32068,pcStack_32064,pcStack_32060,pcStack_3205c,pcStack_32058,pcStack_32054);
      if (bVar1) {
        strcat(acStack_19048,acStack_32048);
        bVar1 = true;
        goto LAB_00462550;
      }
      jhl_parm_get("qostypeAll",acStack_19048,0x19000);
      strcmp(acStack_19048," ");
      strcat(acStack_19048,acStack_32048);
    }
    else {
LAB_00462550:
      if (!bVar1) goto LAB_004625a4;
    }
    pcVar3 = acStack_19048;
    pcVar4 = "qostypeAll";
  }
  jhl_parm_set(pcVar4,pcVar3);
  jhl_parm_commit();
LAB_004625a4:
  qos_type_data(param_1);
  return;
}

