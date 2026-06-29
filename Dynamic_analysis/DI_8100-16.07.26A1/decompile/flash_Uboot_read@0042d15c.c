/* 
 * Function: flash_Uboot_read 
 * Address: 0x42d15c 
 * Callers: 0x42da50(upfile_cgi) 
 * Callees: 0x42c9bc(FUN_0042c9bc) 
 */

ssize_t flash_Uboot_read(void *param_1,__off_t param_2,uint param_3)

{
  int __fd;
  int iVar1;
  ssize_t sVar2;
  char *pcVar3;
  char *pcVar4;
  FILE *pFVar5;
  code *pcVar6;
  undefined1 auStack_40 [8];
  uint local_38;
  FILE *local_34;
  
  __fd = FUN_0042c9bc("Bootloader",0);
  if (__fd < 0) {
    fwrite("Could not open mtd device\n",1,0x1a,stderr);
  }
  else {
    iVar1 = ioctl(__fd,0x40204d01,auStack_40);
    if (iVar1 == 0) {
      if (local_38 < param_3) {
        pcVar6 = fprintf;
        pcVar4 = "Too many bytes - %d > %d bytes\n";
        pcVar3 = (char *)stderr;
        pFVar5 = local_34;
      }
      else {
        close(__fd);
        __fd = FUN_0042c9bc("Bootloader",0);
        if (__fd < 0) {
          fwrite("Could not open mtd block device\n",1,0x20,stderr);
          return -1;
        }
        lseek(__fd,param_2,0);
        sVar2 = read(__fd,param_1,param_3);
        if (sVar2 != -1) {
          close(__fd);
          return sVar2;
        }
        pcVar6 = fwrite;
        pcVar3 = "Reading from mtd failed\n";
        pcVar4 = (char *)0x1;
        param_3 = 0x18;
        pFVar5 = stderr;
      }
    }
    else {
      pcVar6 = fwrite;
      pcVar3 = "Could not get mtd device info\n";
      pcVar4 = (char *)0x1;
      param_3 = 0x1e;
      pFVar5 = stderr;
    }
    (*pcVar6)(pcVar3,pcVar4,param_3,pFVar5);
    close(__fd);
  }
  return -1;
}

