/* 
 * Function: httpd_send_data_const 
 * Address: 0x40d11c 
 * Callers: 0x411afc(httpd_send_html_file) 
 * Callees: 0x4125d0(httpd_conn_epoll_write), 0x413624(httpd_conn_close) 
 */

undefined4 httpd_send_data_const(int param_1,void *param_2,size_t param_3)

{
  ssize_t sVar1;
  int iVar2;
  
  sVar1 = send(*(int *)(param_1 + 0x19240),param_2,param_3,0);
  if (-1 < sVar1) {
    if ((int)param_3 <= sVar1) {
      *(undefined4 *)(param_1 + 0x1922c) = 0;
      return 0;
    }
    *(size_t *)(param_1 + 0x1922c) = param_3 - sVar1;
    *(int *)(param_1 + 0x19224) = (int)param_2 + sVar1;
    *(void **)(param_1 + 0x19228) = param_2;
    *(undefined1 *)(param_1 + 0x1a) = 0;
    iVar2 = httpd_conn_epoll_write(param_1);
    if (iVar2 == 0) {
      return 0;
    }
  }
  httpd_conn_close(param_1);
  return 0xffffffff;
}

