/* 
 * Function: FUN_00411fb8 
 * Address: 0x411fb8 
 * Callers:  
 * Callees:  
 */

undefined4 FUN_00411fb8(int param_1)

{
  uint uVar1;
  int iVar2;
  undefined4 uVar3;
  
  uVar1 = fcntl(param_1,3,0);
  iVar2 = fcntl(param_1,4,uVar1 & 0xffffff7f);
  uVar3 = 0xffffffff;
  if (iVar2 != -1) {
    uVar3 = 0;
  }
  return uVar3;
}

