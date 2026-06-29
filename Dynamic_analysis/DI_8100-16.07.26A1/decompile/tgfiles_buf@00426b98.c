/* 
 * Function: tgfiles_buf 
 * Address: 0x426b98 
 * Callers: 0x426d20(tgfiles_data), 0x426d7c(tggl_data) 
 * Callees:  
 */

int tgfiles_buf(undefined1 *param_1)

{
  size_t sVar1;
  char *__s1;
  int iVar2;
  int iVar3;
  int iVar4;
  undefined4 uVar5;
  char acStack_a8 [128];
  
  uVar5 = 0x20;
  iVar4 = 1;
  *param_1 = 0x5b;
  param_1[1] = 0;
  iVar3 = 0;
  do {
    while( true ) {
      sprintf(acStack_a8,"notify_htm_%d",iVar3);
      __s1 = (char *)nvram_get(acStack_a8);
      if ((__s1 != (char *)0x0) &&
         ((iVar2 = strcmp(__s1,"usb"), iVar2 == 0 ||
          ((*__s1 != '\0' && (sVar1 = strlen(__s1), 4 < sVar1)))))) break;
      iVar3 = iVar3 + 1;
      if (7 < iVar3) goto LAB_00426cd0;
    }
    iVar2 = iVar3 + 1;
    iVar3 = sprintf(param_1 + iVar4,"%c %d",uVar5,iVar3);
    iVar4 = iVar4 + iVar3;
    uVar5 = 0x2c;
    iVar3 = iVar2;
  } while (iVar2 < 8);
LAB_00426cd0:
  (param_1 + iVar4)[1] = 0;
  param_1[iVar4] = 0x5d;
  return iVar4 + 1;
}

