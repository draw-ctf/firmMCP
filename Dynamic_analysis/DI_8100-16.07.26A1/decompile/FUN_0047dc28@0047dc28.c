/* 
 * Function: FUN_0047dc28 
 * Address: 0x47dc28 
 * Callers: 0x47e48c(FUN_0047e48c), 0x47eed4(WPSAPPBCStartAll), 0x47effc(WPSSingleTriggerHandler) 
 * Callees: 0x47dbdc(stopTimer) 
 */

void FUN_0047dc28(void)

{
  stopTimer();
  DAT_005d9abc = 0;
  return;
}

