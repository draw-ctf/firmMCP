/* 
 * Function: wan_connect_asp 
 * Address: 0x419e70 
 * Callers:  
 * Callees: 0x40cca0(httpd_get_parm), 0x40f5f4(httpd_cgi_ret) 
 */

void wan_connect_asp(undefined4 param_1)

{
  char *__s1;
  char *__nptr;
  int iVar1;
  int iVar2;
  undefined4 local_238;
  undefined4 local_234;
  undefined4 local_230;
  undefined4 local_22c;
  undefined4 local_228;
  undefined2 local_224;
  undefined1 local_222;
  char *local_38;
  char *local_34;
  undefined4 local_30;
  char *local_28;
  char *local_24;
  undefined4 local_20;
  
  __s1 = (char *)httpd_get_parm(param_1,"act");
  __nptr = (char *)httpd_get_parm(param_1,"action_iface");
  if (__s1 != (char *)0x0) {
    iVar1 = atoi(__nptr);
    iVar2 = jhl_get_wan_proto(iVar1);
    if (iVar2 == 2) {
      iVar1 = strcmp(__s1,"stop");
      if (iVar1 == 0) {
        local_38 = "dhcpc-release";
        local_30 = 0;
        local_34 = __nptr;
        _eval(&local_38,0,0,0);
      }
      else {
        iVar1 = strcmp(__s1,"restart");
        if (iVar1 != 0) goto LAB_00419f38;
        local_28 = "dhcpc-renew";
        local_20 = 0;
        local_24 = __nptr;
        _eval(&local_28,0,0,0);
      }
    }
    else {
      iVar2 = strcmp(__s1,"stop");
      if (iVar2 == 0) {
        jhl_stop_wan(iVar1);
      }
      else {
        iVar2 = strcmp(__s1,"restart");
        if (iVar2 != 0) goto LAB_00419f38;
        jhl_stop_wan(iVar1);
        jhl_wan_start(2,iVar1);
      }
    }
    local_238 = 0x6572227b;
    local_234 = 0x223a2274;
    local_22c = 0x2267736d;
    local_222 = 0;
    local_230 = 0x222c2230;
    local_228 = 0x6b6f223a;
    local_224 = 0x7d22;
    httpd_cgi_ret(param_1,&local_238,0x16,4);
    return;
  }
LAB_00419f38:
  local_238 = 0x6572227b;
  local_234 = 0x223a2274;
  local_22c = 0x2267736d;
  local_222 = 0;
  local_230 = 0x222c2230;
  local_228 = 0x6b6f223a;
  local_224 = 0x7d22;
  httpd_cgi_ret(param_1,&local_238,0x16,4);
  return;
}

