/* 
 * Function: wayos_guanggao_data 
 * Address: 0x46a26c 
 * Callers:  
 * Callees: 0x40f5f4(httpd_cgi_ret), 0x413330(mem_malloc) 
 */

void wayos_guanggao_data(int param_1)

{
  char *__s;
  undefined4 uVar1;
  undefined4 uVar2;
  undefined4 uVar3;
  char *pcVar4;
  int iVar5;
  undefined1 auStack_198 [128];
  char local_118 [4];
  char local_114 [4];
  char local_110 [4];
  char local_10c [4];
  char local_108 [4];
  char local_104 [2];
  char local_102;
  
  __s = (char *)mem_malloc(0xc800);
  if (__s != (char *)0x0) {
    sq_file_get_ssid_en(auStack_198,0x80);
    uVar1 = jhl_nv_get_def("guanggao_enable");
    uVar2 = jhl_nv_get_def("guanggao_id");
    uVar3 = jhl_nv_get_def("guanggao_name");
    pcVar4 = (char *)nvram_get("guanggao_domain");
    if (pcVar4 == (char *)0x0) {
      pcVar4 = "www.wayos.net";
    }
    iVar5 = sprintf(__s,
                    "{guanggao_enable:\'%s\',guanggao_id:\'%s\',guanggao_name:\'%s %s\',guanggao_domain:\'%s\'}"
                    ,uVar1,uVar2,uVar3,auStack_198,pcVar4);
    *(uint *)(param_1 + 0x14) = *(uint *)(param_1 + 0x14) | 0x8000;
    httpd_cgi_ret(param_1,__s,iVar5,8);
    return;
  }
  local_110[0] = 'm';
  local_110[1] = '_';
  local_110[2] = 'm';
  local_110[3] = 'a';
  local_10c[0] = 'l';
  local_10c[1] = 'l';
  local_10c[2] = 'o';
  local_10c[3] = 'c';
  local_102 = '\0';
  local_114[0] = ':';
  local_114[1] = '\'';
  local_114[2] = 'm';
  local_114[3] = 'e';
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

