/* 
 * Function: httpd_find_xx 
 * Address: 0x417640 
 * Callers:  
 * Callees:  
 */

int httpd_find_xx(char *param_1)

{
  int iVar1;
  char *__s1;
  int iVar2;
  undefined **ppuVar3;
  
  ppuVar3 = &ll_xx_str;
  iVar2 = 0;
  do {
    __s1 = *ppuVar3;
    ppuVar3 = ppuVar3 + 1;
    iVar1 = strcmp(__s1,param_1);
    if (iVar1 == 0) {
      return iVar2;
    }
    iVar2 = iVar2 + 1;
  } while (iVar2 < 6);
  return 1;
}

