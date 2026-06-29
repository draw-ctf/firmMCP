/* 
 * Function: FUN_0041a23c 
 * Address: 0x41a23c 
 * Callers:  
 * Callees:  
 */

int FUN_0041a23c(undefined4 *param_1,int param_2,int param_3)

{
  undefined4 uVar1;
  int iVar2;
  char *pcVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  char acStack_48 [32];
  
  iVar6 = 0;
  iVar5 = 0;
  if (((char *)*param_1 != (char *)0x0) && (*(char *)*param_1 != '\0')) {
    iVar4 = 0;
    do {
      iVar2 = jhl_nv_get_def(*(undefined4 *)(iVar4 + (int)param_1));
      strncpy(acStack_48,*(char **)(iVar4 + (int)param_1),0x20);
      pcVar3 = strstr(acStack_48,"_5g");
      if (pcVar3 != (char *)0x0) {
        *pcVar3 = '\0';
      }
      if (iVar2 == 0) {
        iVar4 = sprintf((char *)(param_2 + iVar5)," \"%s\":\"\",");
      }
      else {
        uVar1 = get_json_data(iVar2," \"%s\":\"\",",acStack_48,get_json_data);
        iVar4 = sprintf((char *)(param_2 + iVar5)," \"%s\":\"%s\",",acStack_48,uVar1);
      }
      iVar5 = iVar5 + iVar4;
      iVar6 = iVar6 + 1;
      iVar4 = iVar6 * 4;
    } while (((iVar5 + 200 <= param_3) && ((char *)param_1[iVar6] != (char *)0x0)) &&
            (*(char *)param_1[iVar6] != '\0'));
  }
  return iVar5;
}

