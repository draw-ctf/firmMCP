/* 
 * Function: nat_base_asp 
 * Address: 0x42145c 
 * Callers:  
 * Callees: 0x40f5f4(httpd_cgi_ret), 0x417ce8(exec_service_asp), 0x42b92c(resmsg_get), 0x42b95c(save_variables) 
 */

void nat_base_asp(undefined4 param_1)

{
  int iVar1;
  undefined4 uVar2;
  undefined4 local_208;
  undefined4 local_204;
  undefined4 local_200;
  undefined4 local_1fc;
  undefined4 local_1f8;
  undefined1 local_1f4;
  
  iVar1 = save_variables(param_1,0);
  if (iVar1 != 0) {
    save_variables();
    jhl_parm_commit();
    exec_service_asp(param_1);
    local_208 = 0x6572227b;
    local_204 = 0x303a2274;
    local_1fc = 0x223a2267;
    local_1f8 = 0x7d226b6f;
    local_1f4 = 0;
    local_200 = 0x736d222c;
    httpd_cgi_ret(param_1,&local_208,0x14,4);
    return;
  }
  uVar2 = resmsg_get(param_1,1);
  iVar1 = sprintf((char *)&local_208,"{\"ret\":1,\"msg\":\"%s\"}",uVar2);
  httpd_cgi_ret(param_1,&local_208,iVar1,4);
  return;
}

