/* 
 * Function: httpd_conn_epoll_read 
 * Address: 0x4121bc 
 * Callers: 0x413e2c(httpd_conn_send_finish) 
 * Callees:  
 */

undefined4 httpd_conn_epoll_read(int param_1)

{
  (&DAT_005e9cf4)[*(int *)(param_1 + 0x19258) * 4] = 1;
  return 0;
}

