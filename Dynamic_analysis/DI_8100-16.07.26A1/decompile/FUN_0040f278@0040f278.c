/* 
 * Function: FUN_0040f278 
 * Address: 0x40f278 
 * Callers:  
 * Callees:  
 */

char * FUN_0040f278(char *param_1,time_t *param_2)

{
  tm *ptVar1;
  time_t atStack_10 [2];
  
  if (param_2 != (time_t *)0x0) {
    ptVar1 = gmtime(param_2);
    sprintf(param_1,&DAT_00487474,ptVar1->tm_year + 0x76c,ptVar1->tm_mon + 1,ptVar1->tm_mday,
            ptVar1->tm_hour,ptVar1->tm_min,ptVar1->tm_sec);
    return param_1;
  }
  time(atStack_10);
  ptVar1 = gmtime(atStack_10);
  sprintf(param_1,&DAT_00487474,ptVar1->tm_year + 0x76c,ptVar1->tm_mon + 1,ptVar1->tm_mday,
          ptVar1->tm_hour,ptVar1->tm_min,ptVar1->tm_sec);
  return param_1;
}

