/* 
 * Function: read_export_sysmessage_file 
 * Address: 0x469be8 
 * Callers:  
 * Callees:  
 */

/* WARNING: Type propagation algorithm not settling */

int read_export_sysmessage_file(char *param_1,char *param_2,int param_3)

{
  char cVar1;
  char cVar2;
  FILE *__stream;
  char *pcVar3;
  char *pcVar4;
  char *pcVar5;
  int iVar6;
  char *__s;
  int iVar7;
  char local_420 [1024];
  
  __stream = fopen(param_1,"r");
  iVar7 = 0;
  __s = param_2;
LAB_00469c44:
  if (__stream == (FILE *)0x0) goto LAB_00469e00;
  pcVar3 = fgets(local_420,0x400,__stream);
  if (pcVar3 != (char *)0x0) {
    iVar6 = 0;
    pcVar3 = local_420;
    cVar2 = local_420[0];
    if (local_420[0] == '\0') {
      cVar1 = '\0';
      pcVar4 = local_420;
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
            pcVar3 = pcVar3 + 1;
            cVar1 = *pcVar3;
            pcVar4 = pcVar3;
            break;
          }
        }
        pcVar3 = pcVar3 + 1;
        cVar1 = '\0';
        cVar2 = *pcVar3;
        pcVar4 = pcVar3;
      } while (*pcVar3 != '\0');
    }
joined_r0x00469ce8:
    cVar2 = '\0';
    pcVar5 = pcVar3;
    if (cVar1 != '\0') {
      if (cVar1 == '[') {
        *pcVar3 = '\0';
        cVar1 = pcVar3[1];
        pcVar3 = pcVar3 + 1;
      }
      else {
        if (cVar1 == ':') {
          *pcVar3 = '\0';
          pcVar3 = pcVar3 + 2;
          cVar2 = *pcVar3;
          pcVar5 = pcVar3;
          goto joined_r0x00469d40;
        }
        cVar1 = pcVar3[1];
        pcVar3 = pcVar3 + 1;
      }
      goto joined_r0x00469ce8;
    }
joined_r0x00469d40:
    do {
      if (cVar2 == '\0') goto LAB_00469db0;
      if (cVar2 != '\'') {
        if (cVar2 != '\n') goto LAB_00469d68;
LAB_00469dac:
        *pcVar3 = '\0';
        goto LAB_00469db0;
      }
      cVar2 = ' ';
      *pcVar3 = ' ';
LAB_00469d68:
      if ((cVar2 == '\r') || (cVar2 == '\n')) goto LAB_00469dac;
      pcVar3 = pcVar3 + 1;
      cVar2 = *pcVar3;
    } while( true );
  }
  goto LAB_00469dec;
LAB_00469db0:
  if (*pcVar5 != '\0') {
    iVar6 = sprintf(__s,"%s\t%s\t%s\r\n",local_420,pcVar4,pcVar5);
    iVar7 = iVar7 + iVar6;
    __s = __s + iVar6;
    if (param_3 - iVar7 < 3000) {
LAB_00469dec:
      if (__stream != (FILE *)0x0) {
        fclose(__stream);
      }
LAB_00469e00:
      return (int)__s - (int)param_2;
    }
  }
  goto LAB_00469c44;
}

