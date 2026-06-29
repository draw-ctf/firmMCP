/* 
 * Function: export_read_sysmessage_file 
 * Address: 0x459350 
 * Callers:  
 * Callees:  
 */

/* WARNING: Type propagation algorithm not settling */

int export_read_sysmessage_file(char *param_1,int param_2)

{
  char cVar1;
  char cVar2;
  FILE *__stream;
  char *pcVar3;
  char *__s1;
  char *pcVar4;
  int iVar5;
  char *__s;
  int iVar6;
  char local_428 [1024];
  
  __stream = fopen("/var/log/messages","r");
  iVar6 = 0;
  __s = param_1;
LAB_004593c4:
  if (__stream == (FILE *)0x0) goto LAB_0045959c;
  pcVar3 = fgets(local_428,0x400,__stream);
  if (pcVar3 != (char *)0x0) {
    iVar5 = 0;
    pcVar3 = local_428;
    cVar2 = local_428[0];
    if (local_428[0] == '\0') {
      cVar1 = '\0';
      __s1 = local_428;
    }
    else {
      do {
        if (cVar2 == ' ') {
          if ((iVar5 == 0) && (pcVar3[1] == ' ')) {
            pcVar3 = pcVar3 + 1;
          }
          iVar5 = iVar5 + 1;
          if (iVar5 == 3) {
            *pcVar3 = '\0';
          }
          if (iVar5 == 5) {
            *pcVar3 = '\0';
            pcVar3 = pcVar3 + 1;
            cVar1 = *pcVar3;
            __s1 = pcVar3;
            break;
          }
        }
        pcVar3 = pcVar3 + 1;
        cVar1 = '\0';
        cVar2 = *pcVar3;
        __s1 = pcVar3;
      } while (*pcVar3 != '\0');
    }
joined_r0x00459468:
    cVar2 = '\0';
    pcVar4 = pcVar3;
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
          pcVar4 = pcVar3;
          goto joined_r0x004594c0;
        }
        cVar1 = pcVar3[1];
        pcVar3 = pcVar3 + 1;
      }
      goto joined_r0x00459468;
    }
joined_r0x004594c0:
    do {
      if (cVar2 == '\0') goto LAB_00459530;
      if (cVar2 != '\'') {
        if (cVar2 != '\n') goto LAB_004594e8;
LAB_0045952c:
        *pcVar3 = '\0';
        goto LAB_00459530;
      }
      cVar2 = ' ';
      *pcVar3 = ' ';
LAB_004594e8:
      if ((cVar2 == '\r') || (cVar2 == '\n')) goto LAB_0045952c;
      pcVar3 = pcVar3 + 1;
      cVar2 = *pcVar3;
    } while( true );
  }
  goto LAB_00459588;
LAB_00459530:
  if ((*pcVar4 != '\0') && (iVar5 = strcmp(__s1,"kernel"), iVar5 != 0)) {
    iVar5 = sprintf(__s,&DAT_00586c68,local_428,__s1,pcVar4);
    iVar6 = iVar6 + iVar5;
    __s = __s + iVar5;
    if (param_2 - iVar6 < 3000) {
LAB_00459588:
      if (__stream != (FILE *)0x0) {
        fclose(__stream);
      }
LAB_0045959c:
      return (int)__s - (int)param_1;
    }
  }
  goto LAB_004593c4;
}

