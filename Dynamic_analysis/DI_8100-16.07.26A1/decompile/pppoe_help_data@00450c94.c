/* 
 * Function: pppoe_help_data 
 * Address: 0x450c94 
 * Callers:  
 * Callees: 0x40f5f4(httpd_cgi_ret) 
 */

void pppoe_help_data(undefined4 param_1)

{
  int iVar1;
  char acStack_c10 [2048];
  undefined2 local_410 [256];
  undefined4 local_210;
  undefined2 local_20c;
  
  jhl_parm_get("rzglLx",local_410,0x200);
  jhl_parm_get("router_name",&local_210,0x200);
  if ((char)local_210 == '\0') {
    local_20c = 0x4b;
    local_210 = 0x4e494c44;
  }
  if ((char)local_410[0] == '\0') {
    local_410[0] = 0x20;
  }
  iVar1 = sprintf(acStack_c10,"{rname:\'%s\',lx:\'%s\'}",&local_210,local_410);
  httpd_cgi_ret(param_1,acStack_c10,iVar1,4);
  return;
}

