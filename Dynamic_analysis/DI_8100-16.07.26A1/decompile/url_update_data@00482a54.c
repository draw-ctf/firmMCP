/* 
 * Function: url_update_data 
 * Address: 0x482a54 
 * Callers:  
 * Callees: 0x40f5f4(httpd_cgi_ret), 0x413330(mem_malloc) 
 */

void url_update_data(undefined4 param_1)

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
  char local_104 [4];
  char local_100;
  
  __s = (char *)mem_malloc(0x2800);
  if (__s != (char *)0x0) {
    uVar1 = jhl_nv_get_def("url_update_en");
    uVar2 = jhl_nv_get_def("url_update_path");
    uVar3 = jhl_nv_get_def("url_modify_time");
    iVar4 = sprintf(__s,"{\"enable\":\"%s\",\"srv_path\":\"%s\",\"mod_time\":\"%s\"}",uVar1,uVar2,
                    uVar3);
    httpd_cgi_ret(param_1,__s,iVar4,8);
    return;
  }
  local_110[0] = 'm';
  local_110[1] = 'e';
  local_110[2] = 'm';
  local_110[3] = '_';
  local_100 = '\0';
  local_114[0] = 'r';
  local_114[1] = '\"';
  local_114[2] = ':';
  local_114[3] = '\"';
  local_10c[0] = 'm';
  local_10c[1] = 'a';
  local_10c[2] = 'l';
  local_10c[3] = 'l';
  local_108[0] = 'o';
  local_108[1] = 'c';
  local_108[2] = ' ';
  local_108[3] = 'e';
  local_118[0] = '{';
  local_118[1] = '\"';
  local_118[2] = 'e';
  local_118[3] = 'r';
  local_104[0] = 'r';
  local_104[1] = 'r';
  local_104[2] = '\"';
  local_104[3] = '}';
  httpd_cgi_ret(param_1,local_118,0x18,4);
  return;
}

