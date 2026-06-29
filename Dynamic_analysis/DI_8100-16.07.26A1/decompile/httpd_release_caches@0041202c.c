/* 
 * Function: httpd_release_caches 
 * Address: 0x41202c 
 * Callers: 0x40e5a4(httpd_enable_write), 0x413624(httpd_conn_close), 0x413e2c(httpd_conn_send_finish), 0x457258(usb_upload_do_rcv) 
 * Callees:  
 */

void httpd_release_caches(void)

{
  sync();
  sync();
                    /* WARNING: Could not recover jumptable at 0x00412074. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  system("echo 3 > /proc/sys/vm/drop_caches");
  return;
}

