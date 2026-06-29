/* 
 * Function: export_read_log_file_pg2 
 * Address: 0x458cb8 
 * Callers: 0x459264(export_log_data) 
 * Callees:  
 */

int export_read_log_file_pg2(char *param_1,char *param_2,size_t param_3)

{
  int iVar1;
  FILE *__stream;
  char *pcVar2;
  int iVar3;
  undefined4 uVar4;
  char *__s;
  char acStack_c58 [1024];
  char acStack_858 [1024];
  undefined1 auStack_458 [1024];
  undefined1 auStack_58 [4];
  undefined4 local_54;
  undefined4 local_50;
  undefined4 local_4c;
  undefined4 local_48;
  undefined4 local_38;
  undefined4 local_34;
  
  iVar1 = 0;
  if (param_1 != (char *)0x0) {
    __stream = fopen(param_1,"r");
    __s = param_2;
    while (__stream != (FILE *)0x0) {
      while( true ) {
        pcVar2 = fgets(acStack_c58,0x400,__stream);
        if ((pcVar2 == (char *)0x0) || ((int)param_3 < 3000)) {
          if (__stream != (FILE *)0x0) {
            fclose(__stream);
            return (int)__s - (int)param_2;
          }
          goto LAB_00458dfc;
        }
        iVar1 = strncmp(acStack_c58,"bbs",3);
        if (iVar1 == 0) {
          strcpy(acStack_858,acStack_c58);
          iVar1 = split_string(acStack_858,0x7c,auStack_58,5);
          if (iVar1 == 5) {
            memset(auStack_458,0,0x400);
            uVar4 = J_atoi(local_50);
            get_pg2_gb2312(local_4c,uVar4,auStack_458);
            memset(acStack_c58,0,0x400);
            snprintf(acStack_c58,0x400,&DAT_00586c40,local_54,auStack_458,local_48);
          }
        }
        iVar1 = split_string(acStack_c58,0x3c,&local_38,2);
        if (iVar1 < 2) break;
        iVar3 = snprintf(__s,param_3,&DAT_00586c2c,local_34,local_38);
        iVar1 = param_3 - 1;
        if (iVar3 < (int)param_3) {
          iVar1 = iVar3;
        }
        param_3 = param_3 - iVar1;
        __s = __s + iVar1;
        if (__stream == (FILE *)0x0) goto LAB_00458dfc;
      }
    }
LAB_00458dfc:
    iVar1 = (int)__s - (int)param_2;
  }
  return iVar1;
}

