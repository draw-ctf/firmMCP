/* 
 * Function: read_vpnmessage_file 
 * Address: 0x453774 
 * Callers: 0x453ef8(sys_log_data) 
 * Callees:  
 */

int read_vpnmessage_file(char *param_1,size_t param_2)

{
  char cVar1;
  char cVar2;
  FILE *__stream;
  char *pcVar3;
  char *pcVar4;
  int iVar5;
  int iVar6;
  char *__s;
  char local_420 [1024];
  
  __stream = fopen("/var/log/messages","r");
  __s = param_1;
LAB_004537d8:
  do {
    if (__stream == (FILE *)0x0) {
LAB_00453a18:
      return (int)__s - (int)param_1;
    }
    pcVar3 = fgets(local_420,0x400,__stream);
    if ((pcVar3 == (char *)0x0) || ((int)param_2 < 3000)) {
      if (__stream != (FILE *)0x0) {
        fclose(__stream);
      }
      goto LAB_00453a18;
    }
    if (local_420[0] != '\0') {
      pcVar4 = strstr(local_420,"pptpd[");
      pcVar3 = local_420;
      if (pcVar4 == (char *)0x0) goto LAB_004539ac;
LAB_0045382c:
      iVar6 = 0;
      pcVar3 = local_420;
      cVar2 = local_420[0];
      if (local_420[0] == '\0') {
        cVar1 = '\0';
      }
      else {
        do {
          if (cVar2 == ' ') {
            if ((iVar6 == 0) && (pcVar3[1] == ' ')) {
              pcVar3 = pcVar3 + 1;
            }
            iVar6 = iVar6 + 1;
            if (iVar6 == 3) {
              *pcVar3 = '\0';
            }
            if (iVar6 == 5) {
              *pcVar3 = '\0';
              cVar1 = pcVar3[1];
              pcVar3 = pcVar3 + 1;
              break;
            }
          }
          pcVar3 = pcVar3 + 1;
          cVar1 = '\0';
          cVar2 = *pcVar3;
        } while (*pcVar3 != '\0');
      }
      while (cVar2 = '\0', pcVar4 = pcVar3, cVar1 != '\0') {
        while (cVar1 != '[') {
          if (cVar1 == ':') {
            *pcVar3 = '\0';
            pcVar3 = pcVar3 + 1;
            cVar2 = *pcVar3;
            pcVar4 = pcVar3;
            goto joined_r0x00453910;
          }
          pcVar3 = pcVar3 + 1;
          cVar1 = *pcVar3;
          cVar2 = '\0';
          pcVar4 = pcVar3;
          if (cVar1 == '\0') goto joined_r0x00453910;
        }
        *pcVar3 = '\0';
        cVar1 = pcVar3[1];
        pcVar3 = pcVar3 + 1;
      }
joined_r0x00453910:
      do {
        if (cVar2 == '\0') goto LAB_00453980;
        if (cVar2 != '\'') {
          if (cVar2 != '\n') goto LAB_00453938;
LAB_0045397c:
          *pcVar3 = '\0';
          goto LAB_00453980;
        }
        cVar2 = ' ';
        *pcVar3 = ' ';
LAB_00453938:
        if ((cVar2 == '\r') || (cVar2 == '\n')) goto LAB_0045397c;
        pcVar3 = pcVar3 + 1;
        cVar2 = *pcVar3;
      } while( true );
    }
  } while( true );
LAB_00453980:
  if (*pcVar4 != '\0') {
    iVar5 = snprintf(__s,param_2,"\"%s <%s\",",pcVar4,local_420);
    iVar6 = param_2 - 1;
    if (iVar5 < (int)param_2) {
      iVar6 = iVar5;
    }
    __s = __s + iVar6;
    param_2 = param_2 - iVar6;
    pcVar3 = pcVar3 + 1;
  }
  while( true ) {
    if (*pcVar3 == '\0') goto LAB_004537d8;
    pcVar4 = strstr(pcVar3,"pptpd[");
    if (pcVar4 != (char *)0x0) break;
LAB_004539ac:
    pcVar3 = pcVar3 + 1;
  }
  goto LAB_0045382c;
}

