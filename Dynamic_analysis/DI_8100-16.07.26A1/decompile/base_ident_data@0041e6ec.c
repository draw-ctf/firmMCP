/* 
 * Function: base_ident_data 
 * Address: 0x41e6ec 
 * Callers:  
 * Callees: 0x40f5f4(httpd_cgi_ret), 0x41a100(get_nvarms) 
 */

void base_ident_data(undefined4 param_1)

{
  int iVar1;
  undefined4 uVar2;
  undefined4 uVar3;
  int iVar4;
  undefined2 local_818;
  undefined1 auStack_816 [2046];
  
  local_818 = 0x7b;
  iVar1 = get_nvarms(base_ident_nvarms,(int)&local_818 + 1,0x7ff);
  uVar2 = jhl_nv_get_def("h323_enable");
  uVar3 = jhl_nv_get_def("sip_enable");
  iVar4 = sprintf((char *)((int)&local_818 + iVar1 + 1),"H323_en:\'%s\',sip_en:\'%s\'",uVar2,uVar3);
  iVar4 = iVar1 + 1 + iVar4;
  *(undefined1 *)((int)&local_818 + iVar4) = 0x7d;
  auStack_816[iVar4 + -1] = 0;
  httpd_cgi_ret(param_1,&local_818,iVar4 + 1,4);
  return;
}

