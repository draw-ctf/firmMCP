/* 
 * Function: httpd_send_data 
 * Address: 0x40ce38 
 * Callers: 0x40e2e4(httpd_send_continue) 
 * Callees: 0x4125d0(httpd_conn_epoll_write), 0x413624(httpd_conn_close) 
 */

undefined4 httpd_send_data(int param_1)

{
  ssize_t sVar1;
  int iVar2;
  undefined4 uVar3;
  
  sVar1 = send(*(int *)(param_1 + 0x19240),*(void **)(param_1 + 0x19224),
               *(size_t *)(param_1 + 0x1922c),0);
  if (sVar1 < 0) {
LAB_0040cee4:
    httpd_conn_close(param_1);
    uVar3 = 0xffffffff;
  }
  else {
    iVar2 = *(int *)(param_1 + 0x1922c) - sVar1;
    *(int *)(param_1 + 0x19224) = *(int *)(param_1 + 0x19224) + sVar1;
    *(int *)(param_1 + 0x1922c) = iVar2;
    if (0 < iVar2) {
      iVar2 = httpd_conn_epoll_write(param_1);
      if (iVar2 != 0) goto LAB_0040cee4;
    }
    uVar3 = 0;
  }
  return uVar3;
}

