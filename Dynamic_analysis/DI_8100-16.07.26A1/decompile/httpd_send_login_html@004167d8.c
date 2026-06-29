/* 
 * Function: httpd_send_login_html 
 * Address: 0x4167d8 
 * Callers: 0x416810(httpd_user_auth_cookie) 
 * Callees:  
 */

undefined4 httpd_send_login_html(int param_1)

{
  undefined4 uVar1;
  int iVar2;
  int iVar3;
  char *__s1;
  char *pcVar4;
  code *pcVar5;
  
  *(undefined1 *)(param_1 + 0x19) = 2;
  *(char **)(param_1 + 0x1c) = "/relogin.htm";
  *(undefined4 *)(param_1 + 0x19230) = 0;
  if ((*(char *)(param_1 + 0x19) != '\x02') ||
     (pcVar4 = (char *)(*(int *)(param_1 + 0x1c) + 1), *(int *)(param_1 + 0x1c) == 0)) {
    httpd_conn_close();
    return 0xffffffff;
  }
  if (*pcVar4 == '\0') {
    pcVar4 = "index.htm";
  }
  uVar1 = get_name_hash(pcVar4);
  iVar2 = httpd_get_file(pcVar4,uVar1);
  if (iVar2 != 0) {
    *(undefined4 *)(param_1 + 0x19238) = 0;
    uVar1 = *(undefined4 *)(iVar2 + 0xc);
    *(int *)(param_1 + 0x19230) = iVar2;
    iVar2 = httpd_check_user(param_1,uVar1);
    if (iVar2 == 0) {
      uVar1 = httpd_find_type(pcVar4);
      httpd_start(param_1,uVar1,0);
      return 0;
    }
    return 0;
  }
  iVar2 = httpd_find_ext_file(pcVar4,uVar1);
  if (iVar2 != 0) {
    iVar3 = httpd_check_user(param_1,*(undefined4 *)(iVar2 + 8));
    if (iVar3 != 0) {
      return 0;
    }
    if (*(code **)(iVar2 + 0x10) == (code *)0x0) {
      return 0;
    }
    (**(code **)(iVar2 + 0x10))(param_1);
    return 0;
  }
  __s1 = *(char **)(param_1 + 0x1c);
  iVar2 = strncmp(__s1,"/usb/",5);
  pcVar5 = httpd_send_usb_file;
  if (iVar2 != 0) {
    iVar2 = strncmp(__s1,"/auth_pic/",10);
    if (iVar2 != 0) goto LAB_00410dbc;
    pcVar5 = httpd_send_auth_pic_file;
  }
  iVar2 = (*pcVar5)(param_1);
  if (iVar2 == 0) {
    return 0;
  }
LAB_00410dbc:
  httpd_send_info(param_1,httpd_not_found,pcVar4);
  return 0;
}

