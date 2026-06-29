/* 
 * Function: FUN_0042073c 
 * Address: 0x42073c 
 * Callers:  
 * Callees: 0x40f5f4(httpd_cgi_ret), 0x413330(mem_malloc), 0x41a100(get_nvarms) 
 */

void FUN_0042073c(undefined4 param_1)

{
  undefined1 *puVar1;
  int iVar2;
  char local_30 [2];
  char local_2e;
  undefined *local_28;
  undefined *local_24;
  undefined *local_20;
  undefined *local_1c;
  undefined *local_18;
  
  local_28 = PTR_s_wait_time_005d44f0;
  local_18 = PTR_s__005d4500;
  local_24 = PTR_s_wan_speed_005d44f4;
  local_20 = PTR_s_menu_lst_005d44f8;
  local_1c = PTR_s__005d44fc;
  puVar1 = (undefined1 *)mem_malloc(0x400);
  if (puVar1 != (undefined1 *)0x0) {
    puVar1[1] = 0;
    *puVar1 = 0x7b;
    iVar2 = get_nvarms(&local_28,puVar1 + 1,0x3ff);
    puVar1[iVar2] = 0x7d;
    (puVar1 + iVar2)[1] = 0;
    httpd_cgi_ret(param_1,puVar1,iVar2 + 1,8);
    return;
  }
  local_2e = '\0';
  local_30[0] = '{';
  local_30[1] = '}';
  httpd_cgi_ret(param_1,local_30,2,4);
  return;
}

