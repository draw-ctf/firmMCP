/* 
 * Function: flash_Kernel_write 
 * Address: 0x42cd44 
 * Callers: 0x42da50(upfile_cgi) 
 * Callees: 0x413330(mem_malloc), 0x4135d0(mem_free), 0x42c9bc(FUN_0042c9bc) 
 */

ssize_t flash_Kernel_write(void *param_1,uint param_2,uint param_3)

{
  int __fd;
  int iVar1;
  uint uVar2;
  char *pcVar3;
  size_t sVar4;
  ssize_t sVar5;
  uint __offset;
  void *__buf;
  undefined1 auStack_50 [8];
  uint local_48;
  size_t local_44;
  uint local_30;
  size_t local_2c;
  
  __fd = FUN_0042c9bc("Kernel",0x12);
  sVar5 = 0;
  __buf = (void *)0x0;
  if (__fd < 0) {
    fwrite("Could not open mtd device\n",1,0x1a,stderr);
  }
  else {
    iVar1 = ioctl(__fd,0x40204d01,auStack_50);
    if (iVar1 == 0) {
      if (local_48 < param_3) {
        fprintf(stderr,"Too many bytes: %d > %d bytes\n",param_3);
        close(__fd);
        sVar5 = -2;
      }
      else {
        if (param_3 != 0) {
          do {
            if (((local_44 - 1 & param_3) == 0) && (local_44 <= param_3)) {
              local_2c = local_44;
              local_30 = param_2;
              iVar1 = ioctl(__fd,0x80084d02,&local_30);
              if (iVar1 < 0) {
                pcVar3 = "Erasing mtd failed\n";
                sVar4 = 0x13;
                goto LAB_0042d058;
              }
              sVar5 = write(__fd,param_1,local_44);
              sVar4 = local_44;
              if (sVar5 == -1) {
LAB_0042cfc0:
                pcVar3 = "Writing to mtd failed\n";
                sVar4 = 0x16;
LAB_0042cfdc:
                fwrite(pcVar3,1,sVar4,stderr);
                close(__fd);
                mem_free(__buf);
                return -1;
              }
            }
            else {
              __buf = (void *)mem_malloc();
              if (__buf == (void *)0x0) {
                pcVar3 = "Not enough memory\n";
                sVar4 = 0x12;
                goto LAB_0042d058;
              }
              __offset = -local_44 & param_2;
              lseek(__fd,__offset,0);
              sVar5 = read(__fd,__buf,local_44);
              if (sVar5 == -1) {
                pcVar3 = "Reading from mtd failed\n";
                sVar4 = 0x18;
                goto LAB_0042cfdc;
              }
              uVar2 = local_44 - 1 & param_2;
              sVar4 = local_44 - uVar2;
              if (param_3 < sVar4) {
                sVar4 = param_3;
              }
              memcpy((void *)((int)__buf + uVar2),param_1,sVar4);
              local_2c = local_44;
              local_30 = __offset;
              iVar1 = ioctl(__fd,0x80084d02,&local_30);
              if (iVar1 < 0) {
                pcVar3 = "Erasing mtd failed\n";
                sVar4 = 0x13;
                goto LAB_0042cfdc;
              }
              lseek(__fd,__offset,0);
              sVar5 = write(__fd,__buf,local_44);
              if (sVar5 == -1) goto LAB_0042cfc0;
              mem_free(__buf);
            }
            param_3 = param_3 - sVar4;
            if (param_3 == 0) break;
            param_1 = (void *)((int)param_1 + sVar4);
            param_2 = param_2 + sVar4;
          } while( true );
        }
        close(__fd);
      }
      return sVar5;
    }
    pcVar3 = "Could not get mtd device info\n";
    sVar4 = 0x1e;
LAB_0042d058:
    fwrite(pcVar3,1,sVar4,stderr);
    close(__fd);
  }
  return -1;
}

