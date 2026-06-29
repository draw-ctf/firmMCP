/* 
 * Function: FUN_00417080 
 * Address: 0x417080 
 * Callers:  
 * Callees:  
 */

ssize_t FUN_00417080(void *param_1,size_t param_2,char **param_3)

{
  int iVar1;
  __pid_t __pid;
  ssize_t sVar2;
  int local_28;
  int local_24;
  int aiStack_20 [2];
  
  iVar1 = pipe(&local_28);
  sVar2 = 0;
  if (iVar1 < 0) {
    perror("myexec: open pipe fd1 error");
  }
  __pid = fork();
  if (__pid < 0) {
    perror("myexec: fork error");
    return 0;
  }
  if (__pid != 0) {
    close(local_24);
    if (param_1 != (void *)0x0) {
      sVar2 = read(local_28,param_1,param_2);
      if (sVar2 < 0) {
        perror("myexec: read from fd[0] error");
      }
    }
    close(local_28);
    waitpid(__pid,aiStack_20,0);
    return sVar2;
  }
  close(local_28);
  iVar1 = dup2(local_24,1);
  if (iVar1 != 1) {
    perror("myexec: dup fd[1] to stdout error in child process");
  }
  iVar1 = execvp(*param_3,param_3);
  if (-1 < iVar1) {
    close(local_24);
    return 0;
  }
  close(local_24);
  perror("myexec: execvp error in child process");
                    /* WARNING: Subroutine does not return */
  exit(1);
}

