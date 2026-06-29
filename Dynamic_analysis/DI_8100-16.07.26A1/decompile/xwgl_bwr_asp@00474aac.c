/* 
 * Function: xwgl_bwr_asp 
 * Address: 0x474aac 
 * Callers:  
 * Callees: 0x40cca0(httpd_get_parm), 0x40f5f4(httpd_cgi_ret), 0x4748b0(xwgl_bwr_data) 
 */

void xwgl_bwr_asp(undefined4 param_1)

{
  bool bVar1;
  char *pcVar2;
  char *pcVar3;
  char *__s1;
  int iVar4;
  char *pcVar5;
  int iVar6;
  int iVar7;
  undefined4 uVar8;
  undefined4 uVar9;
  undefined4 uVar10;
  undefined4 uVar11;
  undefined4 *puVar12;
  char *pcStack_32088;
  char *pcStack_32084;
  char *pcStack_32080;
  char *pcStack_3207c;
  char *pcStack_32078;
  char acStack_32070 [64];
  char acStack_32030 [4];
  char acStack_3202c [4];
  char acStack_32028 [4];
  char acStack_32024 [4];
  char acStack_32020 [4];
  char acStack_3201c [4];
  char cStack_32018;
  char acStack_19030 [102408];
  
  pcStack_32088 = (char *)0x0;
  pcStack_32084 = (char *)0x0;
  pcStack_32080 = (char *)0x0;
  pcStack_3207c = (char *)0x0;
  pcStack_32078 = (char *)0x0;
  memset(acStack_32070,0,0x40);
  memset(acStack_32030,0,0x19000);
  memset(acStack_19030,0,0x19000);
  bVar1 = false;
  pcVar2 = (char *)httpd_get_parm(param_1,&DAT_0058811c);
  pcVar3 = (char *)httpd_get_parm(param_1,"name");
  __s1 = (char *)httpd_get_parm(param_1,&DAT_0057e6f4);
  iVar4 = httpd_get_parm(param_1,"type");
  pcVar5 = (char *)httpd_get_parm(param_1,"time");
  if (iVar4 == 0) {
    iVar4 = 0x18;
    acStack_32030[0] = '{';
    acStack_32030[1] = '\"';
    acStack_32030[2] = 'e';
    acStack_32030[3] = 'r';
    cStack_32018 = '\0';
    acStack_3202c[0] = 'r';
    acStack_3202c[1] = '\"';
    acStack_3202c[2] = ':';
    acStack_3202c[3] = '\"';
    acStack_32028[0] = 'n';
    acStack_32028[1] = 'o';
    acStack_32028[2] = 't';
    acStack_32028[3] = ' ';
    acStack_32024[0] = 't';
    acStack_32024[1] = 'y';
    acStack_32024[2] = 'p';
    acStack_32024[3] = 'e';
    acStack_32020[0] = ' ';
    acStack_32020[1] = 'p';
    acStack_32020[2] = 'a';
    acStack_32020[3] = 'r';
    acStack_3201c[0] = 'a';
    acStack_3201c[1] = 'm';
    acStack_3201c[2] = '\"';
    acStack_3201c[3] = '}';
    goto LAB_00474e34;
  }
  if ((__s1 == (char *)0x0) ||
     ((((iVar6 = strcmp(__s1,"add"), iVar6 != 0 && (iVar6 = strcmp(__s1,"mod"), iVar6 != 0)) &&
       (iVar6 = strcmp(__s1,"del"), iVar6 != 0)) && (iVar6 = strcmp(__s1,"def"), iVar6 != 0)))) {
    iVar4 = 0x11;
    acStack_32030[0] = '{';
    acStack_32030[1] = '\"';
    acStack_32030[2] = 'e';
    acStack_32030[3] = 'r';
    acStack_3202c[0] = 'r';
    acStack_3202c[1] = '\"';
    acStack_3202c[2] = ':';
    acStack_3202c[3] = '\"';
    acStack_32028[0] = 'n';
    acStack_32028[1] = 'o';
    acStack_32028[2] = 't';
    acStack_32028[3] = ' ';
    acStack_32024[0] = 'o';
    acStack_32024[1] = 'p';
    acStack_32024[2] = 't';
    acStack_32024[3] = '\"';
    acStack_32020[0] = '}';
    acStack_32020[1] = '\0';
    goto LAB_00474e34;
  }
  iVar6 = strcmp(__s1,"def");
  if (iVar6 == 0) {
    pcVar2 = (char *)httpd_get_parm(param_1,"act");
    pcVar3 = (char *)httpd_get_parm(param_1,"log");
    if ((pcVar2 == (char *)0x0) || (*pcVar2 == '\0')) {
      pcVar2 = "0";
    }
    pcStack_3207c = pcVar2;
    snprintf(acStack_32070,0x40,"hbmd_def_%s",iVar4);
    nvram_set(acStack_32070,pcStack_3207c);
    qq_val_edt(iVar4,&DAT_00580634,&pcStack_32088);
    if ((pcVar3 == (char *)0x0) || (*pcVar3 == '\0')) {
      pcVar3 = "0";
    }
    pcStack_32078 = pcVar3;
    snprintf(acStack_32070,0x40,"hbmd_log_%s",iVar4);
    nvram_set(acStack_32070,pcStack_32078);
    qq_val_edt(iVar4,"log",&pcStack_32088);
    jhl_parm_commit();
    goto LAB_00474d64;
  }
  memset(acStack_32070,0,0x40);
  snprintf(acStack_32070,0x40,"hbmd_all_%s",iVar4);
  if (pcVar3 == (char *)0x0) {
LAB_0047527c:
    iVar4 = 0x13;
    acStack_32030[0] = '{';
    acStack_32030[1] = '\"';
    acStack_32030[2] = 'e';
    acStack_32030[3] = 'r';
    acStack_32020[0] = 'm';
    acStack_32020[1] = '\"';
    acStack_32020[2] = '}';
    acStack_32020[3] = '\0';
    acStack_3202c[0] = 'r';
    acStack_3202c[1] = '\"';
    acStack_3202c[2] = ':';
    acStack_3202c[3] = '\"';
    acStack_32028[0] = 'n';
    acStack_32028[1] = 'o';
    acStack_32028[2] = 't';
    acStack_32028[3] = ' ';
    acStack_32024[0] = 'p';
    acStack_32024[1] = 'a';
    acStack_32024[2] = 'r';
    acStack_32024[3] = 'a';
LAB_00474e34:
    httpd_cgi_ret(param_1,acStack_32030,iVar4,4);
    return;
  }
  iVar6 = strcmp(__s1,"del");
  if ((iVar6 == 0) || (iVar6 = strcmp(__s1,"mod"), iVar6 == 0)) {
    jhl_parm_get(acStack_32070,acStack_32030,0x19000);
    iVar6 = nvparm_get_str(acStack_32030,0x3c,7,pcVar3,0x7c,0,&pcStack_32088);
    if (iVar6 == 0) goto LAB_00474f00;
    iVar6 = qq_val_edt(iVar4,&DAT_0057fda8,&pcStack_32088);
    if (iVar6 == 0) {
      jhl_parm_get(acStack_32070,acStack_32030,0x19000);
      iVar6 = nvparm_del_str(acStack_32030,0x3c,7,pcVar3,0x7c,0,acStack_19030);
      if (iVar6 != 0) {
        bVar1 = true;
      }
      goto LAB_00474f00;
    }
LAB_004752d0:
    iVar4 = sprintf(acStack_32030,"{\"err\":\"%s\"}",__s1);
    goto LAB_00474e34;
  }
LAB_00474f00:
  iVar6 = strcmp(__s1,"add");
  if ((iVar6 == 0) || (iVar7 = strcmp(__s1,"mod"), iVar7 == 0)) {
    if (pcVar2 == (char *)0x0) goto LAB_0047527c;
    if (iVar6 == 0) {
      jhl_parm_get(acStack_32070,acStack_19030,0x19000);
      iVar6 = nvparm_find_str(acStack_19030,0x3c,7,pcVar3,0x7c,0);
      if (iVar6 != 0) {
        pcVar2 = acStack_32030;
        puVar12 = &DAT_0058057c;
        do {
          uVar8 = *puVar12;
          uVar9 = puVar12[1];
          uVar10 = puVar12[2];
          uVar11 = puVar12[3];
          puVar12 = puVar12 + 4;
          *(undefined4 *)pcVar2 = uVar8;
          *(undefined4 *)(pcVar2 + 4) = uVar9;
          *(undefined4 *)(pcVar2 + 8) = uVar10;
          *(undefined4 *)(pcVar2 + 0xc) = uVar11;
          pcVar2 = pcVar2 + 0x10;
        } while (puVar12 != (undefined4 *)&DAT_0058059c);
        iVar4 = 0x21;
        pcVar2[0] = '}';
        pcVar2[1] = '\0';
        goto LAB_00474e34;
      }
    }
    if ((pcVar2 == (char *)0x0) || (*pcVar2 == '\0')) {
      pcVar2 = "1234";
    }
    if ((pcVar3 == (char *)0x0) || (*pcVar3 == '\0')) {
      pcVar3 = "defa";
    }
    if ((pcVar5 == (char *)0x0) || (*pcVar5 == '\0')) {
      pcVar5 = "OFF";
    }
    pcStack_32088 = pcVar3;
    pcStack_32084 = pcVar2;
    pcStack_32080 = pcVar5;
    iVar4 = qq_val_edt(iVar4,&DAT_0057fdc4,&pcStack_32088);
    if (iVar4 != 0) goto LAB_004752d0;
    sprintf(acStack_32030,"%s|%s|%s<",pcStack_32088,pcStack_32084,pcStack_32080);
    if (bVar1) {
      strcat(acStack_19030,acStack_32030);
      goto LAB_00475004;
    }
    jhl_parm_get(acStack_32070,acStack_19030,0x19000);
    strcmp(acStack_19030," ");
    strcat(acStack_19030,acStack_32030);
  }
  else {
LAB_00475004:
    if (!bVar1) goto LAB_00474d64;
  }
  jhl_parm_set(acStack_32070,acStack_19030);
  jhl_parm_commit();
LAB_00474d64:
  xwgl_bwr_data(param_1);
  return;
}

