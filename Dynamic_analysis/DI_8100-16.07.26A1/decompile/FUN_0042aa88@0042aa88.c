/* 
 * Function: FUN_0042aa88 
 * Address: 0x42aa88 
 * Callers:  
 * Callees: 0x40f5f4(httpd_cgi_ret), 0x41a8a4(get_wan_nvarms) 
 */

void FUN_0042aa88(undefined4 param_1)

{
  int iVar1;
  undefined4 uVar2;
  undefined4 uVar3;
  undefined4 uVar4;
  int iVar5;
  size_t __maxlen;
  char acStack_2820 [10240];
  
  memset(acStack_2820,0,0x2800);
  iVar1 = snprintf(acStack_2820,0x2800,"{");
  iVar5 = 0x27ff;
  if (iVar1 < 0x2800) {
    iVar5 = iVar1;
  }
  iVar1 = get_wan_nvarms(wan_parms,acStack_2820 + iVar5,0x2800 - iVar5);
  iVar5 = iVar5 + iVar1;
  __maxlen = -iVar5 + 0x2800;
  uVar2 = jhl_nv_get_def("putian_hotelname");
  uVar3 = jhl_nv_get_def("putian_doornum");
  uVar4 = jhl_nv_get_def("putian_phone");
  iVar1 = snprintf(acStack_2820 + iVar5,__maxlen,
                   "\"hotelname\":\"%s\",\"doornum\":\"%s\",\"phone\":\"%s\"}",uVar2,uVar3,uVar4);
  if ((int)__maxlen <= iVar1) {
    iVar1 = -iVar5 + 0x27ff;
  }
  httpd_cgi_ret(param_1,acStack_2820,iVar5 + iVar1,4);
  return;
}

