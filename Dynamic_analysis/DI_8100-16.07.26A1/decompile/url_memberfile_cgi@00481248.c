/* 
 * Function: url_memberfile_cgi 
 * Address: 0x481248 
 * Callers:  
 * Callees: 0x40f5f4(httpd_cgi_ret), 0x413330(mem_malloc), 0x4135d0(mem_free), 0x42c770(find_file_head), 0x42c7c8(find_file_end) 
 */

void url_memberfile_cgi(int param_1)

{
  int iVar1;
  undefined1 *puVar2;
  char *pcVar3;
  char *pcVar4;
  int iVar5;
  undefined4 local_218;
  undefined4 local_214;
  undefined2 local_210;
  
  iVar5 = *(int *)(param_1 + 0x19220);
  iVar1 = find_file_head(param_1,*(undefined4 *)(param_1 + 0x192a8),iVar5);
  if (iVar1 != 0) {
    puVar2 = (undefined1 *)
             find_file_end(param_1,iVar1,iVar5 - (iVar1 - *(int *)(param_1 + 0x192a8)));
    if (puVar2 != (undefined1 *)0x0) {
      *puVar2 = 0;
      url_memberfile_buf(iVar1,0);
      pcVar3 = (char *)mem_malloc(0x100000);
      if (pcVar3 != (char *)0x0) {
        iVar1 = url_member_get(pcVar3,0x100000);
        pcVar4 = pcVar3;
        if (iVar1 == 0) {
          pcVar4 = "";
        }
        jhl_parm_set("url_member",pcVar4);
        jhl_parm_commit();
        mem_free(pcVar3);
      }
      local_210 = 0x21;
      local_218 = 0xbbbde1cc;
      local_214 = 0xa6b9c9b3;
      httpd_cgi_ret(param_1,&local_218,9,4);
      return;
    }
  }
  iVar1 = sprintf((char *)&local_218,&DAT_00580454,"Error reading file");
  httpd_cgi_ret(param_1,&local_218,iVar1,4);
  return;
}

