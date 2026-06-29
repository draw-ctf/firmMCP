/* 
 * Function: getWlanStaInfo2 
 * Address: 0x47b564 
 * Callers:  
 * Callees:  
 */

size_t getWlanStaInfo2(char *param_1,undefined2 param_2)

{
  int __fd;
  size_t sVar1;
  int iVar2;
  char acStack_30 [16];
  char *local_20;
  undefined2 local_1c;
  undefined2 local_1a;
  
  __fd = socket(2,1,0);
  strncpy(acStack_30,"ra0",0x10);
  local_1a = 0;
  sVar1 = 0;
  if (-1 < __fd) {
    local_20 = param_1;
    local_1c = param_2;
    iVar2 = ioctl(__fd,0x8bfd,acStack_30);
    if (iVar2 < 0) {
      close(__fd);
      return 0;
    }
    close(__fd);
    sVar1 = strlen(param_1);
  }
  return sVar1;
}

