/* 
 * Function: httpd_send_file 
 * Address: 0x410c48 
 * Callers: 0x40f5f4(httpd_cgi_ret), 0x410e48(httpd_dowith_get) 
 * Callees: 0x40c4c0(httpd_find_type), 0x40d7b4(httpd_get_file), 0x40dd80(httpd_send_info), 0x40dfd4(httpd_check_user), 0x40ef18(httpd_start), 0x410534(httpd_send_auth_pic_file), 0x410780(httpd_send_usb_file), 0x413624(httpd_conn_close), 0x416ea0(get_name_hash), 0x416eec(httpd_find_ext_file) 
 */

undefined4 httpd_send_file(int param_1,int param_2)

{
  undefined4 uVar1;
  int iVar2;
  int iVar3;
  char *__s1;
  char *pcVar4;
  code *pcVar5;
  
  if (*(char *)(param_1 + 0x19) != '\x02') {
LAB_00410c88:
    httpd_conn_close();
    return 0xffffffff;
  }
  __s1 = *(char **)(param_1 + 0x1c);
  if (__s1 == (char *)0x0) goto LAB_00410c88;
  pcVar4 = __s1 + 1;
  if (__s1[1] == '\0') {
    pcVar4 = "index.htm";
  }
  if (param_2 == 0) {
    uVar1 = get_name_hash(pcVar4);
    iVar2 = httpd_get_file(pcVar4,uVar1);
    if (iVar2 != 0) {
      *(undefined4 *)(param_1 + 0x19238) = 0;
      uVar1 = *(undefined4 *)(iVar2 + 0xc);
      *(int *)(param_1 + 0x19230) = iVar2;
      iVar2 = httpd_check_user(param_1,uVar1);
      if (iVar2 != 0) {
        return 0;
      }
      uVar1 = httpd_find_type(pcVar4);
      httpd_start(param_1,uVar1,0);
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
  }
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

