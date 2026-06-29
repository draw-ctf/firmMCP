/* 
 * Function: FUN_0047e48c 
 * Address: 0x47e48c 
 * Callers:  
 * Callees: 0x477940(FUN_00477940), 0x478424(WPSRestart), 0x47dc28(FUN_0047dc28), 0x47dd48(getWscStatus), 0x47ddf8(getCurrentWscProfile), 0x47dee8(getWscProfile) 
 */

void FUN_0047e48c(void)

{
  int iVar1;
  undefined4 uVar2;
  char *pcVar3;
  undefined1 *__s;
  short local_530 [56];
  undefined1 auStack_4c0 [12];
  undefined1 auStack_4b4 [32];
  short local_494;
  short local_492;
  undefined1 auStack_490 [64];
  short local_450;
  char local_448;
  undefined1 auStack_118 [72];
  undefined1 auStack_d0 [72];
  undefined1 auStack_88 [72];
  undefined *local_40;
  undefined *local_3c;
  undefined *local_38;
  undefined4 local_34;
  undefined *local_30;
  undefined *local_2c;
  undefined *local_28;
  undefined4 local_24;
  
  iVar1 = getWscStatus(&DAT_00589d68);
  if ((iVar1 == 3) && (DAT_005d9abc == 0)) {
    DAT_005d9abc = 1;
    DAT_005d9ae0 = 0;
    ledWps(0xe,2);
  }
  DAT_005d9ae0 = DAT_005d9ae0 + 100;
  if (120000 < DAT_005d9ae0) {
    DAT_005d9ab4 = 0xffffffff;
LAB_0047e584:
    DAT_005d9ae0 = 0;
    FUN_0047dc28();
    ledWps(0xe,1);
    return;
  }
  if (iVar1 == 2) {
    if (DAT_005d9ab8 != 0) {
      return;
    }
    DAT_005d9ab4 = 0xffffffff;
    goto LAB_0047e584;
  }
  if (iVar1 == 0x109) {
    DAT_005d9ab4 = 0xffffffff;
    DAT_005d9ae0 = 0;
    FUN_0047dc28();
    ledWps(0xe,4);
    return;
  }
  if ((iVar1 == 1) && (g_wsc_configured == 1)) goto LAB_0047e584;
  if (iVar1 != 0x22) {
    return;
  }
  DAT_005d9ae0 = 0;
  FUN_0047dc28();
  DAT_005d9ab4 = 1;
  ledWps(0xe,5);
  getCurrentWscProfile(&DAT_00589d68,local_530,0x69);
  if (g_wsc_configured != 0) {
    return;
  }
  if (local_530[0] != 2) {
    return;
  }
  getWscProfile(&DAT_00589d68,auStack_4c0);
  nvram_set("WscConfigured","1");
  g_wsc_configured = 1;
  nvram_set("SSID1",auStack_4b4);
  nvram_set("WscSSID",auStack_4b4);
  if (local_494 == 1) {
    FUN_00477940(0,"AuthMode",&DAT_0058a34c);
    uVar2 = racat("security_mode",1);
    pcVar3 = "OPEN";
  }
  else if (local_494 == 2) {
    FUN_00477940(0,"AuthMode","WPAPSK");
    uVar2 = racat("security_mode",1);
    pcVar3 = "WPAPSK";
  }
  else if (local_494 == 4) {
    FUN_00477940(0,"AuthMode","SHARED");
    uVar2 = racat("security_mode",1);
    pcVar3 = "SHARED";
  }
  else if (local_494 == 8) {
    FUN_00477940(0,"AuthMode",&DAT_0058a364);
    uVar2 = racat("security_mode",1);
    pcVar3 = "WPA";
  }
  else if (local_494 == 0x10) {
    FUN_00477940(0,"AuthMode",&DAT_0058a36c);
    uVar2 = racat("security_mode",1);
    pcVar3 = "WPA2";
  }
  else if (local_494 == 0x20) {
    FUN_00477940(0,"AuthMode","WPA2PSK");
    uVar2 = racat("security_mode",1);
    pcVar3 = "WPA2PSK";
  }
  else if (local_494 == 0x22) {
    FUN_00477940(0,"AuthMode","WPAPSKWPA2PSK");
    uVar2 = racat("security_mode",1);
    pcVar3 = "WPAPSKWPA2PSK";
  }
  else {
    FUN_00477940(0,"AuthMode",&DAT_0058a34c);
    uVar2 = racat("security_mode",1);
    pcVar3 = "Disable";
  }
  nvram_set(uVar2,pcVar3);
  if (local_492 == 1) {
LAB_0047e7d8:
    FUN_00477940(0,"EncrypType",&DAT_0058a3bc);
    FUN_00477940(0,"DefaultKeyID","1");
    uVar2 = racat("security_mode",1);
    nvram_set(uVar2,"Disable");
  }
  else {
    if (local_492 == 2) {
      FUN_00477940(0,"EncrypType",&PTR_DAT_0058a598);
      if (((local_450 == 5) || (local_450 == 0xd)) || ((local_450 != 10 && (local_450 != 0x1a)))) {
        FUN_00477940(0,"Key1Type","1");
        FUN_00477940(0,"Key2Type","1");
        FUN_00477940(0,"Key3Type","1");
        pcVar3 = "1";
      }
      else {
        FUN_00477940(0,"Key1Type",&DAT_00584bf0);
        FUN_00477940(0,"Key2Type",&DAT_00584bf0);
        FUN_00477940(0,"Key3Type",&DAT_00584bf0);
        pcVar3 = "0";
      }
      FUN_00477940(0,"Key4Type",pcVar3);
      if (local_448 == '\x01') {
        FUN_00477940(0,"Key1Str1",auStack_490);
        FUN_00477940(0,"DefaultKeyID","1");
      }
      else if (local_448 == '\x02') {
        FUN_00477940(0,"Key2Str1",auStack_490);
        FUN_00477940(0,"DefaultKeyID",&DAT_00584384);
      }
      else if (local_448 == '\x03') {
        FUN_00477940(0,"Key3Str1",auStack_490);
        FUN_00477940(0,"DefaultKeyID",&DAT_00485340);
      }
      else if (local_448 == '\x04') {
        FUN_00477940(0,"Key4Str1",auStack_490);
        FUN_00477940(0,"DefaultKeyID",&DAT_00588124);
      }
      goto LAB_0047e848;
    }
    if (local_492 == 4) {
      FUN_00477940(0,"EncrypType",&DAT_0058a504);
      __s = auStack_118;
      FUN_00477940(0,"DefaultKeyID",&DAT_00584384);
    }
    else if (local_492 == 8) {
      FUN_00477940(0,"EncrypType",&PTR_DAT_0058a518);
      __s = auStack_d0;
      FUN_00477940(0,"DefaultKeyID",&DAT_00584384);
    }
    else {
      if (local_492 != 0xc) goto LAB_0047e7d8;
      FUN_00477940(0,"EncrypType",&DAT_0058a514);
      __s = auStack_88;
      FUN_00477940(0,"DefaultKeyID",&DAT_00584384);
    }
    memset(__s,0,0x41);
    memcpy(__s,auStack_490,(size_t)local_450);
    nvram_set("WPAPSK1",__s);
  }
LAB_0047e848:
  FUN_00477940(0,"IEEE8021X",&DAT_00584bf0);
  jhl_parm_commit_real();
  local_40 = PTR_s_ifconfig_005d4d3c;
  local_34 = DAT_005d4d48;
  local_3c = PTR_DAT_005d4d40;
  local_38 = PTR_s_down_005d4d44;
  _eval(&local_40,0,0,0);
  wireless_config();
  local_30 = PTR_s_ifconfig_005d4d4c;
  local_24 = DAT_005d4d58;
  local_2c = PTR_DAT_005d4d50;
  local_28 = PTR_s_up_005d4d54;
  _eval(&local_30,0,0,0);
  restart8021XDaemon(0);
  WPSRestart();
  return;
}

