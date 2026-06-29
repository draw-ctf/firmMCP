/* 
 * Function: flow_warn_file_cgi 
 * Address: 0x44c304 
 * Callers:  
 * Callees: 0x40f5f4(httpd_cgi_ret), 0x42c770(find_file_head), 0x42c7c8(find_file_end) 
 */

void flow_warn_file_cgi(int param_1)

{
  undefined *puVar1;
  undefined1 *puVar2;
  int iVar3;
  char *pcVar4;
  undefined4 local_418;
  undefined4 local_414;
  undefined2 local_410;
  
  iVar3 = *(int *)(param_1 + 0x19220);
  pcVar4 = "Error reading file";
  puVar1 = (undefined *)find_file_head(param_1,*(undefined4 *)(param_1 + 0x192a8),iVar3);
  if (puVar1 == (undefined *)0x0) {
LAB_0044c430:
    iVar3 = write_tg_html_to_usb(puVar1,iVar3,"flowwarnfile");
    if (iVar3 != 0) {
      if (pcVar4 != (char *)0x0) {
        iVar3 = sprintf((char *)&local_418,&DAT_00580454,pcVar4);
        httpd_cgi_ret(param_1,&local_418,iVar3,4);
        return;
      }
      goto LAB_0044c3bc;
    }
    puVar1 = &DAT_00580c78;
  }
  else {
    iVar3 = iVar3 - ((int)puVar1 - *(int *)(param_1 + 0x192a8));
    puVar2 = (undefined1 *)find_file_end(param_1,puVar1,iVar3);
    if (puVar2 == (undefined1 *)0x0) goto LAB_0044c430;
    iVar3 = (int)puVar2 - (int)puVar1;
    if (0x2000 < iVar3) {
      pcVar4 = &DAT_00580e08;
      goto LAB_0044c430;
    }
    *puVar2 = 0;
  }
  jhl_parm_set("flow_warn_htm",puVar1);
LAB_0044c3bc:
  jhl_parm_commit();
  local_410 = 0x21;
  local_418 = 0xbbbde1cc;
  local_414 = 0xa6b9c9b3;
  httpd_cgi_ret(param_1,&local_418,9,4);
  return;
}

