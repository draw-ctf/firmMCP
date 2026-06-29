/* 
 * Function: vpn_state_data 
 * Address: 0x46e698 
 * Callers:  
 * Callees: 0x40f5f4(httpd_cgi_ret), 0x413330(mem_malloc), 0x46dcdc(get_vpn_state) 
 */

void vpn_state_data(undefined4 param_1)

{
  undefined1 *puVar1;
  int iVar2;
  char local_18 [2];
  char local_16;
  
  puVar1 = (undefined1 *)mem_malloc(0x19000);
  if (puVar1 != (undefined1 *)0x0) {
    *puVar1 = 0x7b;
    puVar1[1] = 0;
    iVar2 = get_vpn_state(puVar1 + 1,0x18fff);
    puVar1[iVar2] = 0x7d;
    (puVar1 + iVar2)[1] = 0;
    httpd_cgi_ret(param_1,puVar1,iVar2 + 1,8);
    return;
  }
  local_16 = '\0';
  local_18[0] = '{';
  local_18[1] = '}';
  httpd_cgi_ret(param_1,local_18,2,4);
  return;
}

