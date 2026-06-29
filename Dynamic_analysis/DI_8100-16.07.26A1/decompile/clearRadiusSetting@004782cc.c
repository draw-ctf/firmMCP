/* 
 * Function: clearRadiusSetting 
 * Address: 0x4782cc 
 * Callers:  
 * Callees:  
 */

void clearRadiusSetting(undefined4 param_1)

{
  char *pcVar1;
  char *pcVar2;
  char *pcVar3;
  undefined4 uVar4;
  
  pcVar1 = (char *)nvram_get("RADIUS_Server");
  if (pcVar1 == (char *)0x0) {
    pcVar1 = "";
  }
  pcVar2 = (char *)nvram_get("RADIUS_Port");
  if (pcVar2 == (char *)0x0) {
    pcVar2 = "";
  }
  pcVar3 = (char *)nvram_get("RADIUS_Key");
  if (pcVar3 == (char *)0x0) {
    pcVar3 = "";
  }
  uVar4 = setNthValue(param_1,pcVar1,&DAT_00584bf0);
  nvram_set("RADIUS_Server",uVar4);
  uVar4 = setNthValue(param_1,pcVar2,&DAT_00589f44);
  nvram_set("RADIUS_Port",uVar4);
  uVar4 = setNthValue(param_1,pcVar3,&DAT_0057e060);
                    /* WARNING: Could not recover jumptable at 0x0047841c. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  nvram_set("RADIUS_Key",uVar4);
  return;
}

