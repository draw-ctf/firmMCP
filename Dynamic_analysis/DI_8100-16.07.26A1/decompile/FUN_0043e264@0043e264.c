/* 
 * Function: FUN_0043e264 
 * Address: 0x43e264 
 * Callers:  
 * Callees: 0x43e070(get_json_data_len) 
 */

char * FUN_0043e264(undefined4 param_1,int param_2)

{
  char *pcVar1;
  size_t sVar2;
  int iVar3;
  
  pcVar1 = (char *)jhl_nv_get_def();
  if (pcVar1 == (char *)0x0) {
    pcVar1 = "null";
  }
  else {
    if (param_2 != 0) {
                    /* WARNING: Could not recover jumptable at 0x0043e2cc. Too many branches */
                    /* WARNING: Treating indirect jump as call */
      pcVar1 = (char *)get_json_data_safe();
      return pcVar1;
    }
    sVar2 = strlen(pcVar1);
    if (DAT_005d48a0 - DAT_005d86a0 < (int)(sVar2 + 0x28)) {
      DAT_005d86a0 = 0;
    }
    iVar3 = get_json_data_len(pcVar1,&DAT_005d86a4 + DAT_005d86a0);
    if (iVar3 != 0) {
      pcVar1 = &DAT_005d86a4 + DAT_005d86a0;
      DAT_005d86a0 = iVar3 + DAT_005d86a0 + 1;
    }
  }
  return pcVar1;
}

