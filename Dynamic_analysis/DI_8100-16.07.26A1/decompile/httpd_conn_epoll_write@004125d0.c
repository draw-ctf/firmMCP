/* 
 * Function: httpd_conn_epoll_write 
 * Address: 0x4125d0 
 * Callers: 0x40ce38(httpd_send_data), 0x40cef8(httpd_send_data_alloc), 0x40d004(httpd_send_data_not_alloc), 0x40d11c(httpd_send_data_const), 0x40d1f0(httpd_send_data_file) 
 * Callees:  
 */

undefined4 httpd_conn_epoll_write(int param_1)

{
  int iVar1;
  
  (&DAT_005e9cf4)[*(int *)(param_1 + 0x19258) * 4] = 5;
  iVar1 = jiffies_get();
  mod_timer(param_1 + 0x19290,iVar1 + 5000);
  return 0;
}

