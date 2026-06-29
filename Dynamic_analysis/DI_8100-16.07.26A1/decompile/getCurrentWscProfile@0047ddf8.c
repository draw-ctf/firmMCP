/* 
 * Function: getCurrentWscProfile 
 * Address: 0x47ddf8 
 * Callers: 0x47e48c(FUN_0047e48c) 
 * Callees:  
 */

undefined4 getCurrentWscProfile(char *param_1,char *param_2,undefined2 param_3)

{
  int __fd;
  char acStack_38 [16];
  char *local_28;
  undefined2 local_24;
  undefined2 local_22;
  
  __fd = socket(2,1,0);
  builtin_strncpy(param_2,"get_wsc_profile",0x10);
  strcpy(acStack_38,param_1);
  local_22 = 0;
  local_28 = param_2;
  local_24 = param_3;
  ioctl(__fd,0x8bf2,acStack_38);
  close(__fd);
  return 0;
}

