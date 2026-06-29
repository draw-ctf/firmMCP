/* 
 * Function: asp_time 
 * Address: 0x418128 
 * Callers: 0x41eb00(base_time_data), 0x482de0(menu_1_1_data), 0x48323c(shut_set_data) 
 * Callees:  
 */

int asp_time(char *param_1)

{
  tm *__tp;
  int iVar1;
  char acStack_50 [64];
  uint local_10 [2];
  
  local_10[0] = time((time_t *)0x0);
  if (0x386d437f < local_10[0]) {
    __tp = localtime((time_t *)local_10);
    strftime(acStack_50,0x40,"%F %H:%M:%S",__tp);
    iVar1 = sprintf(param_1,"%s",acStack_50);
    return iVar1;
  }
  builtin_strncpy(param_1,"Not Available",0xe);
  return 0xd;
}

