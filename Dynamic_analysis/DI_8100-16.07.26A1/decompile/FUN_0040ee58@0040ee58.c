/* 
 * Function: FUN_0040ee58 
 * Address: 0x40ee58 
 * Callers:  
 * Callees: 0x40e9d0(httpd_send_big_file) 
 */

undefined4 FUN_0040ee58(int param_1)

{
  int iVar1;
  char acStack_1a8 [256];
  stat sStack_a8;
  
  snprintf(acStack_1a8,0x100,"/tmp/wxwifi/%s",*(int *)(param_1 + 0x1c) + 0x10);
  iVar1 = stat(acStack_1a8,&sStack_a8);
  if ((iVar1 == 0) && ((sStack_a8.st_uid & 0xf000) != 0x4000)) {
    httpd_send_big_file(param_1,acStack_1a8,sStack_a8.st_atim.tv_sec);
    return 0;
  }
  return 0xffffffff;
}

