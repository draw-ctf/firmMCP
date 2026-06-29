/* 
 * Function: __jhl_msg_free 
 * Address: 0x443d14 
 * Callers: 0x443d78(FUN_00443d78), 0x443ea8(__ip_msg_del_all), 0x443f3c(FUN_00443f3c) 
 * Callees:  
 */

void __jhl_msg_free(int param_1)

{
  if (param_1 != 0) {
    mem_free();
    return;
  }
  return;
}

