/* 
 * Function: wayos_guanggao_asp 
 * Address: 0x46a438 
 * Callers:  
 * Callees: 0x40cca0(httpd_get_parm), 0x4178b0(exec_service) 
 */

void wayos_guanggao_asp(undefined4 param_1)

{
  int iVar1;
  int iVar2;
  int iVar3;
  
  iVar1 = httpd_get_parm(param_1,"guanggao_enable");
  iVar2 = httpd_get_parm(param_1,"guanggao_id");
  iVar3 = httpd_get_parm(param_1,"guanggao_domain");
  if (iVar1 != 0) {
    nvram_set("guanggao_enable",iVar1);
  }
  if (iVar2 != 0) {
    nvram_set("guanggao_id",iVar2);
  }
  if (iVar3 != 0) {
    nvram_set("guanggao_domain",iVar3);
  }
  exec_service("wysgg-restart");
  jhl_parm_commit_real();
                    /* WARNING: Could not recover jumptable at 0x0046a560. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  wayos_guanggao_data(param_1);
  return;
}

