/* 
 * Function: mrprot_cgi 
 * Address: 0x462b10 
 * Callers:  
 * Callees: 0x40f5f4(httpd_cgi_ret), 0x42c770(find_file_head), 0x42c7c8(find_file_end) 
 */

void mrprot_cgi(int param_1)

{
  char cVar1;
  char *pcVar2;
  undefined1 *puVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  char *pcVar7;
  undefined4 *puVar8;
  uint uVar9;
  int iVar10;
  char acStack_36628 [102400];
  undefined4 uStack_1d628;
  undefined4 uStack_1d624;
  undefined2 uStack_1d620;
  undefined4 auStack_1c228 [512];
  undefined4 auStack_1ba28 [128];
  char acStack_1b828 [20992];
  undefined1 auStack_16628 [81407];
  char local_2829 [10241];
  
  iVar10 = *(int *)(param_1 + 0x19220);
  pcVar2 = (char *)find_file_head(param_1,*(undefined4 *)(param_1 + 0x192a8),iVar10);
  if ((pcVar2 == (char *)0x0) ||
     (puVar3 = (undefined1 *)
               find_file_end(param_1,pcVar2,iVar10 - ((int)pcVar2 - *(int *)(param_1 + 0x192a8))),
     puVar3 == (undefined1 *)0x0)) {
    iVar10 = sprintf((char *)&uStack_1d628,&DAT_00580454,"Error reading file");
    httpd_cgi_ret(param_1,&uStack_1d628,iVar10,4);
    return;
  }
  *puVar3 = 0;
  jhl_parm_get("mrprot",acStack_1b828,0x19000);
  iVar10 = strcmp(acStack_1b828," ");
  if (iVar10 == 0) {
    acStack_1b828[0] = '\0';
  }
  iVar10 = 0;
  uVar9 = 0;
  pcVar7 = pcVar2;
  if (0 < (int)puVar3 - (int)pcVar2) {
    do {
      cVar1 = *pcVar7;
      iVar10 = iVar10 + 1;
      if ((cVar1 != '\r') && (pcVar7 = acStack_36628 + uVar9, cVar1 != '\n')) {
        uVar9 = uVar9 + 1;
        *pcVar7 = cVar1;
        if (0x18ffe < uVar9) break;
      }
      pcVar7 = pcVar2 + iVar10;
    } while (iVar10 < (int)puVar3 - (int)pcVar2);
  }
  acStack_36628[uVar9] = '\0';
  iVar10 = split_string(acStack_36628,0x3c,auStack_1c228,0x200);
  if (0 < iVar10) {
    puVar3 = auStack_16628;
    do {
      while( true ) {
        strncpy((char *)&uStack_1d628,*(char **)(puVar3 + -0x5c00),0x1400);
        iVar4 = split_string(*(undefined4 *)(puVar3 + -0x5c00),0x7c,auStack_1ba28,0x80);
        if ((9 < iVar4) &&
           (iVar5 = nvparm_find_str(acStack_1b828,0x3c,0x10,auStack_1ba28[0],0x7c,0), iVar5 == 0))
        break;
        iVar10 = iVar10 + -1;
        puVar3 = puVar3 + 4;
        if (iVar10 == 0) goto LAB_00462e10;
      }
      set_rule_to_kernel(&DAT_0057fdac,&DAT_0057fdc4,auStack_1ba28);
      iVar5 = 0;
      if (0 < iVar4) {
        puVar8 = auStack_1ba28;
        do {
          iVar6 = sprintf(local_2829 + iVar5 + 1,"%s|",*puVar8);
          iVar4 = iVar4 + -1;
          iVar5 = iVar5 + iVar6;
          puVar8 = puVar8 + 1;
        } while (iVar4 != 0);
      }
      local_2829[iVar5 + 1] = '\0';
      local_2829[iVar5] = '<';
      iVar10 = iVar10 + -1;
      strcat(acStack_1b828,local_2829 + 1);
      puVar3 = puVar3 + 4;
    } while (iVar10 != 0);
  }
LAB_00462e10:
  jhl_parm_set("mrprot",acStack_1b828);
  jhl_parm_commit();
  uStack_1d628 = 0xbbbde1cc;
  uStack_1d620 = 0x21;
  uStack_1d624 = 0xa6b9c9b3;
  httpd_cgi_ret(param_1,&uStack_1d628,9,4);
  return;
}

