/* 
 * Function: __httpd_conn_all_close_socket 
 * Address: 0x412208 
 * Callers:  
 * Callees: 0x412188(httpd_conn_epoll_del) 
 */

void __httpd_conn_all_close_socket(void)

{
  undefined4 *puVar1;
  undefined4 *puVar2;
  
  puVar1 = ll_httpd_conn_used;
  if ((undefined4 **)ll_httpd_conn_used != &ll_httpd_conn_used) {
    do {
      puVar2 = (undefined4 *)*puVar1;
      if (puVar1[0x6490] != -1) {
        httpd_conn_epoll_del(puVar1);
        close_socket(puVar1[0x6490]);
        puVar1[0x6490] = 0xffffffff;
      }
      puVar1 = puVar2;
    } while ((undefined4 **)puVar2 != &ll_httpd_conn_used);
  }
  return;
}

