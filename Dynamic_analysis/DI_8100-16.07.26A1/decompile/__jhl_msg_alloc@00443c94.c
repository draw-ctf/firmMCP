/* 
 * Function: __jhl_msg_alloc 
 * Address: 0x443c94 
 * Callers: 0x443d78(FUN_00443d78) 
 * Callees: 0x413330(mem_malloc) 
 */

void * __jhl_msg_alloc(int param_1)

{
  void *__s;
  
  __s = (void *)mem_malloc(param_1 + 0x18U);
  if (__s != (void *)0x0) {
    memset(__s,0,param_1 + 0x18U);
    *(short *)((int)__s + 0x12) = (short)param_1;
  }
  return __s;
}

