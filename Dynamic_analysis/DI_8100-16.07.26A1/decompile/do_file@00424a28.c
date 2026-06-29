/* 
 * Function: do_file 
 * Address: 0x424a28 
 * Callers: 0x40e2e4(httpd_send_continue), 0x424b04(upnp_data_send), 0x425868(ovpn_state_data), 0x425a84(read_file_buf), 0x4421c4(wayosparm_cfg), 0x442408(restore_cgi) 
 * Callees:  
 */

int do_file(char *param_1,int param_2,int param_3)

{
  FILE *__stream;
  int iVar1;
  size_t __n;
  undefined1 auStack_418 [1024];
  
  __stream = fopen(param_1,"r");
  iVar1 = 0;
  if (__stream == (FILE *)0x0) {
    iVar1 = 0;
  }
  else {
    while( true ) {
      __n = fread(auStack_418,1,0x400,__stream);
      if (((int)__n < 1) || (param_3 < (int)(__n + iVar1))) break;
      memcpy((void *)(param_2 + iVar1),auStack_418,__n);
      iVar1 = __n + iVar1;
    }
    fclose(__stream);
  }
  return iVar1;
}

