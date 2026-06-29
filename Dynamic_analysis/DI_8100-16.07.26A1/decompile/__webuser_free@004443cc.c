/* 
 * Function: __webuser_free 
 * Address: 0x4443cc 
 * Callers: 0x4449d8(FUN_004449d8) 
 * Callees:  
 */

void __webuser_free(int param_1)

{
  if (param_1 != 0) {
    mem_free();
    return;
  }
  return;
}

