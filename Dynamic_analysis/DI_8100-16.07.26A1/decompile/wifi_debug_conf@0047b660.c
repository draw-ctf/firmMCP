/* 
 * Function: wifi_debug_conf 
 * Address: 0x47b660 
 * Callers:  
 * Callees:  
 */

undefined4 wifi_debug_conf(undefined4 param_1,undefined4 *param_2)

{
  int __fd;
  undefined4 uVar1;
  int iVar2;
  char acStack_30 [16];
  undefined4 *local_20;
  undefined2 local_1c;
  undefined2 local_1a;
  
  *param_2 = param_1;
  __fd = socket(2,1,0);
  strncpy(acStack_30,"ra0",0x10);
  local_1c = 0xc;
  local_1a = 0;
  uVar1 = 0xfffffffe;
  if (-1 < __fd) {
    local_20 = param_2;
    iVar2 = ioctl(__fd,0x8bfe,acStack_30);
    if (iVar2 < 0) {
      close(__fd);
      uVar1 = 0xffffffff;
    }
    else {
      close(__fd);
      uVar1 = 0;
    }
  }
  return uVar1;
}

