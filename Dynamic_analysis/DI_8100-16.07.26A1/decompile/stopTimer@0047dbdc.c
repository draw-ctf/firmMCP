/* 
 * Function: stopTimer 
 * Address: 0x47dbdc 
 * Callers: 0x47dc28(FUN_0047dc28) 
 * Callees:  
 */

void stopTimer(void)

{
  itimerval local_28;
  itimerval iStack_18;
  
  local_28.it_value.tv_sec = 0;
  local_28.it_value.tv_usec = 0;
  local_28.it_interval.tv_sec = 0;
  local_28.it_interval.tv_usec = 0;
  setitimer(ITIMER_REAL,&local_28,&iStack_18);
  return;
}

