/* 
 * Function: WPSSingleTriggerHandler 
 * Address: 0x47effc 
 * Callers:  
 * Callees: 0x47dc28(FUN_0047dc28) 
 */

void WPSSingleTriggerHandler(void)

{
  DAT_005d9ab8 = 1;
  FUN_0047dc28();
                    /* WARNING: Could not recover jumptable at 0x0047f048. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  setTimer(100000,FUN_0047e48c);
  return;
}

