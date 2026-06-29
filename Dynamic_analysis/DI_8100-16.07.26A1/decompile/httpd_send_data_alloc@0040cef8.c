/* 
 * Function: httpd_send_data_alloc 
 * Address: 0x40cef8 
 * Callers: 0x40d2e4(httpd_send_referer), 0x40dd80(httpd_send_info), 0x40e9d0(httpd_send_big_file), 0x40ef18(httpd_start), 0x40f398(FUN_0040f398), 0x40f5f4(httpd_cgi_ret), 0x4117d8(httpd_send_mime_file), 0x411afc(httpd_send_html_file), 0x415d38(httpd_send_realm), 0x415eb0(httpd_send_realm_admin), 0x42e1fc(getinfo) 
 * Callees: 0x4125d0(httpd_conn_epoll_write), 0x413330(mem_malloc), 0x413624(httpd_conn_close) 
 */

undefined4 httpd_send_data_alloc(int param_1,void *param_2,size_t param_3)

{
  ssize_t sVar1;
  undefined4 uVar2;
  void *__dest;
  int iVar3;
  size_t __n;
  
  sVar1 = send(*(int *)(param_1 + 0x19240),param_2,param_3,0);
  if (sVar1 < 0) {
LAB_0040cff0:
    httpd_conn_close(param_1);
    uVar2 = 0xffffffff;
  }
  else {
    __n = param_3 - sVar1;
    if (sVar1 < (int)param_3) {
      __dest = (void *)mem_malloc(__n);
      *(void **)(param_1 + 0x19228) = __dest;
      memcpy(__dest,(void *)((int)param_2 + sVar1),__n);
      *(size_t *)(param_1 + 0x1922c) = __n;
      *(undefined4 *)(param_1 + 0x19224) = *(undefined4 *)(param_1 + 0x19228);
      *(undefined1 *)(param_1 + 0x1a) = 1;
      iVar3 = httpd_conn_epoll_write(param_1);
      if (iVar3 != 0) goto LAB_0040cff0;
    }
    else {
      *(undefined4 *)(param_1 + 0x1922c) = 0;
    }
    uVar2 = 0;
  }
  return uVar2;
}

