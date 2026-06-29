/* 
 * Function: export_log_data 
 * Address: 0x459264 
 * Callers:  
 * Callees: 0x458cb8(export_read_log_file_pg2), 0x458f08(export_read_log_file) 
 */

int export_log_data(int param_1,int param_2,int param_3,undefined4 param_4)

{
  int iVar1;
  int iVar2;
  code *pcVar3;
  undefined4 local_20;
  undefined4 local_1c;
  
  iVar1 = jhl_log_getname(param_1,&local_20,&local_1c);
  iVar2 = 0;
  if (iVar1 == 0) {
    if (param_1 == 0xf) {
      iVar2 = export_read_log_file_pg2(local_20,param_2,param_3,param_4);
      pcVar3 = export_read_log_file_pg2;
    }
    else {
      iVar2 = export_read_log_file(local_20,param_2,param_3,param_4);
      pcVar3 = export_read_log_file;
    }
    iVar1 = (*pcVar3)(local_1c,param_2 + iVar2,param_3 - iVar2,param_4);
    iVar2 = iVar2 + iVar1;
  }
  return iVar2;
}

