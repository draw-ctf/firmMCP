/* 
 * Function: macset_asp 
 * Address: 0x420604 
 * Callers:  
 * Callees: 0x40f5f4(httpd_cgi_ret), 0x42b6a4(jhl_gl_reset_timer), 0x42b92c(resmsg_get), 0x42b95c(save_variables) 
 */

void macset_asp(undefined4 param_1)

{
  int iVar1;
  undefined4 uVar2;
  undefined4 local_208;
  undefined4 local_204;
  undefined4 local_200;
  undefined4 local_1fc;
  undefined1 local_1f8;
  
  iVar1 = save_variables(param_1,0);
  if (iVar1 != 0) {
    iVar1 = save_variables();
    if (iVar1 != 0) {
      jhl_parm_commit();
      jhl_gl_reset_timer(100);
    }
    local_208 = 0x7465727b;
    local_1f8 = 0;
    local_204 = 0x6d2c303a;
    local_1fc = 0x7d276b6f;
    local_200 = 0x273a6773;
    httpd_cgi_ret(param_1,&local_208,0x10,4);
    return;
  }
  uVar2 = resmsg_get(param_1,1);
  iVar1 = sprintf((char *)&local_208,"{ret:1,msg:\'%s\'}",uVar2);
  httpd_cgi_ret(param_1,&local_208,iVar1,4);
  return;
}

