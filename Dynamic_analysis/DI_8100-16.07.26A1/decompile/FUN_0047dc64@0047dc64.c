/* 
 * Function: FUN_0047dc64 
 * Address: 0x47dc64 
 * Callers:  
 * Callees:  
 */

undefined4 FUN_0047dc64(char *param_1,char *param_2)

{
  int __fd;
  int iVar1;
  undefined4 uVar2;
  char acStack_30 [21];
  byte local_1b;
  byte local_1a;
  byte local_19;
  
  __fd = socket(2,1,0);
  uVar2 = 0xffffffff;
  if (-1 < __fd) {
    strncpy(acStack_30,param_1,0x10);
    iVar1 = ioctl(__fd,0x8927,acStack_30);
    uVar2 = 0xffffffff;
    if (-1 < iVar1) {
      sprintf(param_2,"%02X%02X%02X",(uint)local_1b,(uint)local_1a,(uint)local_19);
      close(__fd);
      uVar2 = 0;
    }
  }
  return uVar2;
}

