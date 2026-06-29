/* 
 * Function: setTimer 
 * Address: 0x47db74 
 * Callers: 0x47eed4(WPSAPPBCStartAll) 
 * Callees:  
 */

void setTimer(__suseconds_t param_1,__sighandler_t param_2)

{
  itimerval local_28;
  itimerval iStack_18;
  
  signal(0xe,param_2);
  local_28.it_value.tv_sec = 0;
  local_28.it_interval.tv_sec = 0;
  local_28.it_interval.tv_usec = param_1;
  local_28.it_value.tv_usec = param_1;
  setitimer(ITIMER_REAL,&local_28,&iStack_18);
  return;
}

