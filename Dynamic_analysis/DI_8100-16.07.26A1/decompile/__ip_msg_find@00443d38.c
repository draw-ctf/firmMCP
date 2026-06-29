/* 
 * Function: __ip_msg_find 
 * Address: 0x443d38 
 * Callers: 0x443d78(FUN_00443d78), 0x443f3c(FUN_00443f3c) 
 * Callees:  
 */

undefined ** __ip_msg_find(undefined *param_1)

{
  undefined **ppuVar1;
  
  ppuVar1 = (undefined **)ip_msg_list;
  while( true ) {
    if (ppuVar1 == &ip_msg_list) {
      return (undefined **)0x0;
    }
    if (ppuVar1[2] == param_1) break;
    ppuVar1 = (undefined **)*ppuVar1;
  }
  return ppuVar1;
}

