/* 
 * Function: mr_list_data 
 * Address: 0x4654b0 
 * Callers:  
 * Callees: 0x40f5f4(httpd_cgi_ret), 0x413330(mem_malloc) 
 */

void mr_list_data(undefined4 param_1)

{
  undefined1 *puVar1;
  int iVar2;
  undefined4 local_18 [2];
  
  puVar1 = (undefined1 *)mem_malloc(0x19000);
  if (puVar1 != (undefined1 *)0x0) {
    puVar1[1] = 0;
    *puVar1 = 0x5b;
    iVar2 = cgi_signal_to_kernel(10,5,0x9e20,40000,puVar1 + 1,0x18fff,mr_list_get);
    iVar2 = iVar2 - (uint)(0 < iVar2);
    (puVar1 + iVar2 + 1)[1] = 0;
    puVar1[iVar2 + 1] = 0x5d;
    httpd_cgi_ret(param_1,puVar1,iVar2 + 2,8);
    return;
  }
  local_18[0] = 0x5d205b;
  httpd_cgi_ret(param_1,local_18,3,4);
  return;
}

