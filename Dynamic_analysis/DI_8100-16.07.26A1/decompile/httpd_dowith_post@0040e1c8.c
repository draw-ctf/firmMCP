/* 
 * Function: httpd_dowith_post 
 * Address: 0x40e1c8 
 * Callers:  
 * Callees: 0x40c978(httpd_get_cgi), 0x40ca38(httpd_formdata_parse), 0x40dd80(httpd_send_info), 0x40dfd4(httpd_check_user), 0x413624(httpd_conn_close) 
 */

undefined4 httpd_dowith_post(int param_1)

{
  char cVar1;
  int iVar2;
  
  cVar1 = '\x03';
  *(undefined1 *)(param_1 + 0x19) = 3;
  if (*(int *)(param_1 + 0x19268) != 0) {
    httpd_formdata_parse(param_1,*(int *)(param_1 + 0x1925c) + param_1 + 0x220,1);
    cVar1 = *(char *)(param_1 + 0x19);
  }
  if (((cVar1 == '\x03') && (iVar2 = *(int *)(param_1 + 0x1c), iVar2 != 0)) &&
     (*(char *)(iVar2 + 1) != '\0')) {
    iVar2 = httpd_get_cgi(iVar2 + 1);
    *(int *)(param_1 + 0x19234) = iVar2;
    if (iVar2 == 0) {
      *(undefined1 *)(param_1 + 0x19) = 2;
      httpd_send_info(param_1,httpd_not_found,*(undefined4 *)(param_1 + 0x1c));
    }
    else {
      iVar2 = httpd_check_user(param_1,*(undefined4 *)(iVar2 + 4));
      if (iVar2 == 0) {
        (**(code **)(*(int *)(param_1 + 0x19234) + 8))(param_1);
      }
    }
  }
  else {
    httpd_conn_close(param_1);
  }
  return 0;
}

