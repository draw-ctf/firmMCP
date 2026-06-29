/* 
 * Function: websGetVar 
 * Address: 0x4779bc 
 * Callers: 0x4779fc(AccessPolicyHandle) 
 * Callees: 0x40cca0(httpd_get_parm) 
 */

int websGetVar(undefined4 param_1,undefined4 param_2,int param_3)

{
  int iVar1;
  
  iVar1 = httpd_get_parm();
  if (iVar1 == 0) {
    iVar1 = param_3;
  }
  return iVar1;
}

