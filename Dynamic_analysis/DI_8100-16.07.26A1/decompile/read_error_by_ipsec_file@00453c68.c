/* 
 * Function: read_error_by_ipsec_file 
 * Address: 0x453c68 
 * Callers: 0x453ef8(sys_log_data) 
 * Callees:  
 */

int read_error_by_ipsec_file(char *param_1,size_t param_2)

{
  char cVar1;
  FILE *__stream;
  char *pcVar2;
  int iVar3;
  int iVar4;
  char *pcVar5;
  char *__s;
  char *__s1;
  char local_428 [2];
  char local_426 [1022];
  
  __stream = fopen("/etc/racoon/ipsec.log","r");
  __s1 = (char *)0x0;
  __s = param_1;
LAB_00453cdc:
  if (__stream == (FILE *)0x0) {
    return (int)__s - (int)param_1;
  }
  do {
    pcVar2 = fgets(local_428,0x400,__stream);
    if ((pcVar2 == (char *)0x0) || ((int)param_2 < 3000)) {
      if (__stream != (FILE *)0x0) {
        fclose(__stream);
        return (int)__s - (int)param_1;
      }
      goto LAB_00453e20;
    }
    iVar4 = 0;
    pcVar2 = local_428;
    cVar1 = local_428[0];
    while (cVar1 != '\0') {
      if (cVar1 == ':') {
        iVar4 = iVar4 + 1;
        if (iVar4 != 3) {
          if (iVar4 != 4) goto LAB_00453d40;
          *pcVar2 = '\0';
          pcVar2 = pcVar2 + 1;
          break;
        }
        *pcVar2 = '\0';
        __s1 = pcVar2 + 1;
        cVar1 = *__s1;
        if (cVar1 != ' ') goto LAB_00453d44;
        do {
          __s1 = __s1 + 1;
          cVar1 = *__s1;
          pcVar2 = __s1;
        } while (cVar1 == ' ');
      }
      else {
LAB_00453d40:
        cVar1 = pcVar2[1];
LAB_00453d44:
        pcVar2 = pcVar2 + 1;
      }
    }
    iVar4 = strcmp(__s1,"ERROR");
    if (iVar4 != 0) goto LAB_00453cdc;
    cVar1 = *pcVar2;
    pcVar5 = pcVar2;
    while (cVar1 != '\0') {
      if (cVar1 != '\'') {
        if (cVar1 != '\n') goto LAB_00453d98;
LAB_00453ddc:
        *pcVar5 = '\0';
        break;
      }
      cVar1 = ' ';
      *pcVar5 = ' ';
LAB_00453d98:
      if ((cVar1 == '\r') || (cVar1 == '\n')) goto LAB_00453ddc;
      pcVar5 = pcVar5 + 1;
      cVar1 = *pcVar5;
    }
    if (*pcVar2 == '\0') goto LAB_00453cdc;
    iVar3 = snprintf(__s,param_2,"\"%s <%s\",",pcVar2,local_428);
    iVar4 = param_2 - 1;
    if (iVar3 < (int)param_2) {
      iVar4 = iVar3;
    }
    __s = __s + iVar4;
    param_2 = param_2 - iVar4;
    if (__stream == (FILE *)0x0) {
LAB_00453e20:
      return (int)__s - (int)param_1;
    }
  } while( true );
}

