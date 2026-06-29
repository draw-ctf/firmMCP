/* 
 * Function: httpd_send_referer 
 * Address: 0x40d2e4 
 * Callers: 0x40d3b0(FUN_0040d3b0) 
 * Callees: 0x40cef8(httpd_send_data_alloc), 0x413624(httpd_conn_close) 
 */

void httpd_send_referer(int param_1)

{
  size_t sVar1;
  int iVar2;
  char acStack_410 [1024];
  
  sprintf(acStack_410,re_httphead_str1,gl_referer,gl_referer);
  *(undefined1 *)(param_1 + 0x19) = 2;
  *(undefined4 *)(param_1 + 0x19230) = 0;
  sVar1 = strlen(acStack_410);
  iVar2 = httpd_send_data_alloc(param_1,acStack_410,sVar1);
  if ((iVar2 == 0) && (*(int *)(param_1 + 0x1922c) == 0)) {
    httpd_conn_close(param_1);
    return;
  }
  return;
}

