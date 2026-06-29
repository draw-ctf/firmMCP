/* 
 * Function: FUN_0040d3b0 
 * Address: 0x40d3b0 
 * Callers:  
 * Callees: 0x40d2e4(httpd_send_referer) 
 */

undefined4 FUN_0040d3b0(int param_1,char *param_2)

{
  int iVar1;
  char *__s1;
  
  if ((*(int *)(param_1 + 0x192c0) != 3) || (iVar1 = strcmp(param_2,"index.htm"), iVar1 != 0)) {
    return 0;
  }
  if ((*(uint *)(param_1 + 0x10) >> 10 & 1) != 0) {
    __s1 = *(char **)(param_1 + 0x19280);
    iVar1 = strcmp(__s1,gl_referer);
    if (iVar1 == 0) {
      return 0;
    }
    iVar1 = strncmp(__s1,gl_referer2,0x18);
    if (iVar1 == 0) {
      return 0;
    }
    iVar1 = strncmp(__s1,gl_referer3,0x18);
    if (iVar1 == 0) {
      return 0;
    }
  }
  httpd_send_referer(param_1);
  return 0xffffffff;
}

