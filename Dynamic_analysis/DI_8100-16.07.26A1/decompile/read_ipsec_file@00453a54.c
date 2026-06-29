/* 
 * Function: read_ipsec_file 
 * Address: 0x453a54 
 * Callers: 0x453ef8(sys_log_data) 
 * Callees:  
 */

int read_ipsec_file(char *param_1,size_t param_2)

{
  char cVar1;
  FILE *__stream;
  char *pcVar2;
  int iVar3;
  char cVar4;
  char *pcVar5;
  int iVar6;
  char *__s;
  char local_418 [1024];
  
  __stream = fopen("/etc/racoon/ipsec.log","r");
  __s = param_1;
LAB_00453ab0:
  if (__stream == (FILE *)0x0) {
    return (int)__s - (int)param_1;
  }
LAB_00453ab8:
  pcVar2 = fgets(local_418,0x400,__stream);
  if ((pcVar2 != (char *)0x0) && (2999 < (int)param_2)) {
    iVar6 = 0;
    pcVar2 = local_418;
    cVar4 = local_418[0];
    if (local_418[0] == '\0') {
      cVar1 = '\0';
      pcVar5 = local_418;
    }
    else {
      do {
        if (cVar4 == ':') {
          iVar6 = iVar6 + 1;
          if (iVar6 == 3) {
            *pcVar2 = '\0';
          }
          if (iVar6 == 4) {
            *pcVar2 = '\0';
            pcVar2 = pcVar2 + 1;
            cVar1 = *pcVar2;
            pcVar5 = pcVar2;
            break;
          }
        }
        pcVar2 = pcVar2 + 1;
        cVar1 = '\0';
        cVar4 = *pcVar2;
        pcVar5 = pcVar2;
      } while (*pcVar2 != '\0');
    }
    do {
      if (cVar1 == '\0') goto LAB_00453bbc;
      if (cVar1 != '\'') {
        if (cVar1 != '\n') goto LAB_00453b74;
LAB_00453bb8:
        *pcVar2 = '\0';
        goto LAB_00453bbc;
      }
      cVar1 = ' ';
      *pcVar2 = ' ';
LAB_00453b74:
      if ((cVar1 == '\r') || (cVar1 == '\n')) goto LAB_00453bb8;
      cVar1 = pcVar2[1];
      pcVar2 = pcVar2 + 1;
    } while( true );
  }
  if (__stream != (FILE *)0x0) {
    fclose(__stream);
    return (int)__s - (int)param_1;
  }
  goto LAB_00453bfc;
LAB_00453bbc:
  if (*pcVar5 == '\0') goto LAB_00453ab0;
  iVar3 = snprintf(__s,param_2,"\"%s <%s\",",pcVar5,local_418);
  iVar6 = param_2 - 1;
  if (iVar3 < (int)param_2) {
    iVar6 = iVar3;
  }
  __s = __s + iVar6;
  param_2 = param_2 - iVar6;
  if (__stream == (FILE *)0x0) {
LAB_00453bfc:
    return (int)__s - (int)param_1;
  }
  goto LAB_00453ab8;
}

