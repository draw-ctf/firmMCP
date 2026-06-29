/* 
 * Function: FUN_004655e8 
 * Address: 0x4655e8 
 * Callers:  
 * Callees: 0x40f5f4(httpd_cgi_ret), 0x42c770(find_file_head), 0x42c7c8(find_file_end) 
 */

void FUN_004655e8(int param_1,undefined4 param_2)

{
  char *__s;
  undefined1 *puVar1;
  size_t sVar2;
  int iVar3;
  size_t sVar4;
  char *pcVar5;
  undefined4 local_4a0;
  undefined4 local_49c;
  undefined2 local_498;
  char acStack_a0 [128];
  
  iVar3 = *(int *)(param_1 + 0x19220);
  pcVar5 = "Error reading file";
  __s = (char *)find_file_head(param_1,*(undefined4 *)(param_1 + 0x192a8),iVar3);
  if (__s != (char *)0x0) {
    puVar1 = (undefined1 *)
             find_file_end(param_1,__s,iVar3 - ((int)__s - *(int *)(param_1 + 0x192a8)));
    sVar4 = (int)puVar1 - (int)__s;
    if (puVar1 != (undefined1 *)0x0) {
      if ((int)sVar4 < 0x64001) {
        *puVar1 = 0;
        sVar2 = strlen(__s);
        if ((int)sVar2 < (int)sVar4) {
          sVar4 = sVar2;
        }
        sprintf(acStack_a0,"/tmp/%s",param_2);
        f_write(acStack_a0,__s,sVar4,0,0x1c0);
        jhl_parm_set(param_2,__s);
        jhl_parm_commit();
        local_4a0 = 0xbbbde1cc;
        local_49c = 0xa6b9c9b3;
        local_498 = 0x21;
        httpd_cgi_ret(param_1,&local_4a0,9,4);
        return;
      }
      pcVar5 = &DAT_00587d68;
    }
  }
  iVar3 = sprintf((char *)&local_4a0,&DAT_00580454,pcVar5);
  httpd_cgi_ret(param_1,&local_4a0,iVar3,4);
  return;
}

