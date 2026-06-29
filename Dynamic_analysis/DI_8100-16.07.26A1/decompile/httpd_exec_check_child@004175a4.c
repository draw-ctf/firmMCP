/* 
 * Function: httpd_exec_check_child 
 * Address: 0x4175a4 
 * Callers: 0x42e930(exec_wait_child_timeout) 
 * Callees:  
 */

undefined4 httpd_exec_check_child(__pid_t param_1,int *param_2)

{
  __pid_t _Var1;
  undefined4 uVar2;
  uint local_10 [2];
  
  local_10[0] = 0;
  *param_2 = 0;
  _Var1 = waitpid(param_1,(int *)local_10,1);
  uVar2 = 0;
  if ((_Var1 != 0) && (uVar2 = 0xffffffff, -1 < _Var1)) {
    uVar2 = 1;
    if ((local_10[0] & 0x7f) != 0) {
      return 0xffffffff;
    }
    *param_2 = (int)(local_10[0] & 0xff00) >> 8;
  }
  return uVar2;
}

