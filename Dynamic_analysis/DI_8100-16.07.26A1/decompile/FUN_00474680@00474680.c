/* 
 * Function: FUN_00474680 
 * Address: 0x474680 
 * Callers:  
 * Callees: 0x40cca0(httpd_get_parm) 
 */

void FUN_00474680(undefined4 param_1)

{
  undefined4 uVar1;
  
  uVar1 = httpd_get_parm(param_1,"ip_old");
  nvram_set("ip_old_list",uVar1);
  jhl_parm_commit();
                    /* WARNING: Could not recover jumptable at 0x004746ec. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  ip_old_list_data(param_1);
  return;
}

