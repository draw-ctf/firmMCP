/* 
 * Function: FUN_0042c9bc 
 * Address: 0x42c9bc 
 * Callers: 0x42cb44(flash_Kernel_read), 0x42cd44(flash_Kernel_write), 0x42d15c(flash_Uboot_read), 0x42d35c(flash_Uboot_write) 
 * Callees:  
 */

int FUN_0042c9bc(char *param_1,int param_2)

{
  FILE *__stream;
  char *pcVar1;
  int iVar2;
  char acStack_70 [80];
  undefined4 local_20 [2];
  
  __stream = fopen("/proc/mtd","r");
  if (__stream != (FILE *)0x0) {
    while( true ) {
      pcVar1 = fgets(acStack_70,0x50,__stream);
      if (pcVar1 == (char *)0x0) break;
      iVar2 = sscanf(acStack_70,"mtd%d:",local_20);
      if ((iVar2 != 0) && (pcVar1 = strstr(acStack_70,param_1), pcVar1 != (char *)0x0)) {
        snprintf(acStack_70,0x50,"/dev/mtd/%d",local_20[0]);
        iVar2 = open(acStack_70,param_2);
        if (iVar2 < 0) {
          snprintf(acStack_70,0x50,"/dev/mtd%d",local_20[0]);
          iVar2 = open(acStack_70,param_2);
        }
        fclose(__stream);
        return iVar2;
      }
    }
    fclose(__stream);
  }
  return -1;
}

