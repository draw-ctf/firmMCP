/* 
 * Function: httpd_mem_init 
 * Address: 0x4120d8 
 * Callers: 0x412ce4(mem_init_fun) 
 * Callees:  
 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4 httpd_mem_init(void)

{
  int iVar1;
  undefined4 *puVar2;
  
  puVar2 = &ll_httpd_conn_hash;
  _DAT_005d8404 = &ll_httpd_conn_free;
  ll_httpd_conn_free = &ll_httpd_conn_free;
  DAT_005d83fc = &ll_httpd_conn_used;
  ll_httpd_conn_used = &ll_httpd_conn_used;
  iVar1 = 0xfff;
  do {
    iVar1 = iVar1 + -1;
    *puVar2 = 0;
    puVar2 = puVar2 + 1;
  } while (-1 < iVar1);
  return 0;
}

