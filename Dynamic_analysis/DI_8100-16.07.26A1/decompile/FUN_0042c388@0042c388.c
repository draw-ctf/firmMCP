/* 
 * Function: FUN_0042c388 
 * Address: 0x42c388 
 * Callers:  
 * Callees: 0x42c184(rj_read_log_file) 
 */

bool FUN_0042c388(undefined4 param_1,undefined4 param_2,undefined4 param_3)

{
  int iVar1;
  bool bVar2;
  undefined4 local_20;
  undefined4 local_1c;
  
  iVar1 = jhl_log_getname(param_1,&local_20,&local_1c);
  bVar2 = false;
  if (iVar1 == 0) {
    bVar2 = true;
    iVar1 = rj_read_log_file(local_20,param_1,param_2,param_3);
    if (iVar1 == 0) {
      iVar1 = rj_read_log_file(local_1c,param_1,param_2,param_3);
      return iVar1 != 0;
    }
  }
  return bVar2;
}

