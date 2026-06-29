/* 
 * Function: flash_Uboot_write 
 * Address: 0x42d35c 
 * Callers: 0x42da50(upfile_cgi) 
 * Callees: 0x413330(mem_malloc), 0x4135d0(mem_free), 0x42c9bc(FUN_0042c9bc) 
 */

ssize_t flash_Uboot_write(void *param_1,uint param_2,uint param_3,char *param_4)

{
  int __fd;
  int iVar1;
  uint uVar2;
  uint __n;
  ssize_t sVar3;
  uint __offset;
  void *__buf;
  undefined1 auStack_50 [8];
  uint local_48;
  uint local_44;
  uint local_30;
  uint local_2c;
  
  __fd = FUN_0042c9bc("Bootloader",0x12);
  sVar3 = 0;
  __buf = (void *)0x0;
  if (__fd < 0) {
    fwrite("Could not open mtd device\n",1,0x1a,stderr);
    builtin_strncpy(param_4,"Could not open mtd device\n",0x1b);
    return -1;
  }
  iVar1 = ioctl(__fd,0x40204d01,auStack_50);
  if (iVar1 == 0) {
    if (param_3 <= local_48) {
joined_r0x0042d404:
      while( true ) {
        if (param_3 == 0) {
          close(__fd);
          return sVar3;
        }
        if (((local_44 - 1 & param_3) != 0) || (param_3 < local_44)) break;
        local_30 = param_2;
        local_2c = local_44;
        iVar1 = ioctl(__fd,0x80084d02,&local_30);
        if (iVar1 < 0) {
          fwrite("Erasing mtd failed\n",1,0x13,stderr);
          builtin_strncpy(param_4,"Erasing mtd failed\n",0x14);
          goto LAB_0042d654;
        }
        sVar3 = write(__fd,param_1,local_44);
        if (sVar3 == -1) {
          fwrite("Writing to mtd failed\n",1,0x16,stderr);
          builtin_strncpy(param_4,"Writing to mtd failed\n",0x17);
          goto LAB_0042d718;
        }
        param_3 = param_3 - local_44;
        param_1 = (void *)((int)param_1 + local_44);
        param_2 = param_2 + local_44;
      }
      __buf = (void *)mem_malloc();
      if (__buf == (void *)0x0) {
        fwrite("Not enough memory\n",1,0x12,stderr);
        builtin_strncpy(param_4,"Not enough memory\n",0x13);
        goto LAB_0042d654;
      }
      __offset = -local_44 & param_2;
      lseek(__fd,__offset,0);
      sVar3 = read(__fd,__buf,local_44);
      if (sVar3 == -1) {
        fwrite("Reading from mtd failed\n",1,0x18,stderr);
        builtin_strncpy(param_4,"Reading from mtd failed\n",0x19);
      }
      else {
        uVar2 = local_44 - 1 & param_2;
        __n = local_44 - uVar2;
        if (param_3 < __n) {
          __n = param_3;
        }
        memcpy((void *)((int)__buf + uVar2),param_1,__n);
        local_2c = local_44;
        local_30 = __offset;
        iVar1 = ioctl(__fd,0x80084d02,&local_30);
        if (iVar1 < 0) {
          fwrite("Erasing mtd failed\n",1,0x13,stderr);
          builtin_strncpy(param_4,"Erasing mtd failed\n",0x14);
        }
        else {
          lseek(__fd,__offset,0);
          sVar3 = write(__fd,__buf,local_44);
          if (sVar3 != -1) {
            param_3 = param_3 - __n;
            mem_free(__buf);
            param_1 = (void *)((int)param_1 + __n);
            param_2 = param_2 + __n;
            goto joined_r0x0042d404;
          }
          fwrite("Writing to mtd failed\n",1,0x16,stderr);
        }
      }
LAB_0042d718:
      close(__fd);
      mem_free(__buf);
      return -1;
    }
    fprintf(stderr,"Too many bytes: %d > %d bytes\n",param_3);
    sprintf(param_4,"Too many bytes: %d > %d bytes\n",param_3,local_48);
    close(__fd);
  }
  else {
    fwrite("Could not get mtd device info\n",1,0x1e,stderr);
    builtin_strncpy(param_4,"Could not get mtd device info\n",0x1f);
LAB_0042d654:
    close(__fd);
  }
  return -1;
}

