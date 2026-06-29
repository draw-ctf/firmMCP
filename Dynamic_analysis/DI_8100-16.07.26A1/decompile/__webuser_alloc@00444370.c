/* 
 * Function: __webuser_alloc 
 * Address: 0x444370 
 * Callers: 0x44447c(FUN_0044447c), 0x4449d8(FUN_004449d8) 
 * Callees: 0x413330(mem_malloc) 
 */

void * __webuser_alloc(void)

{
  void *__s;
  
  __s = (void *)mem_malloc(0xa4);
  memset(__s,0,0xa4);
  return __s;
}

