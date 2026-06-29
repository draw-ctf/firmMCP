/* 
 * Function: sq_file_del_fun 
 * Address: 0x44ffd8 
 * Callers: 0x450a9c(sq_asp) 
 * Callees:  
 */

undefined4 sq_file_del_fun(void)

{
  int iVar1;
  undefined4 uVar2;
  undefined4 local_408;
  undefined4 local_404;
  undefined4 local_400;
  undefined4 local_3fc;
  
  memset(&local_408,0,0x400);
  local_408 = 6;
  local_3fc = 2;
  local_404 = 0x14;
  iVar1 = jianhl_order_opt_fun(&local_408,0x14);
  uVar2 = 0xffffffff;
  if (iVar1 == 0) {
    uVar2 = local_400;
  }
  return uVar2;
}

