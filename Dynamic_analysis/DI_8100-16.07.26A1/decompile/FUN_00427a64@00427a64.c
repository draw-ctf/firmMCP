/* 
 * Function: FUN_00427a64 
 * Address: 0x427a64 
 * Callers:  
 * Callees:  
 */

undefined4 FUN_00427a64(undefined4 param_1,int param_2)

{
  FILE *__stream;
  int iVar1;
  char acStack_2968 [256];
  char acStack_2868 [10240];
  undefined1 auStack_68 [32];
  undefined1 auStack_48 [32];
  
  sprintf(acStack_2968,"/etc/mrcl/%s.txt",param_1);
  iVar1 = 0;
  unlink(acStack_2968);
  __stream = fopen(acStack_2968,"w");
  if (0 < *(int *)(param_2 + 0x24)) {
    do {
      iVar1 = iVar1 + 1;
      IpToStr(auStack_68,*(undefined4 *)(param_2 + 0x2c));
      IpToStr(auStack_48,*(undefined4 *)(param_2 + 0x30));
      sprintf(acStack_2868,"%s-%s\n",auStack_68,auStack_48);
      fputs(acStack_2868,__stream);
    } while (iVar1 < *(int *)(param_2 + 0x24));
  }
  if (__stream != (FILE *)0x0) {
    fclose(__stream);
  }
  return 0;
}

