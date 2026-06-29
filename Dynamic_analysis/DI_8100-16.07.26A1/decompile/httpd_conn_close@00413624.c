/* 
 * Function: httpd_conn_close 
 * Address: 0x413624 
 * Callers: 0x40ce38(httpd_send_data), 0x40cef8(httpd_send_data_alloc), 0x40d004(httpd_send_data_not_alloc), 0x40d11c(httpd_send_data_const), 0x40d1f0(httpd_send_data_file), 0x40d2e4(httpd_send_referer), 0x40e1c8(httpd_dowith_post), 0x40e2e4(httpd_send_continue), 0x40f5f4(httpd_cgi_ret), 0x410c48(httpd_send_file), 0x4110e4(httpd_do_recv), 0x4117d8(httpd_send_mime_file), 0x411afc(httpd_send_html_file), 0x413864(httpd_poll), 0x415d38(httpd_send_realm), 0x415eb0(httpd_send_realm_admin), 0x457258(usb_upload_do_rcv) 
 * Callees: 0x41202c(httpd_release_caches), 0x412154(__httpd_out_hash), 0x412188(httpd_conn_epoll_del), 0x4135d0(mem_free), 0x413600(__httpd_conn_m_free) 
 */

undefined4 httpd_conn_close(int *param_1)

{
  int iVar1;
  int *piVar2;
  
  if (param_1[0x64a4] != 0) {
    del_timer();
  }
  if (param_1[0x6490] != -1) {
    httpd_conn_epoll_del(param_1);
    close_socket(param_1[0x6490]);
    param_1[0x6490] = -1;
  }
  if (*(char *)((int)param_1 + 0x1a) == '\x01') {
    mem_free(param_1[0x648a]);
  }
  if (param_1[0x64aa] != 0) {
    mem_free();
    param_1[0x64aa] = 0;
  }
  if ((FILE *)param_1[0x64b1] != (FILE *)0x0) {
    fclose((FILE *)param_1[0x64b1]);
    param_1[0x64b1] = 0;
    param_1[0x68b2] = 0;
    httpd_release_caches();
  }
  if ((FILE *)param_1[0x68b3] != (FILE *)0x0) {
    fclose((FILE *)param_1[0x68b3]);
    param_1[0x68b3] = 0;
    httpd_release_caches();
  }
  if (param_1[0x68b4] == 0) {
    param_1[0x648b] = 0;
    param_1[0x68b5] = 0;
    param_1[0x68b2] = 0;
    __httpd_out_hash(param_1);
    piVar2 = (int *)param_1[1];
    iVar1 = *param_1;
    *piVar2 = iVar1;
    *param_1 = 0x100100;
    *(int **)(iVar1 + 4) = piVar2;
    param_1[1] = (int)&DAT_00200200;
    __httpd_conn_m_free(param_1);
    ll_httpd_conn_dd_num = ll_httpd_conn_dd_num + -1;
    return 0;
  }
  mem_free();
  param_1[0x68b4] = 0;
  param_1[0x648b] = 0;
  param_1[0x68b5] = 0;
  param_1[0x68b2] = 0;
  __httpd_out_hash(param_1);
  piVar2 = (int *)param_1[1];
  iVar1 = *param_1;
  *piVar2 = iVar1;
  *param_1 = 0x100100;
  *(int **)(iVar1 + 4) = piVar2;
  param_1[1] = (int)&DAT_00200200;
  __httpd_conn_m_free(param_1);
  ll_httpd_conn_dd_num = ll_httpd_conn_dd_num + -1;
  return 0;
}

