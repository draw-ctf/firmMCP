/* 
 * Function: qos_type_data 
 * Address: 0x461d40 
 * Callers: 0x461efc(qos_type_asp) 
 * Callees: 0x40f5f4(httpd_cgi_ret), 0x413330(mem_malloc) 
 */

void qos_type_data(undefined4 param_1)

{
  char *__s;
  char *pcVar1;
  char *pcVar2;
  int iVar3;
  char local_78 [4];
  char local_74 [4];
  char local_70 [4];
  char local_6c [4];
  char local_68 [4];
  char local_64 [2];
  char local_62;
  
  memset(local_78,0,100);
  __s = (char *)mem_malloc(0x100000);
  if (__s != (char *)0x0) {
    pcVar1 = (char *)nvram_get("qostypeAll");
    if ((pcVar1 == (char *)0x0) || (*pcVar1 == '\0')) {
      pcVar1 = "";
      pcVar2 = (char *)nvram_get("qostypeDef");
    }
    else {
      pcVar2 = (char *)nvram_get("qostypeDef");
    }
    if ((pcVar2 == (char *)0x0) || (*pcVar2 == '\0')) {
      pcVar2 = "2";
    }
    iVar3 = sprintf(__s,"{def:\'%s\',all:\'%s\' }",pcVar2,pcVar1);
    httpd_cgi_ret(param_1,__s,iVar3,8);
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

