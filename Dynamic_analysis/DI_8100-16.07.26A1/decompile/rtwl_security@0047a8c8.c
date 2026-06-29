/* 
 * Function: rtwl_security 
 * Address: 0x47a8c8 
 * Callers:  
 * Callees: 0x40f5f4(httpd_cgi_ret), 0x413330(mem_malloc), 0x479dfc(rtwl_security_buf) 
 */

void rtwl_security(undefined4 param_1,undefined4 param_2)

{
  int iVar1;
  undefined4 uVar2;
  char local_18 [2];
  char local_16;
  
  iVar1 = mem_malloc(50000);
  if (iVar1 != 0) {
    uVar2 = rtwl_security_buf(iVar1,50000,param_2);
    httpd_cgi_ret(param_1,iVar1,uVar2,8);
    return;
  }
  local_16 = '\0';
  local_18[0] = '{';
  local_18[1] = '}';
  httpd_cgi_ret(param_1,local_18,2,4);
  return;
}

