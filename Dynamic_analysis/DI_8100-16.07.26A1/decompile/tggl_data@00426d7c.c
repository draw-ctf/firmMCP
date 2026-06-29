/* 
 * Function: tggl_data 
 * Address: 0x426d7c 
 * Callers: 0x426ee4(tggl_asp) 
 * Callees: 0x40f5f4(httpd_cgi_ret), 0x413330(mem_malloc), 0x426b98(tgfiles_buf) 
 */

void tggl_data(undefined4 param_1)

{
  char *__s;
  char *pcVar1;
  undefined4 uVar2;
  int iVar3;
  undefined1 auStack_478 [1024];
  char local_78 [4];
  char local_74 [4];
  char local_70 [4];
  char local_6c [4];
  char local_68 [4];
  char local_64 [4];
  char local_60;
  
  __s = (char *)mem_malloc(0x4f10);
  if (__s != (char *)0x0) {
    pcVar1 = (char *)nvram_get("tgAll");
    if (pcVar1 == (char *)0x0) {
      pcVar1 = " ";
    }
    tgfiles_buf(auStack_478);
    uVar2 = jhl_nv_get_def("msg_mode");
    iVar3 = sprintf(__s,"{\"mode\":\"%s\",\"files\":%s,\"all\":\"%s\" }",uVar2,auStack_478,pcVar1);
    httpd_cgi_ret(param_1,__s,iVar3,8);
    return;
  }
  local_70[0] = 'm';
  local_70[1] = 'e';
  local_70[2] = 'm';
  local_70[3] = '_';
  local_60 = '\0';
  local_74[0] = 'r';
  local_74[1] = '\"';
  local_74[2] = ':';
  local_74[3] = '\"';
  local_6c[0] = 'm';
  local_6c[1] = 'a';
  local_6c[2] = 'l';
  local_6c[3] = 'l';
  local_68[0] = 'o';
  local_68[1] = 'c';
  local_68[2] = ' ';
  local_68[3] = 'e';
  local_78[0] = '{';
  local_78[1] = '\"';
  local_78[2] = 'e';
  local_78[3] = 'r';
  local_64[0] = 'r';
  local_64[1] = 'r';
  local_64[2] = '\"';
  local_64[3] = '}';
  httpd_cgi_ret(param_1,local_78,0x18,4);
  return;
}

