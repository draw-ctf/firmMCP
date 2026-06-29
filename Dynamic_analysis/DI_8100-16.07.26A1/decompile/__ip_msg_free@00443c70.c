/* 
 * Function: __ip_msg_free 
 * Address: 0x443c70 
 * Callers: 0x443f3c(FUN_00443f3c) 
 * Callees:  
 */

void __ip_msg_free(int param_1)

{
  if (param_1 != 0) {
    mem_free();
    return;
  }
  return;
}

