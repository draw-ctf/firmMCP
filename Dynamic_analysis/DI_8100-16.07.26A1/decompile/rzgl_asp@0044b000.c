/* 
 * Function: rzgl_asp 
 * Address: 0x44b000 
 * Callers:  
 * Callees: 0x40cca0(httpd_get_parm), 0x40f5f4(httpd_cgi_ret) 
 */

/* WARNING: Type propagation algorithm not settling */

void rzgl_asp(undefined4 param_1)

{
  char cVar1;
  undefined2 *puVar2;
  char *pcVar3;
  char *__s2;
  char *__s2_00;
  char *__s2_01;
  char *__s2_02;
  char *pcVar4;
  int iVar5;
  uint uVar6;
  size_t sVar7;
  undefined4 local_c50;
  undefined4 local_c4c;
  undefined4 local_c48;
  undefined4 local_c44;
  undefined4 local_c40;
  undefined1 local_c3c;
  undefined4 local_850;
  undefined4 local_84c;
  char acStack_450 [1024];
  undefined4 local_50;
  char *local_4c;
  undefined2 *local_48;
  undefined4 *local_44;
  char *local_40;
  undefined2 *local_3c;
  undefined2 *local_38;
  undefined2 *local_34;
  char *local_30;
  
  memset(&local_850,0,0x400);
  memset(acStack_450,0,0x400);
  puVar2 = (undefined2 *)httpd_get_parm(param_1,"type");
  local_4c = (char *)httpd_get_parm(param_1,"logid");
  local_50 = 0;
  pcVar3 = (char *)httpd_get_parm(param_1,&DAT_00585430);
  local_48 = (undefined2 *)httpd_get_parm(param_1,"unline");
  local_44 = (undefined4 *)httpd_get_parm(param_1,"msg");
  local_40 = (char *)httpd_get_parm(param_1,&DAT_0058542c);
  local_3c = (undefined2 *)httpd_get_parm(param_1,"auto_type");
  local_38 = (undefined2 *)httpd_get_parm(param_1,"web_exit");
  local_34 = (undefined2 *)httpd_get_parm(param_1,"web_anyuser");
  __s2 = (char *)httpd_get_parm(param_1,&DAT_00582914);
  __s2_00 = (char *)httpd_get_parm(param_1,&DAT_0057f798);
  __s2_01 = (char *)httpd_get_parm(param_1,&DAT_0048716c);
  __s2_02 = (char *)httpd_get_parm(param_1,"mac");
  local_30 = (char *)httpd_get_parm(param_1,"timeout");
  pcVar4 = (char *)httpd_get_parm(param_1,"redirct_url");
  iVar5 = httpd_get_parm(param_1,"redirct_en");
  if (__s2_01 == (char *)0x0) {
    __s2_01 = "not";
  }
  if (__s2 == (char *)0x0) {
    __s2 = "not";
  }
  if (__s2_02 == (char *)0x0) {
    __s2_02 = "not";
  }
  if (__s2_00 == (char *)0x0) {
    __s2_00 = "DLINK";
  }
  if ((*__s2 == ' ') || (*__s2 == '\0')) {
    __s2 = "not";
  }
  if ((*__s2_01 == ' ') || (*__s2_01 == '\0')) {
    cVar1 = *__s2_02;
    __s2_01 = "not";
  }
  else {
    cVar1 = *__s2_02;
  }
  if ((cVar1 == ' ') || (cVar1 == '\0')) {
    __s2_02 = "not";
  }
  if ((*__s2_00 == ' ') || (*__s2_00 == '\0')) {
    __s2_00 = "DLINK";
  }
  if (puVar2 == (undefined2 *)0x0) {
    puVar2 = &DAT_00584bf0;
  }
  if (pcVar3 == (char *)0x0) {
    pcVar3 = "7";
  }
  else {
    uVar6 = J_atoi(pcVar3);
    if (100 < uVar6) {
      pcVar3 = "100";
    }
  }
  if (local_48 == (undefined2 *)0x0) {
    local_48 = &DAT_00584bf0;
  }
  if (local_40 == (char *)0x0) {
    local_40 = " ";
  }
  if (local_3c == (undefined2 *)0x0) {
    local_3c = &DAT_00584bf0;
  }
  if (local_38 == (undefined2 *)0x0) {
    local_38 = &DAT_00584bf0;
  }
  if (local_34 == (undefined2 *)0x0) {
    local_34 = &DAT_00584bf0;
  }
  if (local_44 == (undefined4 *)0x0) {
    local_44 = &DAT_005848ec;
  }
  if (local_30 == (char *)0x0) {
    local_30 = "5";
  }
  if (iVar5 != 0) {
    jhl_parm_set("rzgl_redirct_en",iVar5);
  }
  if (pcVar4 != (char *)0x0) {
    memset(acStack_450,0,0x400);
    memset(&local_850,0,0x400);
    sVar7 = strlen(pcVar4);
    base64_decode(pcVar4,acStack_450,sVar7);
    iVar5 = strncmp(acStack_450,"http://",7);
    if (iVar5 == 0) {
      pcVar4 = acStack_450;
    }
    else {
      local_850 = 0x70747468;
      local_84c = 0x2f2f3a;
      strcat((char *)&local_850,acStack_450);
      pcVar4 = (char *)&local_850;
    }
    jhl_parm_set("rzgl_redirct_url",pcVar4);
  }
  jhl_parm_set("rzglType",puVar2);
  if (local_4c != (char *)0x0) {
    iVar5 = strcmp(local_4c,"web");
    if (iVar5 == 0) {
      pcVar4 = "webrzglAtype";
    }
    else {
      pcVar4 = "pppoerzglAtype";
    }
    jhl_parm_set(pcVar4,puVar2);
  }
  jhl_parm_set("rzglTq",pcVar3);
  jhl_parm_set("rzglUnline",local_48);
  jhl_parm_set("rzglMsg",local_44);
  jhl_parm_set("rzglLx",local_40);
  jhl_parm_set("rzglAtype",local_3c);
  jhl_parm_set("web_exit",local_38);
  jhl_parm_set("web_anyuser",local_34);
  jhl_parm_set("rzgl_web_ageing_time",local_30);
  pcVar3 = (char *)nvram_get("rzglFip");
  if ((pcVar3 == (char *)0x0) || (iVar5 = strcmp(pcVar3,__s2), iVar5 != 0)) {
    jhl_parm_set("rzglFip",__s2);
    local_50 = 1;
  }
  pcVar3 = (char *)nvram_get("rzglDns");
  if ((pcVar3 == (char *)0x0) || (iVar5 = strcmp(pcVar3,__s2_00), iVar5 != 0)) {
    jhl_parm_set("rzglDns",__s2_00);
    local_50 = 1;
  }
  pcVar3 = (char *)nvram_get("rzglHost");
  if ((pcVar3 == (char *)0x0) || (iVar5 = strcmp(pcVar3,__s2_01), iVar5 != 0)) {
    jhl_parm_set("rzglHost",__s2_01);
    local_50 = 1;
  }
  pcVar3 = (char *)nvram_get("rzglMac");
  if ((pcVar3 == (char *)0x0) || (iVar5 = strcmp(pcVar3,__s2_02), iVar5 != 0)) {
    jhl_parm_set("rzglMac",__s2_02);
    local_50 = 1;
  }
  start_rzgl(local_50);
  restart_third_rzgl();
  jhl_parm_commit();
  local_c50 = 0x6572227b;
  local_c4c = 0x303a2274;
  local_c44 = 0x223a2267;
  local_c3c = 0;
  local_c48 = 0x736d222c;
  local_c40 = 0x7d226b6f;
  httpd_cgi_ret(param_1,&local_c50,0x14,4);
  return;
}

