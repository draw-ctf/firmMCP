/* 
 * Function: acc_data 
 * Address: 0x460184 
 * Callers: 0x460324(acc_asp) 
 * Callees: 0x40f5f4(httpd_cgi_ret), 0x413330(mem_malloc) 
 */

void acc_data(undefined4 param_1)

{
  char *__s;
  char *pcVar1;
  char *pcVar2;
  int iVar3;
  char local_90 [4];
  char local_8c [4];
  char local_88 [4];
  char local_84 [4];
  char local_80 [4];
  char local_7c [4];
  char local_78;
  
  __s = (char *)mem_malloc(0x100000);
  if (__s != (char *)0x0) {
    pcVar1 = (char *)nvram_get("accAll");
    if ((pcVar1 == (char *)0x0) || (*pcVar1 == '\0')) {
      pcVar1 = "";
      pcVar2 = (char *)nvram_get("accAct");
    }
    else {
      pcVar2 = (char *)nvram_get("accAct");
    }
    if ((pcVar2 == (char *)0x0) || (*pcVar2 == '\0')) {
      pcVar2 = "off";
    }
    iVar3 = sprintf(__s,"{\"def\":\"%s\",\"all\":\"%s\" }",pcVar2,pcVar1);
    httpd_cgi_ret(param_1,__s,iVar3,8);
    return;
  }
  local_88[0] = 'm';
  local_88[1] = 'e';
  local_88[2] = 'm';
  local_88[3] = '_';
  local_78 = '\0';
  local_8c[0] = 'r';
  local_8c[1] = '\"';
  local_8c[2] = ':';
  local_8c[3] = '\"';
  local_84[0] = 'm';
  local_84[1] = 'a';
  local_84[2] = 'l';
  local_84[3] = 'l';
  local_80[0] = 'o';
  local_80[1] = 'c';
  local_80[2] = ' ';
  local_80[3] = 'e';
  local_90[0] = '{';
  local_90[1] = '\"';
  local_90[2] = 'e';
  local_90[3] = 'r';
  local_7c[0] = 'r';
  local_7c[1] = 'r';
  local_7c[2] = '\"';
  local_7c[3] = '}';
  httpd_cgi_ret(param_1,local_90,0x18,4);
  return;
}

