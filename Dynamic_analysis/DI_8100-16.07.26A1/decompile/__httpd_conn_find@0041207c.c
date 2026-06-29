/* 
 * Function: __httpd_conn_find 
 * Address: 0x41207c 
 * Callers: 0x413864(httpd_poll) 
 * Callees:  
 */

int __httpd_conn_find(uint param_1)

{
  int *piVar1;
  
  piVar1 = (int *)(&ll_httpd_conn_hash)[param_1 & 0xfff];
  while( true ) {
    if (piVar1 == (int *)0x0) {
      return 0;
    }
    if (piVar1[0x648e] == param_1) break;
    piVar1 = (int *)*piVar1;
  }
  return (int)(piVar1 + -2);
}

