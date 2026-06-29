/* 
 * Function: group_data 
 * Address: 0x446e24 
 * Callers: 0x4471bc(FUN_004471bc) 
 * Callees: 0x40f5f4(httpd_cgi_ret), 0x413330(mem_malloc) 
 */

void group_data(undefined4 param_1)

{
  char *__s;
  char *pcVar1;
  int iVar2;
  char local_78 [4];
  char local_74 [4];
  char local_70 [4];
  char local_6c [4];
  char local_68 [4];
  char local_64 [2];
  char local_62;
  
  __s = (char *)mem_malloc(0x2800);
  if (__s != (char *)0x0) {
    pcVar1 = (char *)nvram_get("group");
    if (pcVar1 == (char *)0x0) {
      pcVar1 = "";
    }
    iVar2 = sprintf(__s,"{all:\'%s\' }",pcVar1);
    httpd_cgi_ret(param_1,__s,iVar2,8);
    return;
  }
  local_70[0] = 'm';
  local_70[1] = '_';
  local_70[2] = 'm';
  local_70[3] = 'a';
  local_62 = '\0';
  local_74[0] = ':';
  local_74[1] = '\'';
  local_74[2] = 'm';
  local_74[3] = 'e';
  local_6c[0] = 'l';
  local_6c[1] = 'l';
  local_6c[2] = 'o';
  local_6c[3] = 'c';
  local_68[0] = ' ';
  local_68[1] = 'e';
  local_68[2] = 'r';
  local_68[3] = 'r';
  local_78[0] = '{';
  local_78[1] = 'e';
  local_78[2] = 'r';
  local_78[3] = 'r';
  local_64[0] = '\'';
  local_64[1] = '}';
  httpd_cgi_ret(param_1,local_78,0x16,4);
  return;
}

