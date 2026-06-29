/* 
 * Function: defaults_asp 
 * Address: 0x442850 
 * Callers:  
 * Callees: 0x40cca0(httpd_get_parm), 0x40f5f4(httpd_cgi_ret), 0x42b7d4(jhl_gl_all_act_timer) 
 */

void defaults_asp(undefined4 param_1)

{
  char *__nptr;
  int iVar1;
  undefined *puVar2;
  char acStack_210 [512];
  
  __nptr = (char *)httpd_get_parm(param_1,"mode");
  if (__nptr == (char *)0x0) {
    __nptr = "1";
  }
  iVar1 = atoi(__nptr);
  if (iVar1 - 1U < 2) {
    jhl_gl_all_act_timer(200,defaults_asp_timer_fun,iVar1);
    puVar2 = &DAT_00584608;
    if (iVar1 != 1) {
      puVar2 = &DAT_0058461c;
    }
    sprintf(acStack_210,"/upgrade_info.htm?msg=%s",puVar2);
    httpd_cgi_ret(param_1,acStack_210,0,2);
    return;
  }
  iVar1 = sprintf(acStack_210,&DAT_00580454,"mode err");
  httpd_cgi_ret(param_1,acStack_210,iVar1,4);
  return;
}

