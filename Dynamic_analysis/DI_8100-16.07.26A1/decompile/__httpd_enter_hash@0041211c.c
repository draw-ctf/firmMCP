/* 
 * Function: __httpd_enter_hash 
 * Address: 0x41211c 
 * Callers: 0x413438(httpd_conn_add) 
 * Callees:  
 */

void __httpd_enter_hash(int param_1,int param_2)

{
  int iVar1;
  int *piVar2;
  
  piVar2 = &ll_httpd_conn_hash + param_1;
  iVar1 = *piVar2;
  *(int *)(param_2 + 8) = iVar1;
  if (iVar1 != 0) {
    *(int *)(iVar1 + 4) = param_2 + 8;
  }
  *(int **)(param_2 + 0xc) = piVar2;
  *piVar2 = param_2 + 8;
  return;
}

