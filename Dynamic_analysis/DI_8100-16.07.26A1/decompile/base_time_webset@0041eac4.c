/* 
 * Function: base_time_webset 
 * Address: 0x41eac4 
 * Callers: 0x4835f8(shut_set_asp) 
 * Callees: 0x41b77c(jhl_web_save_parms) 
 */

bool base_time_webset(undefined4 param_1)

{
  int iVar1;
  
  iVar1 = jhl_web_save_parms(param_1,base_time_nvarms,1);
  return iVar1 != 0;
}

