/* 
 * Function: shibie_fbr_check_data 
 * Address: 0x46a568 
 * Callers:  
 * Callees: 0x40f5f4(httpd_cgi_ret), 0x413330(mem_malloc) 
 */

void shibie_fbr_check_data(undefined4 param_1)

{
  char *__s;
  undefined4 uVar1;
  undefined4 uVar2;
  undefined4 uVar3;
  int iVar4;
  char local_118 [4];
  char local_114 [4];
  char local_110 [4];
  char local_10c [4];
  char local_108 [4];
  char local_104 [2];
  char local_102;
  
  __s = (char *)mem_malloc(0x2800);
  if (__s != (char *)0x0) {
    uVar1 = jhl_nv_get_def("shibie_fbr_check_en5");
    uVar2 = jhl_nv_get_def("shibie_fbr_check_path5");
    uVar3 = jhl_nv_get_def("shibie_fbr_modify_time");
    iVar4 = sprintf(__s,"{enable:\'%s\',srv_path:\'%s\',mod_time:\'%s\'}",uVar1,uVar2,uVar3);
    httpd_cgi_ret(param_1,__s,iVar4,8);
    return;
  }
  local_110[0] = 'm';
  local_110[1] = '_';
  local_110[2] = 'm';
  local_110[3] = 'a';
  local_102 = '\0';
  local_114[0] = ':';
  local_114[1] = '\'';
  local_114[2] = 'm';
  local_114[3] = 'e';
  local_10c[0] = 'l';
  local_10c[1] = 'l';
  local_10c[2] = 'o';
  local_10c[3] = 'c';
  local_108[0] = ' ';
  local_108[1] = 'e';
  local_108[2] = 'r';
  local_108[3] = 'r';
  local_118[0] = '{';
  local_118[1] = 'e';
  local_118[2] = 'r';
  local_118[3] = 'r';
  local_104[0] = '\'';
  local_104[1] = '}';
  httpd_cgi_ret(param_1,local_118,0x16,4);
  return;
}

