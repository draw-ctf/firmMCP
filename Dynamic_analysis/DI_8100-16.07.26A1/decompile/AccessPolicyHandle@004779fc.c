/* 
 * Function: AccessPolicyHandle 
 * Address: 0x4779fc 
 * Callers:  
 * Callees: 0x4779bc(websGetVar) 
 */

undefined4 AccessPolicyHandle(undefined4 param_1,undefined4 param_2,uint param_3)

{
  int iVar1;
  undefined4 uVar2;
  char acStack_30 [32];
  
  uVar2 = 0xffffffff;
  if (param_3 < 9) {
    iVar1 = websGetVar(param_2,"AccessPolicy",&DAT_00584bf0);
    if (iVar1 == 0) {
      printf("cant find %s\n",0,param_3);
      uVar2 = 0xffffffff;
    }
    else {
      sprintf(acStack_30,"AccessPolicy%d");
      nvram_set(acStack_30,iVar1);
      sprintf(acStack_30,"newap_text_%d",param_3);
      iVar1 = websGetVar(param_2,"AccessControlList"," ");
      uVar2 = 0xffffffff;
      if (iVar1 != 0) {
        sprintf(acStack_30,"AccessControlList%d",param_3);
        nvram_set(acStack_30,iVar1);
        uVar2 = 0;
      }
    }
  }
  return uVar2;
}

