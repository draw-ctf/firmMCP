/* 
 * Function: exit_clean 
 * Address: 0x4122a8 
 * Callers: 0x413b14(main) 
 * Callees:  
 */

void exit_clean(void)

{
  undefined4 *puVar1;
  undefined4 *puVar2;
  
  if (DAT_005d1104 != -1) {
    close_socket(DAT_005d1104);
    DAT_005d1104 = -1;
  }
  if (DAT_005d1100 != -1) {
    close_socket(DAT_005d1100);
    DAT_005d1100 = -1;
  }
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

