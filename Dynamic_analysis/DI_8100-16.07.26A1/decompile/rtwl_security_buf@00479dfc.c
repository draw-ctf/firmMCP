/* 
 * Function: rtwl_security_buf 
 * Address: 0x479dfc 
 * Callers: 0x47a8c8(rtwl_security) 
 * Callees:  
 */

int rtwl_security_buf(undefined4 *param_1,undefined4 param_2,int param_3)

{
  char *pcVar1;
  undefined4 uVar2;
  int iVar3;
  undefined1 *puVar4;
  int iVar5;
  int iVar6;
  int iVar7;
  undefined1 local_6a0 [128];
  undefined1 local_620 [128];
  undefined1 local_5a0 [128];
  undefined1 local_520 [128];
  undefined1 local_4a0 [128];
  undefined1 local_420 [128];
  undefined1 local_3a0 [128];
  undefined1 local_320 [128];
  undefined1 local_2a0 [128];
  undefined1 local_220 [128];
  undefined1 local_1a0 [128];
  undefined1 local_120 [128];
  undefined1 local_a0 [128];
  
  pcVar1 = (char *)nvram_get("BssidNum");
  iVar7 = 1;
  if (pcVar1 != (char *)0x0) {
    iVar7 = atoi(pcVar1);
  }
  iVar6 = 0xb;
  iVar5 = 0;
  *param_1 = 0x7373227b;
  param_1[1] = 0x22736469;
  param_1[2] = 0x205b3a;
  if (0 < iVar7) {
    do {
      iVar5 = iVar5 + 1;
      uVar2 = racat("SSID",iVar5);
      uVar2 = nvram_get(uVar2);
      uVar2 = get_json_data(uVar2);
      iVar3 = sprintf((char *)((int)param_1 + iVar6),"\"%s\",",uVar2);
      iVar6 = iVar6 + iVar3;
    } while (iVar5 < iVar7);
  }
  iVar7 = sprintf((char *)((int)param_1 + iVar6 + -1),"],\"ssid\":\"%d\",",param_3);
  iVar3 = param_3 + 1;
  iVar7 = iVar6 + -1 + iVar7;
  uVar2 = racat("security_mode",iVar3);
  uVar2 = nvram_get(uVar2);
  iVar5 = sprintf((char *)((int)param_1 + iVar7),"\"security_mode\":\"%s\",",uVar2);
  iVar7 = iVar7 + iVar5;
  iVar5 = nvram_get("EncrypType");
  if ((iVar5 == 0) || (iVar5 = getNthValueSafe(param_3,iVar5,0x3b,local_6a0,0x80), iVar5 == -1)) {
    local_6a0[0] = 0;
  }
  uVar2 = get_json_data(local_6a0);
  iVar5 = sprintf((char *)((int)param_1 + iVar7),"\"EncrypType\":\"%s\",",uVar2);
  iVar7 = iVar7 + iVar5;
  iVar5 = nvram_get("DefaultKeyID");
  if ((iVar5 == 0) || (iVar5 = getNthValueSafe(param_3,iVar5,0x3b,local_620,0x80), iVar5 == -1)) {
    local_620[0] = 0;
  }
  uVar2 = get_json_data(local_620);
  iVar5 = sprintf((char *)((int)param_1 + iVar7),"\"DefaultKeyID\":\"%s\",",uVar2);
  iVar7 = iVar7 + iVar5;
  iVar5 = nvram_get("Key1Type");
  if ((iVar5 == 0) || (iVar5 = getNthValueSafe(param_3,iVar5,0x3b,local_5a0,0x80), iVar5 == -1)) {
    local_5a0[0] = 0;
  }
  uVar2 = get_json_data(local_5a0);
  iVar5 = sprintf((char *)((int)param_1 + iVar7),"\"Key1Type\":\"%s\",",uVar2);
  iVar7 = iVar7 + iVar5;
  uVar2 = racat("Key1Str",iVar3);
  pcVar1 = (char *)nvram_get(uVar2);
  if (pcVar1 == (char *)0x0) {
    pcVar1 = "";
  }
  iVar5 = sprintf((char *)((int)param_1 + iVar7),"\"Key1Str\":\"%s\",",pcVar1);
  iVar7 = iVar7 + iVar5;
  iVar5 = nvram_get("Key2Type");
  if ((iVar5 == 0) || (iVar5 = getNthValueSafe(param_3,iVar5,0x3b,local_520,0x80), iVar5 == -1)) {
    local_520[0] = 0;
  }
  uVar2 = get_json_data(local_520);
  iVar5 = sprintf((char *)((int)param_1 + iVar7),"\"Key2Type\":\"%s\",",uVar2);
  iVar7 = iVar7 + iVar5;
  uVar2 = racat("Key2Str",iVar3);
  pcVar1 = (char *)nvram_get(uVar2);
  if (pcVar1 == (char *)0x0) {
    pcVar1 = "";
  }
  iVar5 = sprintf((char *)((int)param_1 + iVar7),"\"Key2Str\":\"%s\",",pcVar1);
  iVar7 = iVar7 + iVar5;
  iVar5 = nvram_get("Key3Type");
  if ((iVar5 == 0) || (iVar5 = getNthValueSafe(param_3,iVar5,0x3b,local_4a0,0x80), iVar5 == -1)) {
    local_4a0[0] = 0;
  }
  uVar2 = get_json_data(local_4a0);
  iVar5 = sprintf((char *)((int)param_1 + iVar7),"\"Key3Type\":\"%s\",",uVar2);
  iVar7 = iVar7 + iVar5;
  uVar2 = racat("Key3Str",iVar3);
  pcVar1 = (char *)nvram_get(uVar2);
  if (pcVar1 == (char *)0x0) {
    pcVar1 = "";
  }
  iVar5 = sprintf((char *)((int)param_1 + iVar7),"\"Key3Str\":\"%s\",",pcVar1);
  iVar7 = iVar7 + iVar5;
  iVar5 = nvram_get("Key4Type");
  if ((iVar5 == 0) || (iVar5 = getNthValueSafe(param_3,iVar5,0x3b,local_420,0x80), iVar5 == -1)) {
    local_420[0] = 0;
  }
  uVar2 = get_json_data(local_420);
  iVar5 = sprintf((char *)((int)param_1 + iVar7),"\"Key4Type\":\"%s\",",uVar2);
  iVar7 = iVar7 + iVar5;
  uVar2 = racat("Key4Str",iVar3);
  pcVar1 = (char *)nvram_get(uVar2);
  if (pcVar1 == (char *)0x0) {
    pcVar1 = "";
  }
  iVar5 = sprintf((char *)((int)param_1 + iVar7),"\"Key4Str\":\"%s\",",pcVar1);
  iVar7 = iVar7 + iVar5;
  uVar2 = racat("WPAPSK",iVar3);
  pcVar1 = (char *)nvram_get(uVar2);
  if (pcVar1 == (char *)0x0) {
    pcVar1 = "";
  }
  uVar2 = get_json_data(pcVar1);
  iVar5 = sprintf((char *)((int)param_1 + iVar7),"\"WPAPSK\":\"%s\",",uVar2);
  iVar7 = iVar7 + iVar5;
  iVar5 = nvram_get("PreAuthentication");
  if ((iVar5 == 0) || (iVar5 = getNthValueSafe(param_3,iVar5,0x3b,local_3a0,0x80), iVar5 == -1)) {
    local_3a0[0] = 0;
  }
  uVar2 = get_json_data(local_3a0);
  iVar5 = sprintf((char *)((int)param_1 + iVar7),"\"PreAuthentication\":\"%s\",",uVar2);
  iVar7 = iVar7 + iVar5;
  iVar5 = nvram_get("RekeyInterval");
  if ((iVar5 == 0) || (iVar5 = getNthValueSafe(param_3,iVar5,0x3b,local_320,0x80), iVar5 == -1)) {
    local_320[0] = 0;
  }
  uVar2 = get_json_data(local_320);
  iVar5 = sprintf((char *)((int)param_1 + iVar7),"\"RekeyInterval\":\"%s\",",uVar2);
  iVar7 = iVar7 + iVar5;
  iVar5 = nvram_get("PMKCachePeriod");
  if ((iVar5 == 0) || (iVar5 = getNthValueSafe(param_3,iVar5,0x3b,local_2a0,0x80), iVar5 == -1)) {
    local_2a0[0] = 0;
  }
  uVar2 = get_json_data(local_2a0);
  iVar5 = sprintf((char *)((int)param_1 + iVar7),"\"PMKCachePeriod\":\"%s\",",uVar2);
  iVar7 = iVar7 + iVar5;
  iVar5 = nvram_get("RADIUS_Server");
  if ((iVar5 == 0) || (iVar5 = getNthValueSafe(param_3,iVar5,0x3b,local_220,0x80), iVar5 == -1)) {
    local_220[0] = 0;
  }
  uVar2 = get_json_data(local_220);
  iVar5 = sprintf((char *)((int)param_1 + iVar7),"\"RADIUS_Server\":\"%s\",",uVar2);
  iVar7 = iVar7 + iVar5;
  iVar5 = nvram_get("RADIUS_Port");
  if ((iVar5 == 0) || (iVar5 = getNthValueSafe(param_3,iVar5,0x3b,local_1a0,0x80), iVar5 == -1)) {
    local_1a0[0] = 0;
  }
  uVar2 = get_json_data(local_1a0);
  iVar5 = sprintf((char *)((int)param_1 + iVar7),"\"RADIUS_Port\":\"%s\",",uVar2);
  iVar7 = iVar7 + iVar5;
  iVar5 = nvram_get("RADIUS_Key");
  if ((iVar5 == 0) || (iVar5 = getNthValueSafe(param_3,iVar5,0x3b,local_120,0x80), iVar5 == -1)) {
    local_120[0] = 0;
  }
  uVar2 = get_json_data(local_120);
  iVar5 = sprintf((char *)((int)param_1 + iVar7),"\"RADIUS_Key\":\"%s\",",uVar2);
  iVar7 = iVar7 + iVar5;
  iVar5 = nvram_get("session_timeout_interval");
  if ((iVar5 == 0) || (iVar5 = getNthValueSafe(param_3,iVar5,0x3b,local_a0,0x80), iVar5 == -1)) {
    local_a0[0] = 0;
  }
  uVar2 = get_json_data(local_a0);
  iVar5 = sprintf((char *)((int)param_1 + iVar7),"\"session_timeout_interval\":\"%s\",",uVar2);
  iVar7 = iVar7 + iVar5;
  uVar2 = racat("AccessPolicy",param_3);
  pcVar1 = (char *)nvram_get(uVar2);
  if (pcVar1 == (char *)0x0) {
    pcVar1 = "";
  }
  iVar5 = sprintf((char *)((int)param_1 + iVar7),"\"AccessPolicy\":\"%s\",",pcVar1);
  iVar7 = iVar7 + iVar5;
  uVar2 = racat("AccessControlList",param_3);
  pcVar1 = (char *)nvram_get(uVar2);
  if (pcVar1 == (char *)0x0) {
    pcVar1 = "";
  }
  iVar5 = sprintf((char *)((int)param_1 + iVar7),"\"AccessControlList\":\"%s\",",pcVar1);
  iVar7 = iVar7 + iVar5;
  puVar4 = (undefined1 *)((int)param_1 + iVar7 + -1);
  puVar4[1] = 0;
  *puVar4 = 0x7d;
  return iVar7;
}

