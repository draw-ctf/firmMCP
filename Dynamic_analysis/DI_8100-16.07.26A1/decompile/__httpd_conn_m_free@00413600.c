/* 
 * Function: __httpd_conn_m_free 
 * Address: 0x413600 
 * Callers: 0x413624(httpd_conn_close) 
 * Callees:  
 */

void __httpd_conn_m_free(void *param_1)

{
  if (param_1 == (void *)0x0) {
    return;
  }
  if (param_1 == (void *)0x0) {
    return;
  }
  all_mem_malloc_num = all_mem_malloc_num + -1;
  free(param_1);
  return;
}

