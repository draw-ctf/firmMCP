/* 
 * Function: sq_limit_user_num_data 
 * Address: 0x43c584 
 * Callers:  
 * Callees: 0x40f5f4(httpd_cgi_ret) 
 */

void sq_limit_user_num_data(undefined4 param_1)

{
  undefined4 uVar1;
  int iVar2;
  char acStack_d0 [200];
  
  uVar1 = jhl_nv_get_def("sq_limit_user_num");
  iVar2 = sprintf(acStack_d0,"{sq_limit_user_num:\'%s\'}",uVar1);
  httpd_cgi_ret(param_1,acStack_d0,iVar2,4);
  return;
}

