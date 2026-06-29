/* 
 * Function: vpn_connect_asp 
 * Address: 0x46e7b0 
 * Callers:  
 * Callees: 0x40cca0(httpd_get_parm), 0x40f5f4(httpd_cgi_ret) 
 */

void vpn_connect_asp(undefined4 param_1)

{
  char *__s1;
  char *__nptr;
  int iVar1;
  int iVar2;
  undefined4 local_210;
  undefined4 local_20c;
  undefined4 local_208;
  undefined4 local_204;
  undefined4 local_200;
  undefined1 local_1fc;
  
  __s1 = (char *)httpd_get_parm(param_1,"act");
  __nptr = (char *)httpd_get_parm(param_1,"action_iface");
  if (__s1 != (char *)0x0) {
    iVar1 = atoi(__nptr);
    iVar2 = strcmp(__s1,"stop");
    if (iVar2 == 0) {
      jhl_vpnclient_stop(iVar1,"restart",strcmp);
    }
    else {
      iVar2 = strcmp(__s1,"restart");
      if (iVar2 != 0) goto LAB_0046e874;
      jhl_vpnclient_stop(iVar1);
      jhl_vpnclient_start_self(iVar1);
    }
    local_210 = 0x6572227b;
    local_1fc = 0;
    local_20c = 0x303a2274;
    local_208 = 0x736d222c;
    local_204 = 0x223a2267;
    local_200 = 0x7d226b6f;
    httpd_cgi_ret(param_1,&local_210,0x14,4);
    return;
  }
LAB_0046e874:
  local_210 = 0x6572227b;
  local_1fc = 0;
  local_20c = 0x303a2274;
  local_208 = 0x736d222c;
  local_204 = 0x223a2267;
  local_200 = 0x7d226b6f;
  httpd_cgi_ret(param_1,&local_210,0x14,4);
  return;
}

