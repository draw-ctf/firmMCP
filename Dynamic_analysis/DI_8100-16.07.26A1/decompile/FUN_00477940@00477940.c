/* 
 * Function: FUN_00477940 
 * Address: 0x477940 
 * Callers: 0x47e48c(FUN_0047e48c) 
 * Callees:  
 */

void FUN_00477940(undefined4 param_1,undefined4 param_2,undefined4 param_3)

{
  undefined4 uVar1;
  
  uVar1 = nvram_get(param_2);
  uVar1 = setNthValue(param_1,uVar1,param_3);
                    /* WARNING: Could not recover jumptable at 0x004779b4. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  nvram_set(param_2,uVar1);
  return;
}

