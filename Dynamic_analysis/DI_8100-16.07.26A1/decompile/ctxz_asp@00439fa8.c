/* 
 * Function: ctxz_asp 
 * Address: 0x439fa8 
 * Callers:  
 * Callees: 0x40cca0(httpd_get_parm), 0x40f5f4(httpd_cgi_ret), 0x439e04(ctxz_data) 
 */

void ctxz_asp(undefined4 param_1)

{
  bool bVar1;
  int iVar2;
  char *pcVar3;
  undefined **ppuVar4;
  char *pcVar5;
  char *pcVar6;
  char *pcVar7;
  char *pcVar8;
  int iVar9;
  char *__src;
  undefined4 uVar10;
  char acStack_32720 [16];
  char acStack_32710 [2];
  char cStack_3270e;
  char acStack_19720 [102432];
  char *local_700;
  undefined4 local_6fc;
  undefined4 local_6f8;
  char *local_6f4;
  undefined4 local_6f0;
  undefined4 local_6ec;
  char *local_6e8;
  undefined4 local_6e4;
  undefined4 local_6e0;
  char *local_6dc;
  undefined4 local_6d8;
  undefined4 local_6d4;
  char *local_6d0;
  undefined4 local_6cc;
  undefined4 local_6c8;
  char acStack_6b8 [256];
  char acStack_5b8 [256];
  undefined *local_4b8;
  char *local_4b4;
  char *local_4b0;
  char *local_4ac;
  undefined4 local_4a8;
  undefined4 local_4a4;
  char *local_4a0;
  undefined4 local_49c;
  undefined4 local_498;
  char *local_494;
  undefined4 local_490;
  undefined4 local_48c;
  char *local_488;
  undefined4 local_484;
  undefined4 local_480;
  char *local_47c;
  undefined4 local_478;
  undefined4 local_474;
  undefined4 local_470;
  char *local_468;
  int local_464;
  undefined4 local_460;
  undefined1 auStack_458 [1024];
  char *local_58;
  int local_54;
  char *local_50;
  undefined **local_4c;
  char *local_48;
  char *local_44;
  char *local_40;
  undefined1 *local_3c;
  undefined4 local_38;
  int local_30;
  
  iVar2 = httpd_get_parm(param_1,"name");
  local_30 = 0;
  pcVar3 = (char *)httpd_get_parm(param_1,"en");
  ppuVar4 = (undefined **)httpd_get_parm(param_1,"user_id");
  pcVar5 = (char *)httpd_get_parm(param_1,"proto");
  pcVar6 = (char *)httpd_get_parm(param_1,"num");
  pcVar7 = (char *)httpd_get_parm(param_1,"time");
  pcVar8 = (char *)httpd_get_parm(param_1,&DAT_0057e6f4);
  if ((pcVar8 == (char *)0x0) ||
     ((((iVar9 = strcmp(pcVar8,"def"), iVar9 != 0 && (iVar9 = strcmp(pcVar8,"add"), iVar9 != 0)) &&
       (iVar9 = strcmp(pcVar8,"mod"), iVar9 != 0)) && (iVar9 = strcmp(pcVar8,"del"), iVar9 != 0))))
  {
    uVar10 = 0x11;
    acStack_32710[0] = '}';
    acStack_32710[1] = '\0';
    acStack_32720[0xc] = 'o';
    acStack_32720[0xd] = 'p';
    acStack_32720[0xe] = 't';
    acStack_32720[0xf] = '\"';
LAB_0043a49c:
    builtin_strncpy(acStack_32720,"{\"err\":\"not ",0xc);
    httpd_cgi_ret(param_1,acStack_32720,uVar10,4);
    return;
  }
  iVar9 = strcmp(pcVar8,"def");
  if (iVar9 == 0) {
    memset(acStack_6b8,0,0x100);
    bVar1 = false;
    memset(acStack_5b8,0,0x100);
    pcVar5 = (char *)httpd_get_parm(param_1,&DAT_00580634);
    pcVar6 = (char *)httpd_get_parm(param_1,&DAT_00583730);
    pcVar7 = (char *)httpd_get_parm(param_1,"defUdp");
    pcVar8 = (char *)httpd_get_parm(param_1,"defIcmp");
    pcVar3 = (char *)httpd_get_parm(param_1,"defOther");
    __src = (char *)jhl_nv_get_def("hixz3");
    strncpy(acStack_6b8,__src,0x100);
    split_string(acStack_6b8,0x3c,&local_700,0xf);
    if ((pcVar5 != (char *)0x0) && (iVar2 = strcmp(local_700,pcVar5), iVar2 != 0)) {
      bVar1 = true;
      local_700 = pcVar5;
    }
    if ((pcVar6 != (char *)0x0) && (iVar2 = strcmp(local_6f4,pcVar6), iVar2 != 0)) {
      bVar1 = true;
      local_6f4 = pcVar6;
    }
    if ((pcVar7 != (char *)0x0) && (iVar2 = strcmp(local_6e8,pcVar7), iVar2 != 0)) {
      bVar1 = true;
      local_6e8 = pcVar7;
    }
    if ((pcVar8 != (char *)0x0) && (iVar2 = strcmp(local_6dc,pcVar8), iVar2 != 0)) {
      bVar1 = true;
      local_6dc = pcVar8;
    }
    if (((pcVar3 != (char *)0x0) && (iVar2 = strcmp(local_6d0,pcVar3), iVar2 != 0)) ||
       (pcVar3 = local_6e8, bVar1)) {
      local_6e8 = pcVar3;
      sprintf(acStack_5b8,"%s<%s<%s<%s<%s<%s<%s<%s<%s<%s<%s<%s<%s<%s<%s",local_700,local_6fc,
              local_6f8,local_6f4,local_6f0,local_6ec,local_6e8,local_6e4,local_6e0,local_6dc,
              local_6d8,local_6d4,local_6d0,local_6cc,local_6c8);
      nvram_set("hixz3",acStack_5b8);
      local_4b8 = &DAT_00487798;
      local_4b4 = "ctrule";
      local_4b0 = "defset";
      local_4ac = local_700;
      local_4a8 = local_6fc;
      local_4a4 = local_6f8;
      local_4a0 = local_6f4;
      local_49c = local_6f0;
      local_498 = local_6ec;
      local_494 = local_6e8;
      local_490 = local_6e4;
      local_48c = local_6e0;
      local_488 = local_6dc;
      local_484 = local_6d8;
      local_480 = local_6d4;
      local_474 = local_6c8;
      local_47c = local_6d0;
      local_478 = local_6cc;
      local_470 = 0;
      _eval(&local_4b8,0,0,0);
      jhl_parm_commit();
    }
    goto LAB_0043a3cc;
  }
  if (iVar2 == 0) {
    uVar10 = 0x12;
    cStack_3270e = '\0';
    acStack_32720[0xc] = 'n';
    acStack_32720[0xd] = 'a';
    acStack_32720[0xe] = 'm';
    acStack_32720[0xf] = 'e';
    acStack_32710[0] = '\"';
    acStack_32710[1] = '}';
    goto LAB_0043a49c;
  }
  iVar9 = strcmp(pcVar8,"del");
  if ((iVar9 == 0) || (iVar9 = strcmp(pcVar8,"mod"), iVar9 == 0)) {
    local_468 = "hictxz_del.sh";
    local_460 = 0;
    local_464 = iVar2;
    _eval(&local_468,0,0,0);
    jhl_parm_get("hixz_ct",acStack_32720,0x19000);
    iVar9 = nvparm_del_str(acStack_32720,0x3c,8,iVar2,0x7c,0,acStack_19720);
    if (iVar9 != 0) {
      local_30 = 1;
    }
  }
  iVar9 = strcmp(pcVar8,"add");
  if ((iVar9 == 0) || (iVar9 = strcmp(pcVar8,"mod"), iVar9 == 0)) {
    memset(auStack_458,0,0x400);
    if ((pcVar3 == (char *)0x0) || (*pcVar3 == '\0')) {
      pcVar3 = "1";
    }
    if ((ppuVar4 == (undefined **)0x0) || (*(char *)ppuVar4 == '\0')) {
      ppuVar4 = &PTR_DAT_0058371c;
    }
    if ((pcVar5 == (char *)0x0) || (*pcVar5 == '\0')) {
      pcVar5 = "all";
    }
    if ((pcVar6 == (char *)0x0) || (*pcVar6 == '\0')) {
      pcVar6 = "2000";
    }
    if ((pcVar7 == (char *)0x0) || (*pcVar7 == '\0')) {
      pcVar7 = "OFF";
    }
    local_3c = auStack_458;
    local_58 = "hictxz_add.sh";
    local_38 = 0;
    local_54 = iVar2;
    local_50 = pcVar3;
    local_4c = ppuVar4;
    local_48 = pcVar5;
    local_44 = pcVar6;
    local_40 = pcVar7;
    _eval(&local_58,0,0,0);
    sprintf(acStack_32720,"%s|%s|%s|%s|%s|%s<",iVar2,pcVar3,ppuVar4,pcVar5,pcVar6,pcVar7);
    if (local_30 != 0) {
      strcat(acStack_19720,acStack_32720);
      goto LAB_0043a36c;
    }
    jhl_parm_get("hixz_ct",acStack_19720);
    strcmp(acStack_19720," ");
    strcat(acStack_19720,acStack_32720);
  }
  else {
LAB_0043a36c:
    if (local_30 == 0) goto LAB_0043a3cc;
  }
  jhl_parm_set("hixz_ct",acStack_19720);
  jhl_parm_commit();
LAB_0043a3cc:
  ctxz_data(param_1);
  return;
}

