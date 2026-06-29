/* 
 * Function: put_file_cgi 
 * Address: 0x425cd4 
 * Callers: 0x426250(ca_crt_cgi), 0x4262f0(dh1024_pem_cgi), 0x426390(server_crt_cgi), 0x426430(server_key_cgi) 
 * Callees: 0x40f5f4(httpd_cgi_ret), 0x42c770(find_file_head), 0x42c7c8(find_file_end) 
 */

void put_file_cgi(int param_1,undefined4 param_2,undefined4 param_3)

{
  int iVar1;
  int iVar2;
  int iVar3;
  char *pcVar4;
  undefined4 local_c20;
  undefined4 local_c1c;
  undefined2 local_c18;
  char acStack_820 [2048];
  
  iVar3 = *(int *)(param_1 + 0x19220);
  pcVar4 = "Error reading file";
  iVar1 = find_file_head(param_1,*(undefined4 *)(param_1 + 0x192a8),iVar3);
  if (iVar1 != 0) {
    iVar3 = find_file_end(param_1,iVar1,iVar3 - (iVar1 - *(int *)(param_1 + 0x192a8)));
    if (iVar3 != 0) {
      iVar2 = f_write(param_2,iVar1,iVar3 - iVar1,0,param_3);
      if (iVar2 == iVar3 - iVar1) {
        local_c1c = 0xa6b9c9b3;
        local_c18 = 0x21;
        local_c20 = 0xbbbde1cc;
        iVar1 = sprintf(acStack_820,&DAT_00580a40,&local_c20);
        httpd_cgi_ret(param_1,acStack_820,iVar1,4);
        return;
      }
      pcVar4 = "Error writing temporary file";
    }
  }
  sprintf((char *)&local_c20,&DAT_00580454,pcVar4);
  iVar1 = sprintf(acStack_820,&DAT_00580a40,&local_c20);
  httpd_cgi_ret(param_1,acStack_820,iVar1,4);
  return;
}

