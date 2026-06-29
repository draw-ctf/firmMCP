/* 
 * Function: FUN_004705c4 
 * Address: 0x4705c4 
 * Callers:  
 * Callees: 0x40f5f4(httpd_cgi_ret), 0x42c770(find_file_head), 0x42c7c8(find_file_end) 
 */

void FUN_004705c4(int param_1)

{
  int iVar1;
  undefined1 *puVar2;
  int iVar3;
  undefined4 local_418;
  undefined4 local_414;
  undefined2 local_410;
  
  iVar3 = *(int *)(param_1 + 0x19220);
  iVar1 = find_file_head(param_1,*(undefined4 *)(param_1 + 0x192a8),iVar3);
  if (iVar1 != 0) {
    puVar2 = (undefined1 *)
             find_file_end(param_1,iVar1,iVar3 - (iVar1 - *(int *)(param_1 + 0x192a8)));
    if (puVar2 != (undefined1 *)0x0) {
      *puVar2 = 0;
      dns_memberfile_buf(iVar1,0);
      add_cgi_dns_to_kernel();
      jhl_parm_commit();
      local_410 = 0x21;
      local_418 = 0xbbbde1cc;
      local_414 = 0xa6b9c9b3;
      httpd_cgi_ret(param_1,&local_418,9,4);
      return;
    }
  }
  iVar1 = sprintf((char *)&local_418,&DAT_00580454,"Error reading file");
  httpd_cgi_ret(param_1,&local_418,iVar1,4);
  return;
}

