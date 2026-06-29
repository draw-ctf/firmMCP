/* 
 * Function: FUN_0047d460 
 * Address: 0x47d460 
 * Callers:  
 * Callees: 0x47d338(wl_wds_apscan_data) 
 */

void FUN_0047d460(undefined4 param_1)

{
  undefined *local_20;
  undefined *local_1c;
  undefined *local_18;
  undefined *local_14;
  undefined4 local_10;
  
  local_20 = PTR_s_iwpriv_005d4cb8;
  local_10 = DAT_005d4cc8;
  local_18 = PTR_s_set_005d4cc0;
  local_1c = PTR_DAT_005d4cbc;
  local_14 = PTR_s_SiteSurvey__005d4cc4;
  _eval(&local_20,0,0,0);
  sleep(3);
  wl_wds_apscan_data(param_1);
  return;
}

