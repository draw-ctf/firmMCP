/* 
 * Function: __hi_msg_find 
 * Address: 0x443490 
 * Callers: 0x4434d0(__hi_msg_add), 0x4435a4(__hi_msg_del), 0x443a48(msg_data) 
 * Callees:  
 */

undefined ** __hi_msg_find(undefined *param_1)

{
  undefined **ppuVar1;
  
  ppuVar1 = (undefined **)hi_msg_list;
  while( true ) {
    if (ppuVar1 == &hi_msg_list) {
      return (undefined **)0x0;
    }
    if (ppuVar1[2] == param_1) break;
    ppuVar1 = (undefined **)*ppuVar1;
  }
  return ppuVar1;
}

