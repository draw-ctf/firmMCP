/* 
 * Function: thdbase_data 
 * Address: 0x453028 
 * Callers: 0x45318c(thdbase_asp) 
 * Callees: 0x40f5f4(httpd_cgi_ret), 0x413330(mem_malloc) 
 */

void thdbase_data(undefined4 param_1)

{
  char *__s;
  undefined2 *puVar1;
  char *pcVar2;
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
    puVar1 = (undefined2 *)nvram_get("fbr_type");
    if (puVar1 == (undefined2 *)0x0) {
      puVar1 = &DAT_00584bf0;
    }
    pcVar2 = (char *)nvram_get("fbr_ips");
    if (pcVar2 == (char *)0x0) {
      pcVar2 = " ";
    }
    iVar3 = sprintf(__s,"{\"type\":%s,\"ips\":\"%s\",\"wayos_xq\":\"%d\"}",puVar1,pcVar2,0);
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

