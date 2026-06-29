/* 
 * Function: hictlist_show_data 
 * Address: 0x435704 
 * Callers: 0x435780(FUN_00435780) 
 * Callees: 0x40f5f4(httpd_cgi_ret) 
 */

void hictlist_show_data(undefined4 param_1)

{
  undefined4 uVar1;
  int iVar2;
  char acStack_108 [256];
  
  uVar1 = jhl_nv_get_def("hictlist_show_enable");
  iVar2 = sprintf(acStack_108,"{enable:\'%s\'}",uVar1);
  httpd_cgi_ret(param_1,acStack_108,iVar2,4);
  return;
}

