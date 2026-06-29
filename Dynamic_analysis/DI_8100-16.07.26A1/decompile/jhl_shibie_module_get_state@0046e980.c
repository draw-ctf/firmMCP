/* 
 * Function: jhl_shibie_module_get_state 
 * Address: 0x46e980 
 * Callers: 0x46ea04(public3_js) 
 * Callees:  
 */

undefined4 jhl_shibie_module_get_state(void)

{
  int iVar1;
  undefined4 uVar2;
  undefined4 local_408;
  undefined4 local_404;
  undefined4 local_3fc;
  undefined4 local_3f8;
  
  memset(&local_408,0,0x400);
  local_408 = 0x22;
  local_3fc = 0xf;
  local_404 = 0x14;
  iVar1 = jianhl_order_opt_fun(&local_408,0x14);
  uVar2 = 0xffffffff;
  if (iVar1 == 0) {
    uVar2 = local_3f8;
  }
  return uVar2;
}

