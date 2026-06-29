/* 
 * Function: httpd_keep_alive_timeout 
 * Address: 0x414148 
 * Callers:  
 * Callees:  
 */

undefined4 httpd_keep_alive_timeout(int *param_1)

{
  undefined4 in_v0;
  int iVar1;
  int *piVar2;
  
  if (param_1 == (int *)0x0) {
    return in_v0;
  }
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

