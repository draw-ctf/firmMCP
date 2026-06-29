/* 
 * Function: getWscProfile 
 * Address: 0x47dee8 
 * Callers: 0x47e48c(FUN_0047e48c) 
 * Callees:  
 */

undefined4 getWscProfile(char *param_1,undefined4 param_2)

{
  int __fd;
  int iVar1;
  undefined4 uVar2;
  char acStack_30 [16];
  undefined4 local_20;
  undefined2 local_1c;
  undefined2 local_1a;
  
  __fd = socket(2,1,0);
  strcpy(acStack_30,param_1);
  local_1c = 0x3a8;
  local_1a = 0x750;
  local_20 = param_2;
  iVar1 = ioctl(__fd,0x8be1,acStack_30);
  if (iVar1 == -1) {
    close(__fd);
    uVar2 = 0xffffffff;
  }
  else {
    close(__fd);
    uVar2 = 0;
  }
  return uVar2;
}

