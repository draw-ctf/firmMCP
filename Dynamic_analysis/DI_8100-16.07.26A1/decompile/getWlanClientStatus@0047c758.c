/* 
 * Function: getWlanClientStatus 
 * Address: 0x47c758 
 * Callers: 0x47d4fc(FUN_0047d4fc) 
 * Callees:  
 */

undefined4 getWlanClientStatus(void)

{
  int __fd;
  int iVar1;
  char acStack_30 [16];
  undefined4 *local_20;
  undefined2 local_1c;
  undefined2 local_1a;
  undefined4 local_10 [2];
  
  local_10[0] = 0;
  __fd = socket(2,1,0);
  sprintf(acStack_30,"%s0","apcli");
  local_20 = local_10;
  local_1c = 4;
  local_1a = 0;
  if (__fd < 0) {
    fwrite("ioctl sock failed!\n",1,0x13,stderr);
  }
  else {
    iVar1 = ioctl(__fd,0x8bfb,acStack_30,ioctl);
    if (-1 < iVar1) {
      close(__fd);
      return local_10[0];
    }
    fwrite("ioctl -> RTPRIV_IOCTL_APC_GET_CONN_STATUS failed!\n",1,0x32,stderr);
    close(__fd);
  }
  return 0;
}

