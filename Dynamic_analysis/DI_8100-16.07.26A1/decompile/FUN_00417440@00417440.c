/* 
 * Function: FUN_00417440 
 * Address: 0x417440 
 * Callers:  
 * Callees:  
 */

__pid_t FUN_00417440(int *param_1,char **param_2)

{
  int iVar1;
  __pid_t _Var2;
  int local_18;
  int local_14;
  
  iVar1 = pipe(&local_18);
  if (iVar1 < 0) {
    perror("myexec: open pipe fd1 error");
  }
  _Var2 = fork();
  if (_Var2 < 0) {
    perror("myexec: fork error");
    close(local_18);
    close(local_14);
    _Var2 = -1;
  }
  else if (_Var2 == 0) {
    close(local_18);
    iVar1 = dup2(local_14,1);
    if (iVar1 != 1) {
      perror("myexec: dup fd[1] to stdout error in child process");
    }
    iVar1 = execvp(*param_2,param_2);
    _Var2 = -1;
    if (iVar1 < 0) {
      perror("myexec: execvp error in child process");
                    /* WARNING: Subroutine does not return */
      exit(1);
    }
  }
  else {
    close(local_14);
    *param_1 = local_18;
  }
  return _Var2;
}

