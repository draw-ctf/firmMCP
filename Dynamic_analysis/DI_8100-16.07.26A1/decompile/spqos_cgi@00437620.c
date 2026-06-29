/* 
 * Function: spqos_cgi 
 * Address: 0x437620 
 * Callers:  
 * Callees: 0x40f5f4(httpd_cgi_ret), 0x42c770(find_file_head), 0x42c7c8(find_file_end) 
 */

void spqos_cgi(char *param_1,int param_2)

{
  char cVar1;
  char *pcVar2;
  undefined1 *puVar3;
  size_t __n;
  int iVar4;
  int iVar5;
  int iVar6;
  char *pcVar7;
  undefined4 *puVar8;
  uint uVar9;
  int iVar10;
  char acStack_36638 [102400];
  undefined4 uStack_1d638;
  undefined4 uStack_1d634;
  undefined2 uStack_1d630;
  undefined4 auStack_1c238 [512];
  undefined4 auStack_1ba38 [128];
  char acStack_1b838 [20992];
  undefined1 auStack_16638 [81407];
  char local_2839 [10241];
  char local_38 [16];
  
  local_38[0xc] = '\0';
  local_38[0xd] = '\0';
  local_38[0xe] = '\0';
  local_38[0xf] = '\0';
  local_38[0] = '\0';
  local_38[1] = '\0';
  local_38[2] = '\0';
  local_38[3] = '\0';
  local_38[4] = '\0';
  local_38[5] = '\0';
  local_38[6] = '\0';
  local_38[7] = '\0';
  local_38[8] = '\0';
  local_38[9] = '\0';
  local_38[10] = '\0';
  local_38[0xb] = '\0';
  snprintf(local_38,0x10,"sqos_%s",param_1);
  iVar10 = *(int *)(param_2 + 0x19220);
  pcVar2 = (char *)find_file_head(param_2,*(undefined4 *)(param_2 + 0x192a8),iVar10);
  if ((pcVar2 != (char *)0x0) &&
     (puVar3 = (undefined1 *)
               find_file_end(param_2,pcVar2,iVar10 - ((int)pcVar2 - *(int *)(param_2 + 0x192a8))),
     puVar3 != (undefined1 *)0x0)) {
    *puVar3 = 0;
    jhl_parm_get(local_38,acStack_1b838,0x19000);
    iVar10 = strcmp(acStack_1b838," ");
    if (iVar10 == 0) {
      acStack_1b838[0] = '\0';
    }
    iVar10 = 0;
    uVar9 = 0;
    pcVar7 = pcVar2;
    if (0 < (int)puVar3 - (int)pcVar2) {
      do {
        cVar1 = *pcVar7;
        iVar10 = iVar10 + 1;
        if ((cVar1 != '\r') && (pcVar7 = acStack_36638 + uVar9, cVar1 != '\n')) {
          uVar9 = uVar9 + 1;
          *pcVar7 = cVar1;
          if (0x18ffe < uVar9) break;
        }
        pcVar7 = pcVar2 + iVar10;
      } while (iVar10 < (int)puVar3 - (int)pcVar2);
    }
    acStack_36638[uVar9] = '\0';
    __n = strlen(param_1);
    iVar10 = strncmp(acStack_36638,param_1,__n);
    if (iVar10 == 0) {
      iVar10 = split_string(acStack_36638 + __n,0x3c,auStack_1c238,0x200);
      if (0 < iVar10) {
        puVar3 = auStack_16638;
        do {
          while( true ) {
            strncpy((char *)&uStack_1d638,*(char **)(puVar3 + -0x5c00),0x1400);
            iVar4 = split_string(*(undefined4 *)(puVar3 + -0x5c00),0x7c,auStack_1ba38,0x80);
            if ((9 < iVar4) &&
               (iVar5 = nvparm_find_str(acStack_1b838,0x3c,0x13,auStack_1ba38[0],0x7c,0), iVar5 == 0
               )) break;
            iVar10 = iVar10 + -1;
            puVar3 = puVar3 + 4;
            if (iVar10 == 0) goto LAB_004379e8;
          }
          set_qos_to_kernel(param_1,&DAT_0057fdc4,auStack_1ba38);
          iVar5 = 0;
          if (0 < iVar4) {
            puVar8 = auStack_1ba38;
            do {
              iVar6 = sprintf(local_2839 + iVar5 + 1,"%s|",*puVar8);
              iVar4 = iVar4 + -1;
              iVar5 = iVar5 + iVar6;
              puVar8 = puVar8 + 1;
            } while (iVar4 != 0);
          }
          local_2839[iVar5] = '<';
          local_2839[iVar5 + 1] = '\0';
          iVar10 = iVar10 + -1;
          strcat(acStack_1b838,local_2839 + 1);
          puVar3 = puVar3 + 4;
        } while (iVar10 != 0);
      }
LAB_004379e8:
      jhl_parm_set(local_38,acStack_1b838);
      jhl_parm_commit();
      uStack_1d634 = 0xa6b9c9b3;
      uStack_1d638 = 0xbbbde1cc;
      uStack_1d630 = 0x21;
      httpd_cgi_ret(param_2,&uStack_1d638,9,4);
      return;
    }
  }
  iVar10 = sprintf((char *)&uStack_1d638,&DAT_00580454,"Error reading file");
  httpd_cgi_ret(param_2,&uStack_1d638,iVar10,4);
  return;
}

