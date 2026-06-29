/* 
 * Function: httpd_conn_epoll_add 
 * Address: 0x4123e8 
 * Callers: 0x413438(httpd_conn_add) 
 * Callees:  
 */

undefined4 httpd_conn_epoll_add(int param_1)

{
  bool bVar1;
  int iVar2;
  int iVar3;
  int *piVar4;
  int *piVar5;
  
  iVar3 = 1;
  piVar4 = &DAT_005e9cf8;
  piVar5 = piVar4;
  do {
    iVar2 = *piVar4;
    piVar4 = piVar4 + 2;
    if (iVar2 < 0) {
      *piVar5 = *(int *)(param_1 + 0x19240);
      *(int *)(param_1 + 0x19258) = iVar3;
      break;
    }
    iVar3 = iVar3 + 1;
    piVar5 = piVar5 + 2;
  } while (iVar3 < 0x1400);
  if (iVar3 != 0x1400) {
    bVar1 = curfds <= iVar3;
    (&DAT_005e9cf4)[iVar3 * 4] = 1;
    if (bVar1) {
      curfds = iVar3 + 1;
    }
    return 0;
  }
  fprintf(stderr,"socket \'%d\' add  poll false\n",*(undefined4 *)(param_1 + 0x19240));
  return 0xffffffff;
}

