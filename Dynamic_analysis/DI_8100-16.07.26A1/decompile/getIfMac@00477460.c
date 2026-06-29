/* 
 * Function: getIfMac 
 * Address: 0x477460 
 * Callers: 0x477594(rtwl_base_data_buf) 
 * Callees:  
 */

undefined4 getIfMac(char *param_1,char *param_2)

{
  int __fd;
  int iVar1;
  undefined4 uVar2;
  char acStack_30 [18];
  byte local_1e;
  byte local_1d;
  byte local_1c;
  byte local_1b;
  byte local_1a;
  byte local_19;
  
  __fd = socket(2,1,0);
  if (__fd < 0) {
    printf("getIfMac: open socket error");
    uVar2 = 0xffffffff;
  }
  else {
    strncpy(acStack_30,param_1,0x10);
    iVar1 = ioctl(__fd,0x8927,acStack_30);
    if (iVar1 < 0) {
      close(__fd);
      uVar2 = 0xffffffff;
    }
    else {
      sprintf(param_2,"%02X:%02X:%02X:%02X:%02X:%02X",(uint)local_1e,(uint)local_1d,(uint)local_1c,
              (uint)local_1b,(uint)local_1a,(uint)local_19);
      close(__fd);
      uVar2 = 0;
    }
  }
  return uVar2;
}

