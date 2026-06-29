/* 
 * Function: jianbin_exception_asp 
 * Address: 0x42a3b4 
 * Callers:  
 * Callees: 0x40cca0(httpd_get_parm) 
 */

void jianbin_exception_asp(undefined4 param_1)

{
  int iVar1;
  int iVar2;
  
  iVar1 = httpd_get_parm(param_1,&DAT_0057f798);
  iVar2 = httpd_get_parm(param_1,&DAT_00581594);
  if (iVar1 != 0) {
    nvram_set("jianbin_excep_dns",iVar1);
  }
  if (iVar2 != 0) {
    nvram_set("jianbin_excep_fips",iVar2);
  }
  jhl_parm_commit();
  start_jianbin_exception();
                    /* WARNING: Could not recover jumptable at 0x0042a488. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  jianbin_exception_data(param_1);
  return;
}

