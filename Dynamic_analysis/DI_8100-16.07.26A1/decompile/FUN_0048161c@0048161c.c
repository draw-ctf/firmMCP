/* 
 * Function: FUN_0048161c 
 * Address: 0x48161c 
 * Callers:  
 * Callees: 0x40f5f4(httpd_cgi_ret), 0x413330(mem_malloc) 
 */

void FUN_0048161c(undefined4 param_1)

{
  char *__s;
  undefined4 uVar1;
  undefined4 uVar2;
  undefined4 uVar3;
  int iVar4;
  char local_80 [4];
  char local_7c [4];
  char local_78 [4];
  char local_74 [4];
  char local_70 [4];
  char local_6c [2];
  char local_6a;
  
  __s = (char *)mem_malloc(0x2800);
  if (__s != (char *)0x0) {
    uVar1 = jhl_nv_get_def("urlAct");
    uVar2 = jhl_nv_get_def("urlto");
    uVar3 = jhl_nv_get_def("urltoz");
    iVar4 = sprintf(__s,"{def:\'%s\',tiao:\'%s\',tiaozhuan:\'%s\' }",uVar1,uVar2,uVar3);
    httpd_cgi_ret(param_1,__s,iVar4,8);
    return;
  }
  local_78[0] = 'm';
  local_78[1] = '_';
  local_78[2] = 'm';
  local_78[3] = 'a';
  local_6a = '\0';
  local_7c[0] = ':';
  local_7c[1] = '\'';
  local_7c[2] = 'm';
  local_7c[3] = 'e';
  local_74[0] = 'l';
  local_74[1] = 'l';
  local_74[2] = 'o';
  local_74[3] = 'c';
  local_70[0] = ' ';
  local_70[1] = 'e';
  local_70[2] = 'r';
  local_70[3] = 'r';
  local_80[0] = '{';
  local_80[1] = 'e';
  local_80[2] = 'r';
  local_80[3] = 'r';
  local_6c[0] = '\'';
  local_6c[1] = '}';
  httpd_cgi_ret(param_1,local_80,0x16,4);
  return;
}

