/* 
 * Function: dns_acc_data 
 * Address: 0x45d0cc 
 * Callers: 0x45d390(FUN_0045d390) 
 * Callees: 0x40f5f4(httpd_cgi_ret), 0x413330(mem_malloc) 
 */

void dns_acc_data(undefined4 param_1)

{
  char *__s;
  int iVar1;
  char local_1690 [5120];
  undefined2 local_290 [256];
  char local_90 [4];
  char local_8c [4];
  char local_88 [4];
  char local_84 [4];
  char local_80 [4];
  char local_7c [4];
  char local_78;
  
  __s = (char *)mem_malloc(0x2800);
  if (__s != (char *)0x0) {
    jhl_parm_get("dnsAcc",local_1690,0x1400);
    jhl_parm_get("dnsDef",local_290,0x200);
    if ((char)local_290[0] == '\0') {
      local_290[0] = 0x30;
    }
    if (local_1690[0] == '\0') {
      local_1690[0] = '\0';
    }
    iVar1 = sprintf(__s,"{\"def\":%s,\"all\":\"%s\" }",local_290,local_1690);
    httpd_cgi_ret(param_1,__s,iVar1,8);
    return;
  }
  local_88[0] = 'm';
  local_88[1] = 'e';
  local_88[2] = 'm';
  local_88[3] = '_';
  local_84[0] = 'm';
  local_84[1] = 'a';
  local_84[2] = 'l';
  local_84[3] = 'l';
  local_80[0] = 'o';
  local_80[1] = 'c';
  local_80[2] = ' ';
  local_80[3] = 'e';
  local_78 = '\0';
  local_8c[0] = 'r';
  local_8c[1] = '\"';
  local_8c[2] = ':';
  local_8c[3] = '\"';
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

