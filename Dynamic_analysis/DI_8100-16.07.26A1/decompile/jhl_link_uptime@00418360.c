/* 
 * Function: jhl_link_uptime 
 * Address: 0x418360 
 * Callers: 0x4187e0(state_view_data) 
 * Callees: 0x418228(reltime) 
 */

void jhl_link_uptime(undefined1 *param_1,undefined4 param_2,int param_3)

{
  undefined4 uVar1;
  char *__nptr;
  long lVar2;
  sysinfo local_50;
  
  uVar1 = jhl_nvget("wan_uptime");
  __nptr = (char *)nvram_get(uVar1);
  *param_1 = 0x2d;
  param_1[1] = 0;
  if (param_3 != 0) {
    if (__nptr != (char *)0x0) {
      sysinfo(&local_50);
      lVar2 = atol(__nptr);
      reltime(param_1,local_50.uptime - lVar2);
    }
  }
  return;
}

