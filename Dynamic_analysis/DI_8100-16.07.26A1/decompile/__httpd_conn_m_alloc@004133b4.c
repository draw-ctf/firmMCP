/* 
 * Function: __httpd_conn_m_alloc 
 * Address: 0x4133b4 
 * Callers: 0x413438(httpd_conn_add) 
 * Callees: 0x413330(mem_malloc) 
 */

void * __httpd_conn_m_alloc(void)

{
  void *__s;
  
  __s = (void *)mem_malloc(0x1a360);
  memset(__s,0,0x1a360);
  *(undefined4 *)((int)__s + 8) = 0;
  *(undefined4 *)((int)__s + 0xc) = 0;
  init_timer((int)__s + 0x19290);
  return __s;
}

