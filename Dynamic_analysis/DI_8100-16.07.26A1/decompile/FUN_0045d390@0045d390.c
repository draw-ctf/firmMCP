/* 
 * Function: FUN_0045d390 
 * Address: 0x45d390 
 * Callers:  
 * Callees: 0x40cca0(httpd_get_parm), 0x40f5f4(httpd_cgi_ret), 0x413330(mem_malloc), 0x4135d0(mem_free), 0x45cf7c(dns_acc_get), 0x45d0cc(dns_acc_data) 
 */

void FUN_0045d390(undefined4 param_1)

{
  int iVar1;
  int iVar2;
  char *pcVar3;
  char *pcVar4;
  int iVar5;
  int *piVar6;
  in_addr __in;
  char local_268 [4];
  char local_264 [4];
  char local_260 [4];
  char local_25c [4];
  char local_258 [4];
  uint local_254;
  char local_250;
  char local_1e8 [104];
  undefined1 auStack_180 [104];
  undefined4 local_118;
  undefined4 local_114;
  undefined4 local_110;
  undefined4 local_10c;
  undefined4 local_108;
  undefined4 local_100;
  undefined4 local_fc;
  undefined4 local_f8;
  undefined4 local_f4;
  undefined4 local_f0;
  char acStack_e8 [128];
  undefined *local_68;
  undefined *local_64;
  char *local_60;
  undefined4 local_5c;
  int local_58;
  undefined4 local_54;
  char *local_50;
  undefined4 local_4c;
  undefined *local_48;
  undefined *local_44;
  char *local_40;
  undefined4 local_3c;
  int local_38;
  undefined4 local_34;
  char *local_30;
  undefined4 local_2c;
  
  iVar1 = httpd_get_parm(param_1,"name");
  iVar2 = httpd_get_parm(param_1,&DAT_00580634);
  pcVar3 = (char *)httpd_get_parm(param_1,&DAT_0057e6f4);
  pcVar4 = (char *)mem_malloc(0x19000);
  if (pcVar4 == (char *)0x0) {
    iVar1 = 0x16;
    local_268[0] = '{';
    local_268[1] = '\"';
    local_268[2] = 'e';
    local_268[3] = 'r';
    local_264[0] = 'r';
    local_264[1] = '\"';
    local_264[2] = ':';
    local_264[3] = '\"';
    local_260[0] = 'm';
    local_260[1] = 'a';
    local_260[2] = 'l';
    local_260[3] = 'l';
    local_25c[0] = 'o';
    local_25c[1] = 'c';
    local_25c[2] = ' ';
    local_25c[3] = 'f';
    local_258[0] = 'a';
    local_258[1] = 'i';
    local_258[2] = 'l';
    local_258[3] = 'e';
    local_254 = CONCAT13(local_254._3_1_,0x7d22);
    goto LAB_0045d6e4;
  }
  if ((pcVar3 == (char *)0x0) ||
     (((iVar5 = strcmp(pcVar3,"add"), iVar5 != 0 && (iVar5 = strcmp(pcVar3,"del"), iVar5 != 0)) &&
      (iVar5 = strcmp(pcVar3,"def"), iVar5 != 0)))) {
    iVar1 = 0x11;
    local_268[0] = '{';
    local_268[1] = '\"';
    local_268[2] = 'e';
    local_268[3] = 'r';
    local_264[0] = 'r';
    local_264[1] = '\"';
    local_264[2] = ':';
    local_264[3] = '\"';
    local_260[0] = 'n';
    local_260[1] = 'o';
    local_260[2] = 't';
    local_260[3] = ' ';
    local_25c[0] = 'o';
    local_25c[1] = 'p';
    local_25c[2] = 't';
    local_25c[3] = '\"';
    local_258[0] = '}';
    local_258[1] = '\0';
  }
  else {
    iVar5 = strcmp(pcVar3,"def");
    if (iVar5 == 0) {
      local_118 = 0;
      local_114 = 0;
      local_110 = 0;
      local_10c = 0;
      local_108 = 0;
      local_100 = 0;
      local_fc = 0;
      local_f8 = 0;
      local_f4 = 0;
      local_f0 = 0;
      if (iVar2 != 0) {
        jhl_parm_get("dnsEn",local_1e8,100);
        jhl_parm_get("lan_ifname",auStack_180,100);
        iVar1 = strcmp(local_1e8,"1");
        if ((iVar1 != 0) && (iVar1 = strcmp(local_1e8,"0"), iVar1 != 0)) {
          local_1e8[0] = '1';
          local_1e8[1] = '\0';
        }
        piVar6 = (int *)get_dns();
        iVar1 = *piVar6;
        if (iVar1 < 1) {
          local_110 = 0x39362e;
          local_118 = 0x312e3136;
          local_114 = 0x322e3933;
          local_100 = local_118;
          local_fc = local_114;
          local_f8 = local_110;
        }
        else {
          if (iVar1 == 1) {
            pcVar3 = inet_ntoa((in_addr)piVar6[1]);
            strcpy((char *)&local_118,pcVar3);
            __in.s_addr = piVar6[1];
          }
          else {
            if (iVar1 < 2) goto LAB_0045d530;
            pcVar3 = inet_ntoa((in_addr)piVar6[1]);
            strcpy((char *)&local_118,pcVar3);
            __in.s_addr = piVar6[2];
          }
          pcVar3 = inet_ntoa(__in);
          strcpy((char *)&local_100,pcVar3);
        }
LAB_0045d530:
        sprintf(acStack_e8,"%s,%s",&local_118,&local_100);
        local_48 = &DAT_00487798;
        local_44 = &DAT_0057f798;
        local_40 = "set";
        local_3c = jhl_nv_get_def("dnsEn");
        local_38 = iVar2;
        local_54 = jhl_nv_get_def("dnsMaxtm");
        local_68 = local_48;
        local_64 = local_44;
        local_60 = local_40;
        local_58 = local_38;
        local_5c = local_3c;
        local_2c = 0;
        local_4c = 0;
        local_50 = acStack_e8;
        local_34 = local_54;
        local_30 = acStack_e8;
        _eval(&local_68,0,0,0);
        jhl_parm_set("dnsDef",iVar2);
        jhl_parm_commit();
LAB_0045d630:
        dns_acc_data(param_1);
        return;
      }
      iVar1 = 0x14;
      local_268[0] = '{';
      local_268[1] = '\"';
      local_268[2] = 'e';
      local_268[3] = 'r';
      local_264[0] = 'r';
      local_264[1] = '\"';
      local_264[2] = ':';
      local_264[3] = '\"';
      local_260[0] = 'd';
      local_260[1] = 'e';
      local_260[2] = 'f';
      local_260[3] = ' ';
      local_25c[0] = 'e';
      local_25c[1] = 'r';
      local_25c[2] = 'r';
      local_25c[3] = 'o';
      local_258[0] = 'r';
      local_258[1] = '!';
      local_258[2] = '\"';
      local_258[3] = '}';
      local_254 = local_254 & 0xffffff00;
    }
    else if (iVar1 == 0) {
      iVar1 = 0x15;
      local_268[0] = '{';
      local_268[1] = '\"';
      local_268[2] = 'e';
      local_268[3] = 'r';
      local_264[0] = 'r';
      local_264[1] = '\"';
      local_264[2] = ':';
      local_264[3] = '\"';
      local_260[0] = 'n';
      local_260[1] = 'a';
      local_260[2] = 'm';
      local_260[3] = 'e';
      local_25c[0] = ' ';
      local_25c[1] = 'e';
      local_25c[2] = 'r';
      local_25c[3] = 'r';
      local_258[0] = 'o';
      local_258[1] = 'r';
      local_258[2] = '!';
      local_258[3] = '\"';
      local_254 = CONCAT22(local_254._2_2_,0x7d);
    }
    else {
      iVar2 = strcmp(pcVar3,"del");
      if (iVar2 != 0) {
LAB_0045d750:
        iVar2 = strcmp(pcVar3,"add");
        if (iVar2 == 0) {
          iVar2 = dns_acc_add(iVar1);
          if (iVar2 == -1) goto LAB_0045d9bc;
          if (iVar2 != 0) goto LAB_0045d818;
        }
        iVar1 = dns_acc_get(pcVar4,0x19000);
        pcVar3 = pcVar4;
        if (iVar1 == 0) {
          pcVar3 = "";
        }
        jhl_parm_set("dnsAcc",pcVar3);
        jhl_parm_commit();
        if (pcVar4 != (char *)0x0) {
          mem_free(pcVar4);
        }
        goto LAB_0045d630;
      }
      iVar2 = dns_acc_del(iVar1);
      if (iVar2 == -1) {
LAB_0045d9bc:
        iVar1 = 0x18;
        local_268[0] = '{';
        local_268[1] = '\"';
        local_268[2] = 'e';
        local_268[3] = 'r';
        local_250 = '\0';
        local_264[0] = 'r';
        local_264[1] = '\"';
        local_264[2] = ':';
        local_264[3] = '\"';
        local_260[0] = 's';
        local_260[1] = 'e';
        local_260[2] = 't';
        local_260[3] = '_';
        local_25c[0] = 'o';
        local_25c[1] = 'p';
        local_25c[2] = 't';
        local_25c[3] = ' ';
        local_258[0] = 'f';
        local_258[1] = 'a';
        local_258[2] = 'l';
        local_258[3] = 's';
        local_254._0_1_ = 'e';
        local_254._1_1_ = '!';
        local_254._2_1_ = '\"';
        local_254._3_1_ = '}';
      }
      else {
        if (iVar2 == 0) goto LAB_0045d750;
LAB_0045d818:
        if ((0x37 < iVar2 - 1U) ||
           (pcVar3 = *(char **)(jhlret_err_str + iVar2 * 4), pcVar3 == (char *)0x0)) {
          pcVar3 = "not find err!";
        }
        iVar1 = sprintf(local_268,"{\"err\":\"%s\"}",pcVar3);
      }
    }
  }
  if (pcVar4 != (char *)0x0) {
    mem_free(pcVar4);
  }
LAB_0045d6e4:
  httpd_cgi_ret(param_1,local_268,iVar1,4);
  return;
}

