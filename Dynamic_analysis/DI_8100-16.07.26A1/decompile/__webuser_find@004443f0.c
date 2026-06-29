/* 
 * Function: __webuser_find 
 * Address: 0x4443f0 
 * Callers: 0x44447c(FUN_0044447c), 0x4449d8(FUN_004449d8) 
 * Callees:  
 */

undefined ** __webuser_find(char *param_1)

{
  int iVar1;
  undefined **ppuVar2;
  
  ppuVar2 = (undefined **)webuser_list;
  while( true ) {
    if (ppuVar2 == &webuser_list) {
      return (undefined **)0x0;
    }
    iVar1 = strcmp((char *)(ppuVar2 + 2),param_1);
    if (iVar1 == 0) break;
    ppuVar2 = (undefined **)*ppuVar2;
  }
  return ppuVar2;
}

