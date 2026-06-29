/* 
 * Function: file_exten_asp 
 * Address: 0x473d78 
 * Callers:  
 * Callees: 0x40cca0(httpd_get_parm), 0x40f5f4(httpd_cgi_ret), 0x4734fc(file_exten_data) 
 */

void file_exten_asp(undefined4 param_1)

{
  bool bVar1;
  int iVar2;
  char *pcVar3;
  char *pcVar4;
  char *pcVar5;
  char *pcVar6;
  char *__s1;
  int iVar7;
  undefined4 uVar8;
  undefined4 uVar9;
  undefined4 uVar10;
  undefined4 uVar11;
  undefined4 *puVar12;
  int iStack_32050;
  char *pcStack_3204c;
  char *pcStack_32048;
  char *pcStack_32044;
  char *pcStack_32040;
  char *pcStack_3203c;
  char *pcStack_32038;
  char *pcStack_32034;
  char acStack_32030 [4];
  char acStack_3202c [4];
  char acStack_32028 [4];
  char acStack_32024 [4];
  char acStack_32020 [2];
  char cStack_3201e;
  char acStack_19030 [102404];
  char *local_2c;
  
  iVar2 = httpd_get_parm(param_1,"name");
  bVar1 = false;
  pcVar3 = (char *)httpd_get_parm(param_1,"en");
  pcVar4 = (char *)httpd_get_parm(param_1,"user_id");
  local_2c = (char *)httpd_get_parm(param_1,"time");
  pcVar5 = (char *)httpd_get_parm(param_1,&DAT_00589754);
  pcVar6 = (char *)httpd_get_parm(param_1,"log");
  __s1 = (char *)httpd_get_parm(param_1,&DAT_0057e6f4);
  if ((__s1 == (char *)0x0) ||
     ((((iVar7 = strcmp(__s1,"add"), iVar7 != 0 && (iVar7 = strcmp(__s1,"mod"), iVar7 != 0)) &&
       (iVar7 = strcmp(__s1,"del"), iVar7 != 0)) && (iVar7 = strcmp(__s1,"def"), iVar7 != 0)))) {
    iVar2 = 0x11;
    acStack_32030[0] = '{';
    acStack_32030[1] = '\"';
    acStack_32030[2] = 'e';
    acStack_32030[3] = 'r';
    acStack_32020[0] = '}';
    acStack_32020[1] = '\0';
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
    goto LAB_004741b4;
  }
  iVar7 = strcmp(__s1,"def");
  if (iVar7 == 0) {
    pcVar3 = (char *)httpd_get_parm(param_1,&DAT_00580634);
    pcStack_32034 = (char *)httpd_get_parm(param_1,"block");
    if ((pcVar3 == (char *)0x0) || (*pcVar3 == '\0')) {
      pcVar3 = "0";
    }
    if ((pcStack_32034 == (char *)0x0) || (*pcStack_32034 == '\0')) {
      pcStack_32034 = "1";
    }
    pcStack_32038 = pcVar3;
    set_file_exten_to_kernel(__s1,&iStack_32050);
    jhl_parm_set("file_exten_defact",pcStack_32038);
    jhl_parm_set("file_exten_block",pcStack_32034);
    jhl_parm_commit();
    goto LAB_004740e8;
  }
  if (iVar2 == 0) {
    iVar2 = 0x12;
    acStack_32030[0] = '{';
    acStack_32030[1] = '\"';
    acStack_32030[2] = 'e';
    acStack_32030[3] = 'r';
    cStack_3201e = '\0';
    acStack_3202c[0] = 'r';
    acStack_3202c[1] = '\"';
    acStack_3202c[2] = ':';
    acStack_3202c[3] = '\"';
    acStack_32028[0] = 'n';
    acStack_32028[1] = 'o';
    acStack_32028[2] = 't';
    acStack_32028[3] = ' ';
    acStack_32024[0] = 'n';
    acStack_32024[1] = 'a';
    acStack_32024[2] = 'm';
    acStack_32024[3] = 'e';
    acStack_32020[0] = '\"';
    acStack_32020[1] = '}';
    goto LAB_004741b4;
  }
  iStack_32050 = iVar2;
  iVar7 = strcmp(__s1,"del");
  if ((iVar7 == 0) || (iVar7 = strcmp(__s1,"mod"), iVar7 == 0)) {
    jhl_parm_get("file_exten_all2",acStack_32030,0x19000);
    iVar7 = nvparm_get_str(acStack_32030,0x3c,10,iVar2,0x7c,0,&iStack_32050);
    if (iVar7 != 0) {
      iVar7 = set_file_exten_to_kernel(&DAT_0057fda8,&iStack_32050);
      if (iVar7 != 0) {
        iVar2 = sprintf(acStack_32030,"{\"err\":\"%s\"}",__s1);
        goto LAB_004741b4;
      }
      jhl_parm_get("file_exten_all2",acStack_32030,0x19000);
      iVar2 = nvparm_del_str(acStack_32030,0x3c,10,iVar2,0x7c,0,acStack_19030);
      if (iVar2 != 0) {
        bVar1 = true;
      }
    }
  }
  iVar2 = strcmp(__s1,"add");
  if (iVar2 == 0) {
LAB_00474454:
    jhl_parm_get("file_exten_all2",acStack_19030,0x19000);
    iVar2 = nvparm_find_str(acStack_19030,0x3c,10,iStack_32050,0x7c,0);
    if (iVar2 != 0) {
      pcVar3 = acStack_32030;
      puVar12 = &DAT_0058057c;
      do {
        uVar8 = *puVar12;
        uVar9 = puVar12[1];
        uVar10 = puVar12[2];
        uVar11 = puVar12[3];
        puVar12 = puVar12 + 4;
        *(undefined4 *)pcVar3 = uVar8;
        *(undefined4 *)(pcVar3 + 4) = uVar9;
        *(undefined4 *)(pcVar3 + 8) = uVar10;
        *(undefined4 *)(pcVar3 + 0xc) = uVar11;
        pcVar3 = pcVar3 + 0x10;
      } while (puVar12 != (undefined4 *)&DAT_0058059c);
      iVar2 = 0x21;
      pcVar3[0] = '}';
      pcVar3[1] = '\0';
      goto LAB_004741b4;
    }
LAB_00473f60:
    if ((pcVar3 == (char *)0x0) || (*pcVar3 == '\0')) {
      pcVar3 = "1";
    }
    if ((pcVar4 == (char *)0x0) || (*pcVar4 == '\0')) {
      pcVar4 = "0";
    }
    if ((pcVar5 == (char *)0x0) || (*pcVar5 == '\0')) {
      pcVar5 = "";
    }
    if ((pcVar6 == (char *)0x0) || (*pcVar6 == '\0')) {
      pcVar6 = "0";
    }
    if ((local_2c == (char *)0x0) || (*local_2c == '\0')) {
      local_2c = "OFF";
    }
    pcStack_3203c = local_2c;
    pcStack_3204c = pcVar3;
    pcStack_32048 = pcVar4;
    pcStack_32044 = pcVar5;
    pcStack_32040 = pcVar6;
    iVar2 = set_file_exten_to_kernel(&DAT_0057fdc4,&iStack_32050);
    if (iVar2 != 0) {
      iVar2 = sprintf(acStack_32030,"{\"err\":\"%s\"}",__s1);
LAB_004741b4:
      httpd_cgi_ret(param_1,acStack_32030,iVar2,4);
      return;
    }
    sprintf(acStack_32030,"%s|%s|%s|%s|%s|%s<",iStack_32050,pcStack_3204c,pcStack_32048,
            pcStack_32044,pcStack_32040,pcStack_3203c);
    if (bVar1) {
      strcat(acStack_19030,acStack_32030);
      goto LAB_00474094;
    }
    jhl_parm_get("file_exten_all2",acStack_19030,0x19000);
    strcmp(acStack_19030," ");
    strcat(acStack_19030,acStack_32030);
  }
  else {
    iVar7 = strcmp(__s1,"mod");
    if (iVar7 == 0) {
      if (iVar2 == 0) goto LAB_00474454;
      goto LAB_00473f60;
    }
LAB_00474094:
    if (!bVar1) goto LAB_004740e8;
  }
  jhl_parm_set("file_exten_all2",acStack_19030);
  jhl_parm_commit();
LAB_004740e8:
  file_exten_data(param_1);
  return;
}

