/* 
 * Function: tgfile4_cgi 
 * Address: 0x42780c 
 * Callers:  
 * Callees:  
 */

void tgfile4_cgi(int param_1)

{
  undefined *puVar1;
  undefined1 *puVar2;
  int iVar3;
  char *pcVar4;
  undefined4 uStack_c20;
  undefined4 uStack_c1c;
  undefined2 uStack_c18;
  char acStack_820 [2048];
  
  iVar3 = *(int *)(param_1 + 0x19220);
  pcVar4 = "Error reading file";
  puVar1 = (undefined *)find_file_head(param_1,*(undefined4 *)(param_1 + 0x192a8),iVar3);
  if (puVar1 == (undefined *)0x0) {
LAB_004276ec:
    iVar3 = write_tg_html_to_usb(puVar1,iVar3,"notify_htm_4");
    if (iVar3 != 0) {
      if (pcVar4 != (char *)0x0) {
        sprintf((char *)&uStack_c20,&DAT_00580454,pcVar4);
        iVar3 = sprintf(acStack_820,&DAT_00580d4c,&uStack_c20);
        httpd_cgi_ret(param_1,acStack_820,iVar3,4);
        return;
      }
      goto LAB_00427658;
    }
    puVar1 = &DAT_00580c78;
  }
  else {
    iVar3 = iVar3 - ((int)puVar1 - *(int *)(param_1 + 0x192a8));
    puVar2 = (undefined1 *)find_file_end(param_1,puVar1,iVar3);
    if (puVar2 == (undefined1 *)0x0) goto LAB_004276ec;
    iVar3 = (int)puVar2 - (int)puVar1;
    if (0x2000 < iVar3) {
      pcVar4 = &DAT_00580e08;
      goto LAB_004276ec;
    }
    *puVar2 = 0;
  }
  jhl_parm_set("notify_htm_4",puVar1);
LAB_00427658:
  jhl_parm_commit();
  uStack_c20 = 0xbbbde1cc;
  uStack_c18 = 0x21;
  uStack_c1c = 0xa6b9c9b3;
  iVar3 = sprintf(acStack_820,&DAT_00580d4c,&uStack_c20);
  httpd_cgi_ret(param_1,acStack_820,iVar3,4);
  return;
}

