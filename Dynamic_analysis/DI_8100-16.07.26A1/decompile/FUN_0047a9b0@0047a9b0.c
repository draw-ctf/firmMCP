/* 
 * Function: FUN_0047a9b0 
 * Address: 0x47a9b0 
 * Callers:  
 * Callees: 0x40cca0(httpd_get_parm) 
 */

void FUN_0047a9b0(undefined4 param_1)

{
  char *__nptr;
  int iVar1;
  
  __nptr = (char *)httpd_get_parm(param_1,&DAT_0058a33c);
  if (__nptr != (char *)0x0) {
    iVar1 = atoi(__nptr);
                    /* WARNING: Could not recover jumptable at 0x0047aa0c. Too many branches */
                    /* WARNING: Treating indirect jump as call */
    rtwl_security(param_1,iVar1);
    return;
  }
  iVar1 = atoi("0");
                    /* WARNING: Could not recover jumptable at 0x0047aa3c. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  rtwl_security(param_1,iVar1);
  return;
}

