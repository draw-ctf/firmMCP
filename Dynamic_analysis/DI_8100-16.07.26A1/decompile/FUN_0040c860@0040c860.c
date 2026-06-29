/* 
 * Function: FUN_0040c860 
 * Address: 0x40c860 
 * Callers: 0x410780(httpd_send_usb_file), 0x410e48(httpd_dowith_get), 0x4110e4(httpd_do_recv) 
 * Callees:  
 */

void FUN_0040c860(char *param_1)

{
  char *__s;
  undefined1 local_28 [8];
  
  do {
    __s = strpbrk(param_1,"%+");
    if (__s == (char *)0x0) {
      return;
    }
    while( true ) {
      param_1 = __s + 1;
      if (*__s == '%') break;
      if (*__s == '+') {
        __s = param_1;
      }
      __s = strpbrk(__s,"%+");
      if (__s == (char *)0x0) {
        return;
      }
    }
    sscanf(param_1,"%02x",local_28);
    *__s = (char)local_28._0_4_;
    strcpy(param_1,__s + 3);
  } while( true );
}

