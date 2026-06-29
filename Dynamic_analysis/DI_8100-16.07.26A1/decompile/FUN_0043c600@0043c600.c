/* 
 * Function: FUN_0043c600 
 * Address: 0x43c600 
 * Callers:  
 * Callees: 0x40cca0(httpd_get_parm) 
 */

void FUN_0043c600(undefined4 param_1)

{
  undefined4 uVar1;
  char *__nptr;
  int iVar2;
  char acStack_d0 [184];
  
  __nptr = (char *)httpd_get_parm(param_1,"sq_limit_user_num");
  if (__nptr != (char *)0x0) {
    nvram_set("sq_limit_user_num",__nptr);
    iVar2 = atoi(__nptr);
    jhl_sq_limit_user_num_set(iVar2);
    jhl_parm_commit();
  }
  uVar1 = jhl_nv_get_def("sq_limit_user_num");
  iVar2 = sprintf(acStack_d0,"{sq_limit_user_num:\'%s\'}",uVar1);
  httpd_cgi_ret(param_1,acStack_d0,iVar2,4);
  return;
}

