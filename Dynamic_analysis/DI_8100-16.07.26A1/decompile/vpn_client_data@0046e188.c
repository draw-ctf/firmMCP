/* 
 * Function: vpn_client_data 
 * Address: 0x46e188 
 * Callers: 0x46e300(vpn_client_asp) 
 * Callees: 0x40f5f4(httpd_cgi_ret), 0x413330(mem_malloc), 0x4322b4(get_wans_data), 0x46dad0(get_vpn_nvarms) 
 */

void vpn_client_data(undefined4 param_1)

{
  undefined1 *puVar1;
  int iVar2;
  undefined4 *puVar3;
  int iVar4;
  char local_20 [2];
  char local_1e;
  
  puVar1 = (undefined1 *)mem_malloc(0x19000);
  if (puVar1 != (undefined1 *)0x0) {
    *puVar1 = 0x7b;
    puVar1[1] = 0;
    iVar2 = get_vpn_nvarms(vpn_parms,puVar1 + 1,0x18fff);
    puVar3 = (undefined4 *)(puVar1 + iVar2 + 1);
    iVar2 = iVar2 + 0xc;
    *puVar3 = 0x6e617722;
    puVar3[1] = 0x6c615f73;
    puVar3[2] = 0x3a226c;
    iVar4 = get_wans_data(puVar1 + iVar2,0x19000 - iVar2);
    puVar1[iVar2 + iVar4] = 0x7d;
    (puVar1 + iVar2 + iVar4)[1] = 0;
    httpd_cgi_ret(param_1,puVar1,iVar2 + iVar4 + 1,8);
    return;
  }
  local_1e = '\0';
  local_20[0] = '{';
  local_20[1] = '}';
  httpd_cgi_ret(param_1,local_20,2,4);
  return;
}

