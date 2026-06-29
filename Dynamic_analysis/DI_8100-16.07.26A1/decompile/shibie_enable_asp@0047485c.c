/* 
 * Function: shibie_enable_asp 
 * Address: 0x47485c 
 * Callers:  
 * Callees: 0x40cca0(httpd_get_parm) 
 */

void shibie_enable_asp(undefined4 param_1)

{
  httpd_get_parm(param_1,"shibie");
                    /* WARNING: Could not recover jumptable at 0x004748a0. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  shibie_enable_data(param_1);
  return;
}

