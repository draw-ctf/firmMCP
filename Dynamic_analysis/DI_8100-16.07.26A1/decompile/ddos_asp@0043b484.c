/* 
 * Function: ddos_asp 
 * Address: 0x43b484 
 * Callers:  
 * Callees: 0x40cca0(httpd_get_parm), 0x40f5f4(httpd_cgi_ret), 0x43b274(ddos_data) 
 */

void ddos_asp(undefined4 param_1)

{
  int iVar1;
  char *pcVar2;
  undefined **ppuVar3;
  char *pcVar4;
  char *pcVar5;
  char *pcVar6;
  char *pcVar7;
  int iVar8;
  char *__s2;
  char *__src;
  undefined4 uVar9;
  char acStack_32780 [16];
  char acStack_32770 [2];
  char cStack_3276e;
  char acStack_19780 [102440];
  undefined4 local_758;
  char *local_754;
  char *local_750;
  undefined4 local_74c;
  char *local_748;
  char *local_744;
  undefined4 local_740;
  char *local_73c;
  char *local_738;
  undefined4 local_734;
  char *local_730;
  char *local_72c;
  undefined4 local_728;
  char *local_724;
  char *local_720;
  char acStack_710 [256];
  char acStack_610 [256];
  undefined *local_510;
  char *local_50c;
  char *local_508;
  undefined4 local_504;
  char *local_500;
  char *local_4fc;
  undefined4 local_4f8;
  char *local_4f4;
  char *local_4f0;
  undefined4 local_4ec;
  char *local_4e8;
  char *local_4e4;
  undefined4 local_4e0;
  char *local_4dc;
  char *local_4d8;
  undefined4 local_4d4;
  char *local_4d0;
  char *local_4cc;
  undefined4 local_4c8;
  undefined *local_4c0;
  undefined *local_4bc;
  char *local_4b8;
  char *local_4b4;
  undefined4 local_4b0;
  undefined *local_4a8;
  undefined *local_4a4;
  char *local_4a0;
  char *local_49c;
  int local_498;
  int local_494;
  undefined4 local_490;
  char *local_488;
  int local_484;
  undefined4 local_480;
  undefined1 auStack_478 [1024];
  char *local_78;
  int local_74;
  char *local_70;
  undefined **local_6c;
  char *local_68;
  char *local_64;
  char *local_60;
  char *local_5c;
  undefined1 *local_58;
  undefined4 local_54;
  int local_50;
  char *local_4c;
  char *local_48;
  char *local_44;
  char *local_40;
  char *local_3c;
  char *local_38;
  int local_34;
  int local_30;
  int local_2c;
  
  iVar1 = httpd_get_parm(param_1,"name");
  local_50 = 0;
  pcVar2 = (char *)httpd_get_parm(param_1,"en");
  ppuVar3 = (undefined **)httpd_get_parm(param_1,"user_id");
  pcVar4 = (char *)httpd_get_parm(param_1,"proto");
  pcVar5 = (char *)httpd_get_parm(param_1,"num");
  pcVar6 = (char *)httpd_get_parm(param_1,"interval");
  local_4c = (char *)httpd_get_parm(param_1,"time");
  pcVar7 = (char *)httpd_get_parm(param_1,&DAT_0057e6f4);
  if ((pcVar7 == (char *)0x0) ||
     ((((iVar8 = strcmp(pcVar7,"def"), iVar8 != 0 && (iVar8 = strcmp(pcVar7,"add"), iVar8 != 0)) &&
       (iVar8 = strcmp(pcVar7,"mod"), iVar8 != 0)) && (iVar8 = strcmp(pcVar7,"del"), iVar8 != 0))))
  {
    uVar9 = 0x11;
    acStack_32770[0] = '}';
    acStack_32770[1] = '\0';
    acStack_32780[0xc] = 'o';
    acStack_32780[0xd] = 'p';
    acStack_32780[0xe] = 't';
    acStack_32780[0xf] = '\"';
LAB_0043b9a0:
    builtin_strncpy(acStack_32780,"{\"err\":\"not ",0xc);
    httpd_cgi_ret(param_1,acStack_32780,uVar9,4);
    return;
  }
  iVar8 = strcmp(pcVar7,"def");
  if (iVar8 == 0) {
    pcVar2 = (char *)httpd_get_parm(param_1,"def_max");
    pcVar4 = (char *)httpd_get_parm(param_1,"def_time");
    pcVar5 = (char *)httpd_get_parm(param_1,"def_tcp_max");
    pcVar6 = (char *)httpd_get_parm(param_1,"def_tcp_time");
    pcVar7 = (char *)httpd_get_parm(param_1,"def_udp_max");
    local_2c = 0;
    __s2 = (char *)httpd_get_parm(param_1,"def_udp_time");
    local_48 = (char *)httpd_get_parm(param_1,"def_icmp_max");
    local_44 = (char *)httpd_get_parm(param_1,"def_icmp_time");
    local_40 = (char *)httpd_get_parm(param_1,"def_other_max");
    local_3c = (char *)httpd_get_parm(param_1,"def_other_time");
    local_38 = (char *)httpd_get_parm(param_1,"maclist");
    local_34 = httpd_get_parm(param_1,"reconn_en");
    local_30 = httpd_get_parm(param_1,"reconn_limit");
    memset(acStack_710,0,0x100);
    memset(acStack_610,0,0x100);
    __src = (char *)jhl_nv_get_def("hixz3");
    strncpy(acStack_710,__src,0x100);
    split_string(acStack_710,0x3c,&local_758,0xf);
    if ((pcVar2 != (char *)0x0) && (iVar1 = strcmp(local_754,pcVar2), iVar1 != 0)) {
      local_2c = 1;
      local_754 = pcVar2;
    }
    if ((pcVar4 != (char *)0x0) && (iVar1 = strcmp(local_750,pcVar4), iVar1 != 0)) {
      local_2c = 1;
      local_750 = pcVar4;
    }
    if ((pcVar5 != (char *)0x0) && (iVar1 = strcmp(local_748,pcVar5), iVar1 != 0)) {
      local_2c = 1;
      local_748 = pcVar5;
    }
    if ((pcVar6 != (char *)0x0) && (iVar1 = strcmp(local_744,pcVar6), iVar1 != 0)) {
      local_2c = 1;
      local_744 = pcVar6;
    }
    if ((pcVar7 != (char *)0x0) && (iVar1 = strcmp(local_73c,pcVar7), iVar1 != 0)) {
      local_2c = 1;
      local_73c = pcVar7;
    }
    if ((__s2 != (char *)0x0) && (iVar1 = strcmp(local_738,__s2), iVar1 != 0)) {
      local_2c = 1;
      local_738 = __s2;
    }
    if ((local_48 != (char *)0x0) && (iVar1 = strcmp(local_730,local_48), iVar1 != 0)) {
      local_730 = local_48;
      local_2c = 1;
    }
    if ((local_44 != (char *)0x0) && (iVar1 = strcmp(local_72c,local_44), iVar1 != 0)) {
      local_72c = local_44;
      local_2c = 1;
    }
    if ((local_40 != (char *)0x0) && (iVar1 = strcmp(local_724,local_40), iVar1 != 0)) {
      local_724 = local_40;
      local_2c = 1;
    }
    if ((local_3c == (char *)0x0) || (iVar1 = strcmp(local_720,local_3c), iVar1 == 0)) {
      if (local_2c != 0) goto LAB_0043bf80;
    }
    else {
      local_2c = 1;
      local_720 = local_3c;
LAB_0043bf80:
      sprintf(acStack_610,"%s<%s<%s<%s<%s<%s<%s<%s<%s<%s<%s<%s<%s<%s<%s",local_758,local_754,
              local_750,local_74c,local_748,local_744,local_740,local_73c,local_738,local_734,
              local_730,local_72c,local_728,local_724,local_720);
      nvram_set("hixz3",acStack_610);
      local_510 = &DAT_00487798;
      local_50c = "ctrule";
      local_508 = "defset";
      local_504 = local_758;
      local_500 = local_754;
      local_4fc = local_750;
      local_4f8 = local_74c;
      local_4f4 = local_748;
      local_4f0 = local_744;
      local_4ec = local_740;
      local_4e8 = local_73c;
      local_4e4 = local_738;
      local_4e0 = local_734;
      local_4dc = local_730;
      local_4d8 = local_72c;
      local_4d4 = local_728;
      local_4d0 = local_724;
      local_4cc = local_720;
      local_4c8 = 0;
      _eval(&local_510,0,0,0);
    }
    if ((local_38 != (char *)0x0) &&
       ((pcVar2 = (char *)nvram_get("ddos_maclist"), pcVar2 == (char *)0x0 ||
        (iVar1 = strcmp(pcVar2,local_38), iVar1 != 0)))) {
      nvram_set("ddos_maclist",local_38);
      local_4bc = &DAT_00583a90;
      local_4c0 = &DAT_00487798;
      local_4b8 = "mac_set";
      local_4b4 = local_38;
      local_4b0 = 0;
      _eval(&local_4c0,0,0,0);
      local_2c = 1;
    }
    iVar1 = 0x30000;
    if ((local_34 == 0) || (iVar1 = local_34, local_30 == 0)) {
      if (local_2c != 0) {
        jhl_parm_commit(local_2c,iVar1);
      }
      goto LAB_0043b8d0;
    }
    nvram_set("ddos_wan_reconn_en");
    nvram_set("ddos_wan_reconn_limit",local_30);
    local_4a4 = &DAT_00583a90;
    local_4a8 = &DAT_00487798;
    local_49c = "set";
    local_4a0 = "wan_attack";
    local_498 = local_34;
    local_494 = local_30;
    local_490 = 0;
    _eval(&local_4a8,0,0,0);
  }
  else {
    if (iVar1 == 0) {
      uVar9 = 0x12;
      cStack_3276e = '\0';
      acStack_32780[0xc] = 'n';
      acStack_32780[0xd] = 'a';
      acStack_32780[0xe] = 'm';
      acStack_32780[0xf] = 'e';
      acStack_32770[0] = '\"';
      acStack_32770[1] = '}';
      goto LAB_0043b9a0;
    }
    iVar8 = strcmp(pcVar7,"del");
    if ((iVar8 == 0) || (iVar8 = strcmp(pcVar7,"mod"), iVar8 == 0)) {
      local_488 = "hixzddos_del.sh";
      local_480 = 0;
      local_484 = iVar1;
      _eval(&local_488,0,0,0);
      jhl_parm_get("hixz_ddos",acStack_32780,0x19000);
      iVar8 = nvparm_del_str(acStack_32780,0x3c,10,iVar1,0x7c,0,acStack_19780);
      if (iVar8 != 0) {
        local_50 = 1;
      }
    }
    iVar8 = strcmp(pcVar7,"add");
    if ((iVar8 == 0) || (iVar8 = strcmp(pcVar7,"mod"), iVar8 == 0)) {
      memset(auStack_478,0,0x400);
      if ((pcVar2 == (char *)0x0) || (*pcVar2 == '\0')) {
        pcVar2 = "1";
      }
      if ((ppuVar3 == (undefined **)0x0) || (*(char *)ppuVar3 == '\0')) {
        ppuVar3 = &PTR_DAT_0058371c;
      }
      if ((pcVar4 == (char *)0x0) || (*pcVar4 == '\0')) {
        pcVar4 = "all";
      }
      if ((pcVar5 == (char *)0x0) || (*pcVar5 == '\0')) {
        pcVar5 = "50";
      }
      if ((pcVar6 == (char *)0x0) || (*pcVar6 == '\0')) {
        pcVar6 = "1";
      }
      if ((local_4c == (char *)0x0) || (*local_4c == '\0')) {
        local_4c = "OFF";
      }
      pcVar7 = local_4c;
      local_58 = auStack_478;
      local_78 = "hixzddos_add.sh";
      local_5c = local_4c;
      local_54 = 0;
      local_74 = iVar1;
      local_70 = pcVar2;
      local_6c = ppuVar3;
      local_68 = pcVar4;
      local_64 = pcVar5;
      local_60 = pcVar6;
      _eval(&local_78,0,0,0);
      sprintf(acStack_32780,"%s|%s|%s|%s|%s|%s|%s<",iVar1,pcVar2,ppuVar3,pcVar4,pcVar5,pcVar6,pcVar7
             );
      if (local_50 != 0) {
        strcat(acStack_19780,acStack_32780);
        goto LAB_0043b880;
      }
      jhl_parm_get("hixz_ddos",acStack_19780);
      strcmp(acStack_19780," ");
      strcat(acStack_19780,acStack_32780);
    }
    else {
LAB_0043b880:
      if (local_50 == 0) goto LAB_0043b8d0;
    }
    jhl_parm_set("hixz_ddos",acStack_19780);
  }
  jhl_parm_commit();
LAB_0043b8d0:
  ddos_data(param_1);
  return;
}

