/* 
 * Function: __httpd_out_hash 
 * Address: 0x412154 
 * Callers: 0x413624(httpd_conn_close) 
 * Callees:  
 */

void __httpd_out_hash(int param_1)

{
  int iVar1;
  int *piVar2;
  
  iVar1 = *(int *)(param_1 + 8);
  piVar2 = *(int **)(param_1 + 0xc);
  *piVar2 = iVar1;
  if (iVar1 != 0) {
    *(int **)(iVar1 + 4) = piVar2;
  }
  *(undefined4 *)(param_1 + 8) = 0x100100;
  *(undefined1 **)(param_1 + 0xc) = &DAT_00200200;
  return;
}

