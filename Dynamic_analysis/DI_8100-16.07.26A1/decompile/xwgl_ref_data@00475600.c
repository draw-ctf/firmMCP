/* 
 * Function: xwgl_ref_data 
 * Address: 0x475600 
 * Callers: 0x47598c(xwgl_ref_asp) 
 * Callees: 0x40f5f4(httpd_cgi_ret), 0x413330(mem_malloc) 
 */

void xwgl_ref_data(undefined4 param_1)

{
  char *__s;
  char *pcVar1;
  char *pcVar2;
  int iVar3;
  int iVar4;
  char local_58 [2];
  char local_56;
  
  __s = (char *)mem_malloc(0x100000);
  if (__s != (char *)0x0) {
    pcVar1 = (char *)nvram_get("xwgl_def");
    if (pcVar1 == (char *)0x0) {
      pcVar1 = "1";
    }
    pcVar2 = (char *)nvram_get("xwgl_all");
    if (pcVar2 == (char *)0x0) {
      pcVar2 = " ";
    }
    iVar3 = snprintf(__s,0x100000,"{\"def\":\"%s\",\"all\":\"%s\"}",pcVar1,pcVar2);
    iVar4 = 0xfffff;
    if (iVar3 < 0x100000) {
      iVar4 = iVar3;
    }
    httpd_cgi_ret(param_1,__s,iVar4,8);
    return;
  }
  local_56 = '\0';
  local_58[0] = '{';
  local_58[1] = '}';
  httpd_cgi_ret(param_1,local_58,2,4);
  return;
}

