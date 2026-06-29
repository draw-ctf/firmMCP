/* 
 * Function: httpd_check_user 
 * Address: 0x40dfd4 
 * Callers: 0x40e1c8(httpd_dowith_post), 0x410c48(httpd_send_file), 0x4110e4(httpd_do_recv) 
 * Callees: 0x40dd80(httpd_send_info), 0x416810(httpd_user_auth_cookie) 
 */

uint httpd_check_user(int param_1,uint param_2)

{
  int iVar1;
  char *pcVar2;
  char *__haystack;
  
  if (*(int *)(param_1 + 0x19244) != 0) {
    return (uint)(param_2 != 0);
  }
  if (param_2 < 2) {
    return 0;
  }
  if (((*(char *)(param_1 + 0x1b) != '\x01') || (*(int *)(param_1 + 0x192c0) < (int)param_2)) &&
     (iVar1 = httpd_user_auth_cookie(), iVar1 != 0)) {
    return 0xffffffff;
  }
  iVar1 = *(int *)(param_1 + 0x192c0);
  if ((int)param_2 <= iVar1) {
    return 0;
  }
  __haystack = *(char **)(param_1 + 0x1c);
  pcVar2 = strstr(__haystack,".asp");
  if (((pcVar2 == (char *)0x0) && (pcVar2 = strstr(__haystack,".data"), pcVar2 == (char *)0x0)) &&
     ((pcVar2 = strstr(__haystack,".cgi"), pcVar2 == (char *)0x0 &&
      ((pcVar2 = strstr(__haystack,".php"), pcVar2 == (char *)0x0 &&
       (pcVar2 = strstr(__haystack,".xml"), pcVar2 == (char *)0x0)))))) {
    if (iVar1 == 2) {
      pcVar2 = "<html><head></head><body></body></html>";
LAB_0040e104:
      httpd_send_info(param_1,pcVar2,0);
      return 0xffffffff;
    }
    pcVar2 = 
    "<html><head></head><body><script type=\'text/javascript\'>alert(\'%s\');</script></body></html>"
    ;
  }
  else {
    if (*(int *)(param_1 + 0x192c0) == 2) {
      pcVar2 = "{}";
      goto LAB_0040e104;
    }
    pcVar2 = "{\"perm_err\":\"%s\"}";
  }
  httpd_send_info(param_1,pcVar2,&DAT_00487218);
  return 0xffffffff;
}

