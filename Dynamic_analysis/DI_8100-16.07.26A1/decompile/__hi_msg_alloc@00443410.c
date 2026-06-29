/* 
 * Function: __hi_msg_alloc 
 * Address: 0x443410 
 * Callers: 0x4434d0(__hi_msg_add) 
 * Callees: 0x413330(mem_malloc) 
 */

void * __hi_msg_alloc(void)

{
  void *__s;
  
  __s = (void *)mem_malloc(0x210);
  memset(__s,0,0x210);
  return __s;
}

