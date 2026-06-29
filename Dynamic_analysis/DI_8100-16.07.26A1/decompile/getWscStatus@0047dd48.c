/* 
 * Function: getWscStatus 
 * Address: 0x47dd48 
 * Callers: 0x47e48c(FUN_0047e48c) 
 * Callees:  
 */

undefined4 getWscStatus(char *param_1)

{
  int __fd;
  char acStack_38 [16];
  undefined4 *local_28;
  undefined2 local_24;
  undefined2 local_22;
  undefined4 local_18 [2];
  
  local_18[0] = 0;
  __fd = socket(2,1,0);
  strcpy(acStack_38,param_1);
  local_28 = local_18;
  local_24 = 4;
  local_22 = 0x751;
  ioctl(__fd,0x8be1,acStack_38);
  close(__fd);
  return local_18[0];
}

