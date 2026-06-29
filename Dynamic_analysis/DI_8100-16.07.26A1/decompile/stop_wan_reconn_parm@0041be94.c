/* 
 * Function: stop_wan_reconn_parm 
 * Address: 0x41be94 
 * Callers: 0x41c430(wan_webset) 
 * Callees:  
 */

void stop_wan_reconn_parm(void)

{
  int iVar1;
  int iVar2;
  __pid_t __pid;
  
  iVar1 = nvram_get("jhttpd_child_pid");
  if ((iVar1 != 0) && (iVar2 = J_atoi(iVar1), iVar2 != 0)) {
    iVar2 = 9;
    __pid = J_atoi(iVar1);
    kill(__pid,0x10);
    while( true ) {
      iVar2 = iVar2 + -1;
      sleep(1);
      iVar1 = nvram_get("jhttpd_child_pid");
      if (iVar1 == 0) break;
      iVar1 = J_atoi(iVar1);
      if (iVar1 == 0) {
        return;
      }
      if (iVar2 == -1) {
        return;
      }
    }
  }
  return;
}

