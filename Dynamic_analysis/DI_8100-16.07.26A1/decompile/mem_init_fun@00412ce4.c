/* 
 * Function: mem_init_fun 
 * Address: 0x412ce4 
 * Callers: 0x413b14(main) 
 * Callees: 0x40dc98(httpd_file_init), 0x4120d8(httpd_mem_init), 0x482d60(httpd_file_ext_init), 0x482dd0(httpd_cgi_ext_init) 
 */

undefined4 mem_init_fun(void)

{
  jiffies_init();
  init_timers_cpu();
  httpd_mem_init();
  httpd_file_init();
  httpd_file_ext_init();
  httpd_cgi_ext_init();
  return 0;
}

