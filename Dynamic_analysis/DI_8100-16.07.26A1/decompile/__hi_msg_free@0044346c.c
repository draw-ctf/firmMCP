/* 
 * Function: __hi_msg_free 
 * Address: 0x44346c 
 * Callers: 0x4435a4(__hi_msg_del) 
 * Callees:  
 */

void __hi_msg_free(int param_1)

{
  if (param_1 != 0) {
    mem_free();
    return;
  }
  return;
}

