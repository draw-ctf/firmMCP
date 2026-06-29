/* 
 * Function: ovpn_asp 
 * Address: 0x425620 
 * Callers:  
 * Callees: 0x40f5f4(httpd_cgi_ret), 0x417ce8(exec_service_asp), 0x42b92c(resmsg_get), 0x42b95c(save_variables) 
 */

void ovpn_asp(undefined4 param_1)

{
  int iVar1;
  undefined4 uVar2;
  char acStack_208 [512];
  
  iVar1 = save_variables(param_1,0);
  if (iVar1 != 0) {
    iVar1 = save_variables();
    if (iVar1 != 0) {
      jhl_parm_commit();
    }
    jhl_setwanxx();
    exec_service_asp(param_1);
    return;
  }
  uVar2 = resmsg_get(param_1,1);
  iVar1 = sprintf(acStack_208,"{\"ret\":1,\"msg\":\"%s\"}",uVar2);
  httpd_cgi_ret(param_1,acStack_208,iVar1,4);
  return;
}

