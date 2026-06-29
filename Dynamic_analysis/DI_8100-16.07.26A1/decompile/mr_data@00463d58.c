/* 
 * Function: mr_data 
 * Address: 0x463d58 
 * Callers:  
 * Callees: 0x40f5f4(httpd_cgi_ret), 0x413330(mem_malloc) 
 */

void mr_data(undefined4 param_1)

{
  char *__s;
  int iVar1;
  int iVar2;
  undefined4 uVar3;
  char *pcVar4;
  char *__s1;
  int iVar5;
  int iVar6;
  int iVar7;
  int iVar8;
  char local_270 [2];
  char local_26e;
  char acStack_268 [512];
  char *local_68;
  char *local_64;
  char *local_60;
  char *local_5c;
  char *local_58;
  undefined *local_54;
  char *local_50;
  char *local_4c;
  char *local_48;
  char *local_44;
  char *local_40;
  char *local_3c;
  char *local_38;
  
  __s = (char *)mem_malloc(0x100000);
  if (__s == (char *)0x0) {
    local_270[0] = '{';
    local_270[1] = '}';
    local_26e = '\0';
    httpd_cgi_ret(param_1,local_270,2,4);
    return;
  }
  iVar8 = 0;
  iVar1 = sq_file_get_max_wan();
  iVar2 = sprintf(__s,"{\"pppoe_br\":\"%d\",\"wans\":[",0);
  if (0 < iVar1) {
    do {
      while( true ) {
        uVar3 = jhl_nvget("wan_ifname",iVar8);
        pcVar4 = (char *)nvram_get(uVar3);
        if (pcVar4 == (char *)0x0) {
          pcVar4 = "";
        }
        if (*pcVar4 == '\0') goto LAB_00464040;
        uVar3 = jhl_nvget("wan_down",iVar8);
        __s1 = (char *)nvram_get(uVar3);
        if (((__s1 == (char *)0x0) || (iVar5 = strcmp(__s1,PTR_s_1_005cfad0), iVar5 != 0)) &&
           (iVar5 = jhl_iface_link_up_check(pcVar4,iVar8), iVar5 == 0)) break;
        iVar8 = iVar8 + 1;
        if (iVar1 <= iVar8) goto LAB_00464040;
      }
      iVar5 = sprintf(__s + iVar2,"{\"iface\":%d,\"wan_ifname\":\"%s\",",iVar8,pcVar4);
      iVar6 = jhl_get_wan_proto(iVar8);
      uVar3 = jhl_nvget("mr_parm",iVar8);
      pcVar4 = (char *)nvram_get(uVar3);
      if ((pcVar4 == (char *)0x0) || (*pcVar4 == '\0')) {
        pcVar4 = " ";
      }
      strncpy(acStack_268,pcVar4,0x200);
      iVar7 = split_string(acStack_268,0x3c,&local_68,0xe);
      if (iVar7 < 0xb) {
        local_68 = "1";
        local_64 = "10000";
        local_60 = local_68;
        if (iVar6 - 10U < 2) {
          local_60 = "0";
        }
        local_3c = "1";
        local_5c = "10";
        local_54 = &DAT_00584384;
        local_58 = "5";
        local_44 = "www.baidu.com";
        local_40 = "";
        local_50 = local_5c;
        local_4c = local_3c;
        local_48 = local_3c;
LAB_00463fe0:
        local_38 = "0";
      }
      else if ((iVar7 < 0xc) || (iVar7 < 0xd)) {
        local_3c = "0";
        goto LAB_00463fe0;
      }
      iVar6 = sprintf(__s + iVar2 + iVar5,
                      "\"jh_en\":\"%s\",\"qz\":\"%s\",\"zc_en\":\"%s\",\"tm\":\"%s\",\"times\":\"%s\",\"act\":\"%s\",\"su\":\"%s\",\"gw_en\":\"%s\",\"srv_en\":\"%s\",\"srv_ip\":\"%s\",\"gw_ip\":\"%s\",\"qz_t\":\"%s\",\"host\":\"%s\"},"
                      ,local_68,local_64,local_60,local_5c,local_58,local_54,local_50,local_4c,
                      local_48,local_44,local_40,local_3c,local_38);
      iVar8 = iVar8 + 1;
      iVar2 = iVar2 + iVar5 + iVar6;
    } while (iVar8 < iVar1);
  }
LAB_00464040:
  iVar1 = 0;
  do {
    uVar3 = jhl_vpnget("vpn_proto",iVar1);
    pcVar4 = (char *)nvram_get(uVar3);
    if ((pcVar4 == (char *)0x0) || (iVar8 = strcmp(pcVar4,"off"), iVar8 != 0)) {
      iVar8 = sprintf(__s + iVar2,"{\"iface\":%d,",iVar1 + 100);
      uVar3 = jhl_vpnget("vpnmr_parm",iVar1);
      pcVar4 = (char *)nvram_get(uVar3);
      if ((pcVar4 == (char *)0x0) || (*pcVar4 == '\0')) {
        pcVar4 = " ";
      }
      strncpy(acStack_268,pcVar4,0x200);
      iVar5 = split_string(acStack_268,0x3c,&local_68,0xe);
      if (iVar5 < 0xb) {
        local_68 = "0";
        local_4c = "1";
        local_5c = "10";
        local_64 = "10000";
        local_58 = "5";
        local_54 = &DAT_00584384;
        local_44 = "www.baidu.com";
        local_40 = "";
        local_60 = local_68;
        local_50 = local_5c;
        local_48 = local_4c;
        local_3c = local_4c;
        local_38 = local_68;
      }
      else if ((iVar5 < 0xc) || (iVar5 < 0xd)) {
        local_3c = "0";
        local_38 = local_3c;
      }
      iVar5 = sprintf(__s + iVar2 + iVar8,
                      "\"jh_en\":\"%s\",\"qz\":\"%s\",\"zc_en\":\"%s\",\"tm\":\"%s\",\"times\":\"%s\",\"act\":\"%s\",\"su\":\"%s\",\"gw_en\":\"%s\",\"srv_en\":%s,\"srv_ip\":\"%s\",\"gw_ip\":\"%s\",\"qz_t\":\"%s\",\"host\":\"%s\"},"
                      ,local_68,local_64,local_60,local_5c,local_58,local_54,local_50,local_4c,
                      local_48,local_44,local_40,local_3c,local_38);
      iVar2 = iVar2 + iVar8 + iVar5;
    }
    iVar1 = iVar1 + 1;
  } while (iVar1 < 0x14);
  pcVar4 = __s + iVar2 + -1;
  pcVar4[2] = '\0';
  *pcVar4 = ']';
  pcVar4[1] = ',';
  pcVar4 = (char *)nvram_get("mr_mode");
  if ((pcVar4 == (char *)0x0) || (*pcVar4 == '\0')) {
    pcVar4 = "hi";
  }
  iVar1 = sprintf(__s + iVar2 + 1,"\"mode\":\"%s\",",pcVar4);
  iVar1 = iVar2 + 1 + iVar1;
  pcVar4 = (char *)jhl_nv_get_def("mr_onlywan_tcp");
  if ((pcVar4 == (char *)0x0) || (*pcVar4 == '\0')) {
    pcVar4 = "1";
  }
  iVar2 = sprintf(__s + iVar1,"\"onlywan_tcp\":\"%s\",",pcVar4);
  iVar1 = iVar1 + iVar2;
  pcVar4 = (char *)jhl_nv_get_def("mr_onlywan");
  if ((pcVar4 == (char *)0x0) || (*pcVar4 == '\0')) {
    pcVar4 = "1";
  }
  uVar3 = jhl_nv_get_def("mr_zn_val");
  iVar2 = sprintf(__s + iVar1,"\"onlywan\":\"%s\",\"zn_val\":\"%s\"}",pcVar4,uVar3);
  httpd_cgi_ret(param_1,__s,iVar1 + iVar2,8);
  return;
}

