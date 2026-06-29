/* 
 * Function: base_exec_service_asp 
 * Address: 0x41fe9c 
 * Callers:  
 * Callees: 0x40cca0(httpd_get_parm), 0x40f5f4(httpd_cgi_ret), 0x417ce8(exec_service_asp), 0x42b92c(resmsg_get), 0x42b95c(save_variables) 
 */

void base_exec_service_asp(undefined4 param_1)

{
  int iVar1;
  char *__s1;
  undefined4 uVar2;
  char acStack_210 [512];
  
  iVar1 = save_variables(param_1,0);
  if (iVar1 == 0) {
    uVar2 = resmsg_get();
    iVar1 = sprintf(acStack_210,"{\"ret\":1,\"msg\":\"%s\"}",uVar2);
    httpd_cgi_ret(param_1,acStack_210,iVar1,4);
    return;
  }
  iVar1 = save_variables(param_1,1);
  if (iVar1 != 0) {
    jhl_parm_commit();
  }
  __s1 = (char *)httpd_get_parm(param_1,"time_type");
  if (__s1 != (char *)0x0) {
    if (*__s1 != '\0') {
      nvram_set("time_type",__s1);
      jhl_parm_commit();
    }
    iVar1 = strcmp(__s1,"hand");
    if ((iVar1 == 0) && (iVar1 = httpd_get_parm(param_1,"time_string"), iVar1 != 0)) {
      uVar2 = J_atoi(iVar1);
      set_systime(uVar2);
      exec_service_asp(param_1);
      return;
    }
  }
  exec_service_asp(param_1);
  return;
}

