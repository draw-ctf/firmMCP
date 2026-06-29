/* 
 * Function: strlower 
 * Address: 0x40c7e4 
 * Callers: 0x40d83c(httpd_do_wwwparm) 
 * Callees:  
 */

char * strlower(char *param_1)

{
  char cVar1;
  char *pcVar2;
  
  pcVar2 = (char *)0x0;
  if (param_1 != (char *)0x0) {
    cVar1 = *param_1;
    pcVar2 = param_1;
    while (cVar1 != '\0') {
      if ((*(ushort *)(cVar1 * 2 + __ctype_b) & 1) != 0) {
        *pcVar2 = (char)*(undefined2 *)(cVar1 * 2 + __ctype_tolower);
      }
      pcVar2 = pcVar2 + 1;
      cVar1 = *pcVar2;
    }
    *pcVar2 = '\0';
    pcVar2 = param_1;
  }
  return pcVar2;
}

