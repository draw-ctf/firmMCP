/* 
 * Function: FUN_004124bc 
 * Address: 0x4124bc 
 * Callers:  
 * Callees:  
 */

int FUN_004124bc(int param_1)

{
  bool bVar1;
  int iVar2;
  int *piVar3;
  int *piVar4;
  int iVar5;
  int iVar6;
  
  iVar6 = 0;
  piVar3 = &DAT_005e9cf8;
  iVar5 = 1;
  piVar4 = piVar3;
  do {
    iVar2 = *piVar3;
    piVar3 = piVar3 + 2;
    if (iVar2 < 0) {
      *piVar4 = param_1;
      iVar6 = iVar5;
      break;
    }
    iVar5 = iVar5 + 1;
    piVar4 = piVar4 + 2;
  } while (iVar5 < 0x1400);
  if (iVar5 != 0x1400) {
    bVar1 = curfds <= iVar5;
    (&DAT_005e9cf4)[iVar5 * 4] = 1;
    if (bVar1) {
      curfds = iVar5 + 1;
    }
    return iVar6;
  }
  fprintf(stderr,"socket \'%d\' add  poll false\n");
  return -1;
}

