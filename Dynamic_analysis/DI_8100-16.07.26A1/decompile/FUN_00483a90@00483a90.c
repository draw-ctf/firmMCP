/* 
 * Function: FUN_00483a90 
 * Address: 0x483a90 
 * Callers: 0x40c24c(_init) 
 * Callees:  
 */

void FUN_00483a90(void)

{
  undefined4 *puVar1;
  code *pcVar2;
  
  if (DAT_005ce000 != (code *)0xffffffff) {
    puVar1 = (undefined4 *)&DAT_005cdffc;
    pcVar2 = DAT_005ce000;
    do {
      (*pcVar2)();
      pcVar2 = (code *)*puVar1;
      puVar1 = puVar1 + -1;
    } while (pcVar2 != (code *)0xffffffff);
  }
  return;
}

