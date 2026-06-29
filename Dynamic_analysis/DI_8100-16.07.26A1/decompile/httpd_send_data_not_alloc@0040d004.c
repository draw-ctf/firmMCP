/* 
 * Function: httpd_send_data_not_alloc 
 * Address: 0x40d004 
 * Callers: 0x40f5f4(httpd_cgi_ret), 0x4117d8(httpd_send_mime_file) 
 * Callees: 0x4125d0(httpd_conn_epoll_write), 0x4135d0(mem_free), 0x413624(httpd_conn_close) 
 */

undefined4 httpd_send_data_not_alloc(int param_1,void *param_2,size_t param_3)

{
  ssize_t sVar1;
  int iVar2;
  undefined4 uVar3;
  
  sVar1 = send(*(int *)(param_1 + 0x19240),param_2,param_3,0);
  if (sVar1 < 0) {
    mem_free(param_2);
    httpd_conn_close(param_1);
    uVar3 = 0xffffffff;
  }
  else if (sVar1 < (int)param_3) {
    *(int *)(param_1 + 0x19224) = (int)param_2 + sVar1;
    *(size_t *)(param_1 + 0x1922c) = param_3 - sVar1;
    *(undefined1 *)(param_1 + 0x1a) = 1;
    *(void **)(param_1 + 0x19228) = param_2;
    iVar2 = httpd_conn_epoll_write(param_1);
    uVar3 = 0;
    if (iVar2 != 0) {
      httpd_conn_close(param_1);
      uVar3 = 0xffffffff;
    }
  }
  else {
    *(undefined4 *)(param_1 + 0x1922c) = 0;
    mem_free(param_2);
    uVar3 = 0;
  }
  return uVar3;
}

