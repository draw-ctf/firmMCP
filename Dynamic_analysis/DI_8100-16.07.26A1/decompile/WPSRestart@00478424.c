/* 
 * Function: WPSRestart 
 * Address: 0x478424 
 * Callers: 0x478774(FUN_00478774), 0x47e48c(FUN_0047e48c) 
 * Callees:  
 */

void WPSRestart(void)

{
  char *pcVar1;
  int iVar2;
  undefined4 uVar3;
  char acStack_d8 [128];
  undefined1 auStack_58 [16];
  undefined *local_48;
  undefined *local_44;
  undefined *local_40;
  undefined *local_3c;
  undefined4 local_38;
  undefined *local_30;
  undefined *local_2c;
  char *local_28;
  undefined *local_24;
  undefined1 *local_20;
  undefined *local_1c;
  undefined *local_18;
  undefined4 local_14;
  
  pcVar1 = (char *)nvram_get("OperationMode");
  if (pcVar1 == (char *)0x0) {
    pcVar1 = "1";
  }
  sprintf(acStack_d8,"kill -9 `cat /var/run/wscd.pid.%s`",&DAT_00589d68);
  jhl_system(acStack_d8);
  sprintf(acStack_d8,"iwpriv %s set WscConfMode=0 1>/dev/null 2>&1",&DAT_00589d68);
  jhl_system(acStack_d8);
  iVar2 = strcmp(pcVar1,"0");
  if ((iVar2 == 0) || (iVar2 = strcmp(pcVar1,"1"), iVar2 == 0)) {
    pcVar1 = (char *)nvram_get("WscModeOption");
    if ((pcVar1 == (char *)0x0) || (iVar2 = strcmp(pcVar1,"0"), iVar2 < 1)) {
      jhl_system("route delete 239.255.255.250 1>/dev/null 2>&1");
      pcVar1 = (char *)nvram_get("WscConfigured");
    }
    else {
      uVar3 = getLanIfName();
      iVar2 = getIfIp(uVar3,auStack_58);
      if (iVar2 == -1) {
        puts("WPSRestart error, can\'t get lan ip.");
        return;
      }
      snprintf(acStack_d8,0x80,"iwpriv %s set WscConfMode=%d",&DAT_00589d68,7);
      jhl_system(acStack_d8);
      pcVar1 = (char *)nvram_get("WscConfigured");
      iVar2 = strcmp(pcVar1,"0");
      if (iVar2 == 0) {
        local_48 = PTR_s_iwpriv_005d4ca4;
        local_44 = PTR_DAT_005d4ca8;
        local_3c = PTR_s_WscConfStatus_1_005d4cb0;
        local_38 = DAT_005d4cb4;
        local_40 = PTR_s_set_005d4cac;
        _eval(&local_48,0,0,0);
      }
      snprintf(acStack_d8,0x80,"route add -host 239.255.255.250 dev %s 1>/dev/null 2>&1",
               &DAT_00584194);
      jhl_system(acStack_d8);
      local_30 = &DAT_0058a028;
      local_2c = &DAT_005827fc;
      local_28 = "1";
      local_24 = &DAT_00586574;
      local_1c = &DAT_005808e8;
      local_18 = &DAT_00589d68;
      local_14 = 0;
      local_20 = auStack_58;
      _eval_nowait(&local_30,0,0,0);
      pcVar1 = (char *)nvram_get("WscConfigured");
    }
    if (pcVar1 == (char *)0x0) {
      g_wsc_configured = 0;
      DAT_005d9ab4 = 0;
      DAT_005d9ab8 = 0;
    }
    else {
      g_wsc_configured = atoi(pcVar1);
      DAT_005d9ab8 = 0;
    }
  }
  return;
}

