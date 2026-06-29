/* 
 * Function: getinfo 
 * Address: 0x42e1fc 
 * Callers:  
 * Callees: 0x40cca0(httpd_get_parm), 0x40cef8(httpd_send_data_alloc) 
 */

undefined4 getinfo(undefined4 param_1)

{
  char *__s;
  size_t sVar1;
  
  __s = (char *)httpd_get_parm(param_1,"msg");
  if (__s != (char *)0x0) {
    sVar1 = strlen(__s);
    httpd_send_data_alloc(param_1,__s,sVar1);
  }
  return 0;
}

