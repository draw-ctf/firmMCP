/* 
 * Function: httpd_conn_epoll_del 
 * Address: 0x412188 
 * Callers: 0x412208(__httpd_conn_all_close_socket), 0x413624(httpd_conn_close) 
 * Callees:  
 */

undefined4 httpd_conn_epoll_del(int param_1)

{
  (&array_conn)[*(int *)(param_1 + 0x19258) * 2] = 0xffffffff;
  return 0;
}

