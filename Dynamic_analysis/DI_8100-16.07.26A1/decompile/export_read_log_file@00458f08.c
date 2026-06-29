/* 
 * Function: export_read_log_file 
 * Address: 0x458f08 
 * Callers: 0x459264(export_log_data) 
 * Callees:  
 */

int export_read_log_file(char *param_1,char *param_2,size_t param_3)

{
  int iVar1;
  FILE *__stream;
  char *pcVar2;
  int iVar3;
  char *__s;
  char acStack_428 [1024];
  undefined4 local_28;
  undefined4 local_24;
  
  iVar1 = 0;
  if (param_1 != (char *)0x0) {
    __stream = fopen(param_1,"r");
    __s = param_2;
    while (__stream != (FILE *)0x0) {
      while( true ) {
        pcVar2 = fgets(acStack_428,0x400,__stream);
        if ((pcVar2 == (char *)0x0) || ((int)param_3 < 3000)) {
          if (__stream != (FILE *)0x0) {
            fclose(__stream);
            return (int)__s - (int)param_2;
          }
          goto LAB_00459008;
        }
        iVar1 = split_string(acStack_428,0x3c,&local_28,2);
        if (iVar1 < 2) break;
        iVar3 = snprintf(__s,param_3,&DAT_00586c2c,local_24,local_28);
        iVar1 = param_3 - 1;
        if (iVar3 < (int)param_3) {
          iVar1 = iVar3;
        }
        param_3 = param_3 - iVar1;
        __s = __s + iVar1;
        if (__stream == (FILE *)0x0) goto LAB_00459008;
      }
    }
LAB_00459008:
    iVar1 = (int)__s - (int)param_2;
  }
  return iVar1;
}

