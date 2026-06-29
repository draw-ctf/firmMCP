/* 
 * Function: rzgl_data 
 * Address: 0x44a60c 
 * Callers:  
 * Callees: 0x40cca0(httpd_get_parm), 0x40f5f4(httpd_cgi_ret), 0x413330(mem_malloc) 
 */

void rzgl_data(undefined4 param_1)

{
  char *__s;
  char *pcVar1;
  int iVar2;
  undefined2 *puVar3;
  undefined1 *puVar4;
  undefined1 *puVar5;
  undefined *puVar6;
  undefined4 *puVar7;
  undefined2 *puVar8;
  undefined4 *puVar9;
  undefined2 *puVar10;
  undefined *puVar11;
  int iVar12;
  int iVar13;
  int iVar14;
  undefined4 uVar15;
  int iVar16;
  char local_988 [2];
  char local_986;
  undefined2 local_980 [128];
  undefined2 local_880 [128];
  undefined2 local_780 [128];
  undefined4 local_680;
  undefined4 local_67c;
  undefined4 local_678;
  undefined4 local_674;
  undefined4 local_670;
  undefined4 local_66c;
  undefined1 local_668;
  undefined2 local_280 [256];
  undefined2 local_80;
  undefined1 auStack_7e [30];
  undefined2 local_60;
  undefined1 auStack_5e [30];
  undefined4 local_40;
  undefined2 *local_3c;
  undefined2 *local_38;
  undefined2 *local_34;
  undefined1 *local_30;
  undefined4 local_2c;
  
  local_80 = 0x30;
  memset(auStack_7e,0,0x1e);
  local_60 = 0x30;
  memset(auStack_5e,0,0x1e);
  local_40 = 0;
  __s = (char *)mem_malloc(0x19000);
  if (__s != (char *)0x0) {
    jhl_parm_get("rzglType",local_980,0x100);
    jhl_parm_get("rzglTq",local_780,0x100);
    jhl_parm_get("rzglMsg",&local_680,0x400);
    jhl_parm_get("rzglLx",local_280,0x200);
    pcVar1 = (char *)httpd_get_parm(param_1,"logid");
    if (pcVar1 != (char *)0x0) {
      jhl_parm_get("webrzglAtype",&local_80,0x20);
      jhl_parm_get("pppoerzglAtype",&local_60,0x20);
      iVar2 = strcmp(pcVar1,"web");
      if (iVar2 == 0) {
        pcVar1 = "webrzglAtype";
        local_40 = 1;
      }
      else {
        pcVar1 = "pppoerzglAtype";
      }
      jhl_parm_get(pcVar1,local_980,0x100);
    }
    jhl_parm_get("rzglAtype",local_880,0x100);
    if ((char)local_880[0] == '\0') {
      local_880[0] = 0x30;
    }
    if ((char)local_980[0] == '\0') {
      local_980[0] = 0x30;
    }
    if ((char)local_780[0] == '\0') {
      local_780[0] = 0x37;
    }
    if ((char)local_680 == '\0') {
      local_680 = 0xc4b5e3c4;
      local_668 = 0;
      local_67c = 0xc5bacad5;
      local_678 = 0xbdb5ecbf;
      local_674 = 0xcbc1dac6;
      local_670 = 0xbdebc72c;
      local_66c = 0x21d1b7c9;
    }
    if ((char)local_280[0] == '\0') {
      local_280[0] = 0x20;
    }
    local_3c = (undefined2 *)nvram_get("rzglUnline");
    if (local_3c == (undefined2 *)0x0) {
      local_3c = &DAT_00584bf0;
    }
    local_38 = (undefined2 *)nvram_get("web_exit");
    if (local_38 == (undefined2 *)0x0) {
      local_38 = &DAT_00584bf0;
    }
    puVar3 = (undefined2 *)nvram_get("web_anyuser");
    local_34 = &DAT_00584bf0;
    if (puVar3 != (undefined2 *)0x0) {
      local_34 = puVar3;
    }
    local_30 = (undefined1 *)nvram_get("rzglFip");
    if (local_30 == (undefined1 *)0x0) {
      local_30 = &DAT_00580d1c;
    }
    local_2c = jhl_nv_get_def("rzglDns");
    puVar4 = (undefined1 *)nvram_get("rzglHost");
    if (puVar4 == (undefined1 *)0x0) {
      puVar4 = &DAT_00580d1c;
    }
    puVar5 = (undefined1 *)nvram_get("rzglMac");
    if (puVar5 == (undefined1 *)0x0) {
      puVar5 = &DAT_00580d1c;
    }
    puVar6 = (undefined *)nvram_get("rzgl_web_ageing_time");
    if (puVar6 == (undefined *)0x0) {
      puVar6 = &DAT_00585164;
    }
    puVar7 = (undefined4 *)nvram_get("rzgl_redirct_url");
    if (puVar7 == (undefined4 *)0x0) {
      puVar7 = &DAT_0058517c;
    }
    puVar8 = (undefined2 *)nvram_get("rzgl_redirct_en");
    puVar3 = &DAT_00584bf0;
    if (puVar8 != (undefined2 *)0x0) {
      puVar3 = puVar8;
    }
    puVar9 = (undefined4 *)nvram_get("rzgl_third_url");
    if (puVar9 == (undefined4 *)0x0) {
      puVar9 = &DAT_0058517c;
    }
    pcVar1 = (char *)nvram_get("rzgl_third_timeout");
    if (pcVar1 == (char *)0x0) {
      pcVar1 = "5";
    }
    puVar10 = (undefined2 *)nvram_get("vmiandan_checktime");
    puVar8 = &DAT_00584bf0;
    if (puVar10 != (undefined2 *)0x0) {
      puVar8 = puVar10;
    }
    puVar11 = (undefined *)nvram_get("vmiandan_checkcount");
    if (puVar11 == (undefined *)0x0) {
      puVar11 = &DAT_00485340;
    }
    iVar2 = sprintf(__s,
                    "{\"type\":%s,\"tq\":%s,\"unline\":%s,\"msg\":\"%s\",\"lx\":\"%s\",\"auto_type\":%s,\"web_exit\":%s,\"web_anyuser\":%s,\"web_type\":\"%s\",\"pppoe_type\":\"%s\",\"fip\":\"%s\",\"dns\":\"%s\",\"host\":\"%s\",\"mac\":\"%s\",\"timeout\":\"%s\",\"redirct_url\":\"%s\",\"redirct_en\":\"%s\",\"third_url\":\"%s\",\"third_timeout\":\"%s\",\"vmiandan_checktime\":\"%s\",\"vmiandan_checkcount\":\"%s\",\"third_enable\":\"%d\",\"web_option_show\":%d"
                    ,local_980,local_780,local_3c,&local_680,local_280,local_880,local_38,local_34,
                    &local_80,&local_60,local_30,local_2c,puVar4,puVar5,puVar6,puVar7,puVar3,puVar9,
                    pcVar1,puVar8,puVar11,0,local_40);
    iVar12 = sprintf(__s + iVar2,",\"rzgl_localMac\":\"%d\"",1);
    iVar13 = sprintf(__s + iVar2 + iVar12,",\"rzgl_localIp\":\"%d\"",1);
    iVar13 = iVar2 + iVar12 + iVar13;
    iVar2 = sprintf(__s + iVar13,",\"userinfo_en\":\"%d\"",0);
    iVar13 = iVar13 + iVar2;
    iVar2 = sprintf(__s + iVar13,",\"any_user\":%d",1);
    iVar12 = sprintf(__s + iVar13 + iVar2,",\"noauth_show\":\"%d\"",0);
    iVar16 = iVar13 + iVar2 + iVar12;
    iVar14 = sprintf(__s + iVar16,",\"mac_show\":\"%d\"",0);
    iVar16 = iVar16 + iVar14 + 0x11;
    builtin_strncpy(__s + iVar13 + iVar2 + iVar12 + iVar14,",\"iface_show\":\"0\"",0x12);
    uVar15 = jhl_nv_get_def("tggl_port");
    iVar2 = sprintf(__s + iVar16,",\"tggl_port\":\"%s\"",uVar15);
    iVar16 = iVar16 + iVar2;
    iVar2 = sprintf(__s + iVar16,",\"auth_pic\":\"%d\",\"usb\":\"%d\",\"sms\":\"%d\"",1,1,0);
    iVar16 = iVar16 + iVar2;
    __s[iVar16] = '}';
    (__s + iVar16)[1] = '\0';
    httpd_cgi_ret(param_1,__s,iVar16 + 1,8);
    return;
  }
  local_988[0] = '{';
  local_988[1] = '}';
  local_986 = '\0';
  httpd_cgi_ret(param_1,local_988,2,4);
  return;
}

