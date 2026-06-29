/* 
 * Function: WPSAPPBCStartAll 
 * Address: 0x47eed4 
 * Callers:  
 * Callees: 0x47db74(setTimer), 0x47dc28(FUN_0047dc28) 
 */

void WPSAPPBCStartAll(void)

{
  char *__s1;
  int iVar1;
  undefined *local_38;
  undefined *local_34;
  undefined *local_30;
  undefined *local_2c;
  undefined4 local_28;
  undefined *local_20;
  undefined *local_1c;
  undefined *local_18;
  undefined *local_14;
  undefined4 local_10;
  
  __s1 = (char *)nvram_get("WscModeOption");
  iVar1 = strcmp(__s1,"0");
  if (iVar1 == 0) {
    return;
  }
  local_28 = DAT_005d4d6c;
  local_30 = PTR_s_set_005d4d64;
  local_38 = PTR_s_iwpriv_005d4d5c;
  local_34 = PTR_DAT_005d4d60;
  local_2c = PTR_s_WscMode_2_005d4d68;
  _eval(&local_38,0,0,0);
  local_10 = DAT_005d4d80;
  local_20 = PTR_s_iwpriv_005d4d70;
  local_1c = PTR_DAT_005d4d74;
  local_18 = PTR_s_set_005d4d78;
  local_14 = PTR_s_WscGetConf_1_005d4d7c;
  _eval(&local_20,0,0,0);
  FUN_0047dc28();
  setTimer(100000,FUN_0047e48c);
  return;
}

