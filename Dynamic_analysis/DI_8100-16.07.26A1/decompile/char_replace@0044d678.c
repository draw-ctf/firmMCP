/* 
 * Function: char_replace 
 * Address: 0x44d678 
 * Callers: 0x44d74c(msp_info_htm) 
 * Callees:  
 */

int char_replace(char *param_1,char *param_2,int param_3)

{
  char cVar1;
  char *pcVar2;
  int iVar3;
  
  iVar3 = 0;
  if ((param_1 == (char *)0x0) || (param_2 == (char *)0x0)) {
    puts("pt = null ");
    return -1;
  }
  cVar1 = *param_1;
  pcVar2 = param_2;
  if (cVar1 != '\0') {
    do {
      while( true ) {
        if (param_3 + -4 < iVar3) goto LAB_0044d718;
        if (cVar1 != '\n') break;
        builtin_strncpy(pcVar2,"<br>",5);
        param_1 = param_1 + 1;
        cVar1 = *param_1;
        iVar3 = iVar3 + 4;
        pcVar2 = pcVar2 + 4;
        if (cVar1 == '\0') goto LAB_0044d718;
      }
      *pcVar2 = cVar1;
      param_1 = param_1 + 1;
      cVar1 = *param_1;
      iVar3 = iVar3 + 1;
      pcVar2 = pcVar2 + 1;
    } while (cVar1 != '\0');
  }
LAB_0044d718:
  return (int)pcVar2 - (int)param_2;
}

