/* 
 * Function: FUN_00421594 
 * Address: 0x421594 
 * Callers:  
 * Callees: 0x40f5f4(httpd_cgi_ret), 0x42c770(find_file_head), 0x42c7c8(find_file_end) 
 */

void FUN_00421594(int param_1)

{
  char cVar1;
  char *pcVar2;
  undefined1 *puVar3;
  char *pcVar4;
  uint uVar5;
  int iVar6;
  char acStack_33420 [102400];
  undefined4 uStack_1a420;
  undefined4 uStack_1a41c;
  undefined2 uStack_1a418;
  char acStack_19020 [102400];
  
  iVar6 = *(int *)(param_1 + 0x19220);
  pcVar2 = (char *)find_file_head(param_1,*(undefined4 *)(param_1 + 0x192a8),iVar6);
  if ((pcVar2 == (char *)0x0) ||
     (puVar3 = (undefined1 *)
               find_file_end(param_1,pcVar2,iVar6 - ((int)pcVar2 - *(int *)(param_1 + 0x192a8))),
     puVar3 == (undefined1 *)0x0)) {
    iVar6 = sprintf((char *)&uStack_1a420,&DAT_00580454,"Error reading file");
    httpd_cgi_ret(param_1,&uStack_1a420,iVar6,4);
    return;
  }
  *puVar3 = 0;
  jhl_parm_get("portforward",acStack_19020,0x19000);
  iVar6 = 0;
  uVar5 = 0;
  pcVar4 = pcVar2;
  if (0 < (int)puVar3 - (int)pcVar2) {
    do {
      cVar1 = *pcVar4;
      iVar6 = iVar6 + 1;
      if ((cVar1 != '\r') && (pcVar4 = acStack_33420 + uVar5, cVar1 != '\n')) {
        uVar5 = uVar5 + 1;
        *pcVar4 = cVar1;
        if (0x18ffe < uVar5) break;
      }
      pcVar4 = pcVar2 + iVar6;
    } while (iVar6 < (int)puVar3 - (int)pcVar2);
  }
  acStack_33420[uVar5] = '\0';
  strcat(acStack_19020,acStack_33420);
  jhl_parm_set("portforward",acStack_19020);
  jhl_parm_commit();
  jhl_start_firewall();
  uStack_1a420 = 0xbbbde1cc;
  uStack_1a418 = 0x21;
  uStack_1a41c = 0xa6b9c9b3;
  httpd_cgi_ret(param_1,&uStack_1a420,9,4);
  return;
}

