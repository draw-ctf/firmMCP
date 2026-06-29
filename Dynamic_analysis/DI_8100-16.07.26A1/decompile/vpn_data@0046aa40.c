/* 
 * Function: vpn_data 
 * Address: 0x46aa40 
 * Callers:  
 * Callees: 0x40f5f4(httpd_cgi_ret), 0x413330(mem_malloc), 0x41a100(get_nvarms) 
 */

void vpn_data(undefined4 param_1)

{
  undefined1 *puVar1;
  int iVar2;
  int iVar3;
  char local_18 [2];
  char local_16;
  
  puVar1 = (undefined1 *)mem_malloc(0x2800);
  if (puVar1 != (undefined1 *)0x0) {
    *puVar1 = 0x7b;
    puVar1[1] = 0;
    iVar2 = get_nvarms(pptp_parms,puVar1 + 1,0x27ff);
    iVar2 = iVar2 + 1;
    iVar3 = get_nvarms(l2tp_parms,puVar1 + iVar2,0x2800 - iVar2);
    (puVar1 + iVar2 + iVar3 + -1)[1] = 0;
    puVar1[iVar2 + iVar3 + -1] = 0x7d;
    httpd_cgi_ret(param_1,puVar1,iVar2 + iVar3,8);
    return;
  }
  local_16 = '\0';
  local_18[0] = '{';
  local_18[1] = '}';
  httpd_cgi_ret(param_1,local_18,2,4);
  return;
}

