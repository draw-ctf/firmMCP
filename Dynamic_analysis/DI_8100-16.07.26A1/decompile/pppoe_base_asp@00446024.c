/* 
 * Function: pppoe_base_asp 
 * Address: 0x446024 
 * Callers:  
 * Callees: 0x40cca0(httpd_get_parm), 0x40f5f4(httpd_cgi_ret) 
 */

/* WARNING: Type propagation algorithm not settling */

void pppoe_base_asp(undefined4 param_1)

{
  char *__s1;
  char *pcVar1;
  undefined *puVar2;
  char *__s1_00;
  char *__s1_01;
  char *pcVar3;
  char *pcVar4;
  char *__src;
  int iVar5;
  uint uVar6;
  undefined2 *puVar7;
  undefined4 local_28f8;
  undefined4 local_28f4;
  undefined4 local_28f0;
  undefined4 local_28ec;
  undefined4 local_28e8;
  undefined1 local_28e4;
  undefined1 auStack_14f8 [24];
  char *local_14e0;
  char *local_14dc;
  char *local_14d8;
  undefined *local_14d4;
  undefined *local_14d0;
  undefined *local_14cc;
  char *local_14c8;
  undefined4 local_14c4;
  undefined4 local_14c0;
  undefined4 local_14bc;
  undefined2 *local_14b8;
  undefined4 local_14b4;
  char *local_14b0;
  char *local_14ac;
  char *local_14a8;
  char *local_1498 [2];
  char *local_1490;
  char acStack_1450 [5120];
  int local_50;
  char *local_4c;
  undefined *local_48;
  undefined *local_44;
  undefined4 local_40;
  undefined4 local_3c;
  undefined4 local_38;
  undefined2 *local_34;
  undefined4 local_30;
  
  memset(acStack_1450,0,0x1400);
  __s1 = (char *)httpd_get_parm(param_1,"en");
  local_4c = (char *)httpd_get_parm(param_1,&DAT_00584cdc);
  local_50 = 0;
  pcVar1 = (char *)httpd_get_parm(param_1,&DAT_00584ce0);
  puVar2 = (undefined *)httpd_get_parm(param_1,"endip");
  local_48 = (undefined *)httpd_get_parm(param_1,"chktm");
  local_44 = (undefined *)httpd_get_parm(param_1,"chkmax");
  __s1_00 = (char *)httpd_get_parm(param_1,"only_pppoe");
  local_40 = httpd_get_parm(param_1,"pap_en");
  local_3c = httpd_get_parm(param_1,"chap_en");
  local_38 = httpd_get_parm(param_1,"mschap_en");
  local_34 = (undefined2 *)httpd_get_parm(param_1,"mschap2_en");
  local_30 = httpd_get_parm(param_1,"any_acname");
  __s1_01 = (char *)httpd_get_parm(param_1,"any_user");
  pcVar3 = (char *)httpd_get_parm(param_1,&DAT_00584d4c);
  pcVar4 = (char *)httpd_get_parm(param_1,&DAT_00584d54);
  __src = (char *)nvram_get("pppoeBase");
  if (__src == (char *)0x0) {
    __src = "";
  }
  strncpy(acStack_1450,__src,0x1400);
  split_string(acStack_1450,0x3c,local_1498,0xf);
  if (local_1498[0] == (char *)0x0) {
    local_1498[0] = "";
  }
  if (local_1490 == (char *)0x0) {
    local_1490 = "";
  }
  jhl_parm_get("lan_ifname",auStack_14f8,0x14);
  if ((__s1 == (char *)0x0) || (iVar5 = strcmp(__s1,"on"), iVar5 != 0)) {
    __s1 = "off";
  }
  if ((__s1_00 == (char *)0x0) || (iVar5 = strcmp(__s1_00,"on"), iVar5 != 0)) {
    __s1_00 = "off";
  }
  if (local_4c == (char *)0x0) {
    local_4c = "Router_PPPoE";
  }
  if (pcVar1 == (char *)0x0) {
    pcVar1 = "10.198.0.1";
  }
  iVar5 = StrToIp(pcVar1);
  if (iVar5 == 0) {
    pcVar1 = "10.198.0.1";
    StrToIp("10.198.0.1");
  }
  if (puVar2 == (undefined *)0x0) {
    puVar2 = &DAT_00584be4;
  }
  uVar6 = StrToIp(puVar2);
  if (uVar6 == 0) {
    puVar2 = &DAT_00584be4;
    uVar6 = StrToIp(&DAT_00584be4);
  }
  if (pcVar3 == (char *)0x0) {
    pcVar3 = "0.0.0.0";
  }
  if (pcVar4 == (char *)0x0) {
    pcVar4 = "0.0.0.0";
  }
  if (local_48 == (undefined *)0x0) {
    local_48 = &DAT_00485340;
  }
  if (local_44 == (undefined *)0x0) {
    local_44 = &DAT_00485340;
    iVar5 = get_netmask_wei(uVar6 >> 0x18 | uVar6 >> 8 & 0xff00 | (uVar6 & 0xff00) << 8 |
                            uVar6 << 0x18);
  }
  else {
    iVar5 = get_netmask_wei(uVar6 >> 0x18 | uVar6 >> 8 & 0xff00 | (uVar6 & 0xff00) << 8 |
                            uVar6 << 0x18);
  }
  if (iVar5 < 0x10) {
    local_14d4 = &DAT_00584be4;
    StrToIp();
  }
  if ((__s1_01 == (char *)0x0) || (iVar5 = strcmp(__s1_01,"on"), iVar5 != 0)) {
    __s1_01 = "off";
  }
  puVar7 = local_34;
  local_14dc = local_4c;
  local_14d0 = local_48;
  local_14cc = local_44;
  local_14b8 = local_34;
  local_14c4 = local_40;
  local_14c0 = local_3c;
  local_14bc = local_38;
  local_14b4 = local_30;
  local_14e0 = __s1;
  local_14d8 = pcVar1;
  local_14d4 = puVar2;
  local_14c8 = __s1_00;
  local_14b0 = pcVar3;
  local_14ac = pcVar4;
  local_14a8 = __s1_01;
  iVar5 = strcmp(__s1_01,"on");
  if (iVar5 == 0) {
    puVar7 = &DAT_00584bf0;
    local_14b8 = puVar7;
  }
  sprintf((char *)&local_28f8,"%s<%s<%s<%s<%s<%s<%s<%s<%s<%s<%s<%s<%s<%s<%s",__s1,local_4c,pcVar1,
          puVar2,local_48,local_44,__s1_00,local_40,local_3c,local_38,puVar7,local_30,pcVar3,pcVar4,
          __s1_01);
  iVar5 = strcmp(local_14e0,local_1498[0]);
  if ((iVar5 == 0) && (iVar5 = strcmp(local_14d8,local_1490), iVar5 == 0)) {
    jhl_parm_set("pppoeBase",&local_28f8);
    pppoe_srv_start(&DAT_00584bf0);
  }
  else {
    local_50 = 1;
    jhl_parm_set("pppoeBase",&local_28f8);
    pppoe_srv_start(&DAT_00584bf0);
  }
  if (local_50 != 0) {
    start_rzgl(0);
    local_28f8 = 0x6572227b;
    local_28e4 = 0;
    local_28f4 = 0x303a2274;
    local_28f0 = 0x736d222c;
    local_28ec = 0x223a2267;
    local_28e8 = 0x7d226b6f;
    jhl_parm_commit();
    httpd_cgi_ret(param_1,&local_28f8,0x14,4);
    return;
  }
  local_28f8 = 0x6572227b;
  local_28e4 = 0;
  local_28f4 = 0x303a2274;
  local_28f0 = 0x736d222c;
  local_28ec = 0x223a2267;
  local_28e8 = 0x7d226b6f;
  jhl_parm_commit();
  httpd_cgi_ret(param_1,&local_28f8,0x14,4);
  return;
}

