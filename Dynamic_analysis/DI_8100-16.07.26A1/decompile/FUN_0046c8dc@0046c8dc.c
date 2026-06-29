/* 
 * Function: FUN_0046c8dc 
 * Address: 0x46c8dc 
 * Callers: 0x46c934(show_ipsec_status) 
 * Callees:  
 */

undefined4 FUN_0046c8dc(char *param_1,int param_2)

{
  undefined4 uVar1;
  
  if (0 < param_2) {
    do {
      param_2 = param_2 + -1;
      if ((*(ushort *)(*param_1 * 2 + __ctype_b) >> 3 & 1) != 0) {
        uVar1 = J_atoi(param_1);
        return uVar1;
      }
      param_1 = param_1 + 1;
    } while (param_2 != 0);
  }
  return 0;
}

