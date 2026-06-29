/* 
 * Function: ip_old_list_data 
 * Address: 0x47457c 
 * Callers:  
 * Callees: 0x40f5f4(httpd_cgi_ret), 0x413330(mem_malloc) 
 */

void ip_old_list_data(undefined4 param_1)

{
  char *__s;
  char *pcVar1;
  int iVar2;
  char local_78 [2];
  char local_76;
  
  __s = (char *)mem_malloc(0x100000);
  if (__s != (char *)0x0) {
    pcVar1 = (char *)nvram_get("ip_old_list");
    if (pcVar1 == (char *)0x0) {
      pcVar1 = "";
    }
    iVar2 = sprintf(__s,"{%s}",pcVar1);
    httpd_cgi_ret(param_1,__s,iVar2,8);
    return;
  }
  local_76 = '\0';
  local_78[0] = '{';
  local_78[1] = '}';
  httpd_cgi_ret(param_1,local_78,2,4);
  return;
}

