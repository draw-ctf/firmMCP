/* 
 * Function: FUN_00445bb4 
 * Address: 0x445bb4 
 * Callers:  
 * Callees: 0x40f5f4(httpd_cgi_ret), 0x413330(mem_malloc) 
 */

void FUN_00445bb4(undefined4 param_1)

{
  int iVar1;
  undefined4 uVar2;
  char local_410 [4];
  char local_40c [4];
  char local_408 [4];
  char local_404 [4];
  char local_400 [4];
  char local_3fc [2];
  char local_3fa;
  
  iVar1 = mem_malloc(0x800);
  if (iVar1 != 0) {
    uVar2 = miitool_data_buf(iVar1,0x800);
    httpd_cgi_ret(param_1,iVar1,uVar2,8);
    return;
  }
  local_408[0] = 'm';
  local_408[1] = '_';
  local_408[2] = 'm';
  local_408[3] = 'a';
  local_404[0] = 'l';
  local_404[1] = 'l';
  local_404[2] = 'o';
  local_404[3] = 'c';
  local_3fa = '\0';
  local_40c[0] = ':';
  local_40c[1] = '\'';
  local_40c[2] = 'm';
  local_40c[3] = 'e';
  local_400[0] = ' ';
  local_400[1] = 'e';
  local_400[2] = 'r';
  local_400[3] = 'r';
  local_410[0] = '{';
  local_410[1] = 'e';
  local_410[2] = 'r';
  local_410[3] = 'r';
  local_3fc[0] = '\'';
  local_3fc[1] = '}';
  httpd_cgi_ret(param_1,local_410,0x16,4);
  return;
}

