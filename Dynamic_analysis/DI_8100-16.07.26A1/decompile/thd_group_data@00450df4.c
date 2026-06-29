/* 
 * Function: thd_group_data 
 * Address: 0x450df4 
 * Callers: 0x451254(thd_group_asp) 
 * Callees: 0x40f5f4(httpd_cgi_ret), 0x413330(mem_malloc) 
 */

void thd_group_data(undefined4 param_1)

{
  char *__s;
  char *pcVar1;
  int iVar2;
  int iVar3;
  char local_78 [4];
  char local_74 [4];
  char local_70 [4];
  char local_6c [4];
  char local_68 [4];
  char local_64 [4];
  char local_60;
  
  __s = (char *)mem_malloc(0x2800);
  if (__s != (char *)0x0) {
    pcVar1 = (char *)nvram_get("thd_group");
    if (pcVar1 == (char *)0x0) {
      pcVar1 = "";
    }
    iVar2 = sprintf(__s,"{\"all\":\"%s\"",pcVar1);
    iVar3 = snprintf(__s + iVar2,0x2800 - iVar2,",\"thd_update\":\"0\"}");
    httpd_cgi_ret(param_1,__s,iVar2 + iVar3,8);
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

