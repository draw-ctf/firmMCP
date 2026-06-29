/* 
 * Function: httpd_send_data_file 
 * Address: 0x40d1f0 
 * Callers: 0x40e9d0(httpd_send_big_file) 
 * Callees: 0x4125d0(httpd_conn_epoll_write), 0x413624(httpd_conn_close) 
 */

undefined4 httpd_send_data_file(int param_1,char *param_2,undefined4 param_3,long param_4)

{
  FILE *__stream;
  int iVar1;
  
  __stream = fopen(param_2,"rb");
  if (__stream != (FILE *)0x0) {
    fseek(__stream,param_4,0);
    *(undefined1 *)(param_1 + 0x1a) = 2;
    *(undefined4 *)(param_1 + 0x1922c) = param_3;
    *(FILE **)(param_1 + 0x192c4) = __stream;
    *(undefined4 *)(param_1 + 0x19224) = 0;
    *(undefined4 *)(param_1 + 0x1a2c8) = 0;
    iVar1 = httpd_conn_epoll_write(param_1);
    if (iVar1 == 0) {
      return 0;
    }
  }
  httpd_conn_close(param_1);
  return 0xffffffff;
}

