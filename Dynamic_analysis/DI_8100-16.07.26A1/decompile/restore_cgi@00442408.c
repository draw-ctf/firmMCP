/* 
 * Function: restore_cgi 
 * Address: 0x442408 
 * Callers:  
 * Callees: 0x40f5f4(httpd_cgi_ret), 0x424a28(do_file), 0x42b73c(jhl_gl_reboot_timer), 0x42bfd0(prepare_upgrade), 0x42c770(find_file_head), 0x42c7c8(find_file_end) 
 */

void restore_cgi(int param_1)

{
  int iVar1;
  int iVar2;
  char *pcVar3;
  char acStack_498 [1024];
  char local_98 [4];
  char local_94 [4];
  char local_90 [4];
  char local_8c [4];
  char local_88 [2];
  char local_86;
  char cStack_58;
  char acStack_57 [63];
  
  iVar2 = *(int *)(param_1 + 0x19220);
  pcVar3 = "Error reading file";
  iVar1 = find_file_head(param_1,*(undefined4 *)(param_1 + 0x192a8),iVar2);
  if ((iVar1 != 0) &&
     (iVar2 = find_file_end(param_1,iVar1,iVar2 - (iVar1 - *(int *)(param_1 + 0x192a8))), iVar2 != 0
     )) {
    iVar2 = iVar2 - iVar1;
    if (0x1fffc0 < iVar2 - 0x40U) {
      pcVar3 = "Invalid file";
      goto joined_r0x00442598;
    }
    local_98[0] = '/';
    local_98[1] = 't';
    local_98[2] = 'm';
    local_98[3] = 'p';
    local_86 = '\0';
    local_94[0] = '/';
    local_94[1] = 'r';
    local_94[2] = 'e';
    local_94[3] = 's';
    local_90[0] = 't';
    local_90[1] = 'o';
    local_90[2] = 'r';
    local_90[3] = 'e';
    local_8c[0] = 'X';
    local_8c[1] = 'X';
    local_8c[2] = 'X';
    local_8c[3] = 'X';
    local_88[0] = 'X';
    local_88[1] = 'X';
    mkstemp(local_98);
    iVar1 = f_write(local_98,iVar1,iVar2,0,0x180);
    if (iVar1 == iVar2) {
      prepare_upgrade();
      DAT_005d4930 = local_98;
      sprintf(&cStack_58,">%s.msg",local_98);
      iVar1 = _eval(&PTR_s_nvram_005d4928,&cStack_58,0,0);
      if (iVar1 == 0) {
        pcVar3 = (char *)0x0;
      }
      else {
        do_file(acStack_57,acStack_498,0x400);
        pcVar3 = (char *)0x0;
        unlink(acStack_57);
      }
    }
    else {
      pcVar3 = "Error writing temporary file";
    }
  }
joined_r0x00442598:
  if (local_98[0] != '\0') {
    unlink(local_98);
  }
  if (pcVar3 == (char *)0x0) {
    jhl_gl_reboot_timer(2000);
    jhl_parm_commit_real();
    sprintf(acStack_498,"/upgrade_info.htm?msg=%s",&DAT_00584590);
    httpd_cgi_ret(param_1,acStack_498,0,2);
    return;
  }
  iVar1 = sprintf(acStack_498,&DAT_00580454,pcVar3);
  httpd_cgi_ret(param_1,acStack_498,iVar1,4);
  return;
}

