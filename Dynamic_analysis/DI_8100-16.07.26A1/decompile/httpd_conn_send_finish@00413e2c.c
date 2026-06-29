/* 
 * Function: httpd_conn_send_finish 
 * Address: 0x413e2c 
 * Callers: 0x40dd80(httpd_send_info), 0x40e2e4(httpd_send_continue), 0x40e9d0(httpd_send_big_file), 0x40f398(FUN_0040f398), 0x40f5f4(httpd_cgi_ret), 0x4117d8(httpd_send_mime_file), 0x411afc(httpd_send_html_file) 
 * Callees: 0x41202c(httpd_release_caches), 0x4121bc(httpd_conn_epoll_read), 0x4135d0(mem_free) 
 */

undefined4 httpd_conn_send_finish(int *param_1)

{
  int *piVar1;
  int iVar2;
  
  if ((param_1[5] & 1U) == 0) {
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
    if (param_1[0x68b4] != 0) {
      mem_free();
      param_1[0x68b4] = 0;
      param_1[0x648b] = 0;
      param_1[0x68b5] = 0;
      param_1[0x68b2] = 0;
      __httpd_out_hash(param_1);
      piVar1 = (int *)param_1[1];
      iVar2 = *param_1;
      *piVar1 = iVar2;
      *param_1 = 0x100100;
      *(int **)(iVar2 + 4) = piVar1;
      param_1[1] = (int)&DAT_00200200;
      __httpd_conn_m_free(param_1);
      ll_httpd_conn_dd_num = ll_httpd_conn_dd_num + -1;
      return 0;
    }
    param_1[0x648b] = 0;
    param_1[0x68b5] = 0;
    param_1[0x68b2] = 0;
    __httpd_out_hash(param_1);
    piVar1 = (int *)param_1[1];
    iVar2 = *param_1;
    *piVar1 = iVar2;
    *param_1 = 0x100100;
    *(int **)(iVar2 + 4) = piVar1;
    param_1[1] = (int)&DAT_00200200;
    __httpd_conn_m_free(param_1);
    ll_httpd_conn_dd_num = ll_httpd_conn_dd_num + -1;
    return 0;
  }
  if (*(char *)((int)param_1 + 0x1a) == '\x01') {
    mem_free(param_1[0x648a]);
    param_1[0x648a] = 0;
LAB_00413ffc:
    *(undefined1 *)((int)param_1 + 0x1a) = 0;
  }
  else {
    if (*(char *)((int)param_1 + 0x1a) != '\x02') {
      iVar2 = param_1[0x64aa];
      goto joined_r0x0041400c;
    }
    if ((FILE *)param_1[0x64b1] == (FILE *)0x0) goto LAB_00413ffc;
    fclose((FILE *)param_1[0x64b1]);
    param_1[0x68b2] = 0;
    param_1[0x64b1] = 0;
    httpd_release_caches();
    *(undefined1 *)((int)param_1 + 0x1a) = 0;
  }
  iVar2 = param_1[0x64aa];
joined_r0x0041400c:
  if (iVar2 == 0) {
    iVar2 = param_1[0x64a4];
  }
  else {
    mem_free();
    iVar2 = param_1[0x64a4];
    param_1[0x64aa] = 0;
  }
  if (iVar2 != 0) {
    del_timer();
  }
  param_1[4] = 0;
  param_1[5] = 0;
  *(undefined1 *)(param_1 + 6) = 0;
  *(undefined1 *)((int)param_1 + 0x19) = 0;
  param_1[7] = 0;
  param_1[0x6499] = 0;
  param_1[0x6498] = 0;
  param_1[0x649e] = 0;
  param_1[0x649f] = 0;
  param_1[0x649a] = 0;
  param_1[0x648e] = 0;
  param_1[8] = 0;
  param_1[0x648a] = 0;
  *(undefined1 *)((int)param_1 + 0x1a) = 0;
  param_1[0x648b] = 0;
  param_1[0x6489] = 0;
  *(undefined1 *)((int)param_1 + 0x1b) = 0;
  param_1[0x648d] = 0;
  param_1[0x648c] = 0;
  memset(param_1 + 0x88,0,0x19000);
  param_1[0x6488] = 0;
  memset(param_1 + 8,0,0x200);
  param_1[0x64a9] = 0;
  param_1[0x68b2] = 0;
  if ((FILE *)param_1[0x68b3] != (FILE *)0x0) {
    fclose((FILE *)param_1[0x68b3]);
    param_1[0x68b3] = 0;
    httpd_release_caches();
  }
  if (param_1[0x68b4] != 0) {
    mem_free();
    param_1[0x68b4] = 0;
    param_1[0x68b5] = 0;
    memset(param_1 + 0x68b6,0,0x80);
    param_1[0x64a8] = (int)param_1;
    param_1[0x68d6] = 0;
    iVar2 = jiffies_get();
    param_1[0x64a7] = (int)httpd_keep_alive_timeout;
    param_1[0x64a6] = iVar2 + 30000;
    add_timer(param_1 + 0x64a4);
    httpd_conn_epoll_read(param_1);
    return 0;
  }
  param_1[0x68b5] = 0;
  memset(param_1 + 0x68b6,0,0x80);
  param_1[0x64a8] = (int)param_1;
  param_1[0x68d6] = 0;
  iVar2 = jiffies_get();
  param_1[0x64a7] = (int)httpd_keep_alive_timeout;
  param_1[0x64a6] = iVar2 + 30000;
  add_timer(param_1 + 0x64a4);
  httpd_conn_epoll_read(param_1);
  return 0;
}

