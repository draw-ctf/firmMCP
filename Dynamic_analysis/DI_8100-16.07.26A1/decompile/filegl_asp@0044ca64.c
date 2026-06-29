/* 
 * Function: filegl_asp 
 * Address: 0x44ca64 
 * Callers:  
 * Callees: 0x40cca0(httpd_get_parm), 0x40f5f4(httpd_cgi_ret) 
 */

void filegl_asp(undefined4 param_1)

{
  char *__s1;
  int iVar1;
  undefined4 local_90;
  undefined4 local_8c;
  undefined2 local_88;
  
  __s1 = (char *)httpd_get_parm(param_1,&DAT_00580a00);
  if (__s1 != (char *)0x0) {
    iVar1 = strcmp(__s1,"notify_htm");
    if ((((iVar1 == 0) || (iVar1 = strcmp(__s1,"auth_htm"), iVar1 == 0)) ||
        (iVar1 = strcmp(__s1,"ddate_htm"), iVar1 == 0)) ||
       (((iVar1 = strcmp(__s1,"install_htm"), iVar1 == 0 ||
         (iVar1 = strcmp(__s1,"jdauth_htm"), iVar1 == 0)) ||
        ((iVar1 = strcmp(__s1,"ddate_notify_htm"), iVar1 == 0 ||
         (iVar1 = strcmp(__s1,"userinfo_htm"), iVar1 == 0)))))) {
      nvram_unset(__s1);
    }
    iVar1 = strcmp(__s1,"auth_pic");
    if (iVar1 == 0) {
      system("rm -rf /tmp/auth_pic");
      iVar1 = check_usb_state();
      if (iVar1 != 0) {
        system("rm -rf /tmp/mnt/sda1/auth_pic");
      }
    }
  }
  local_90 = 0x6572227b;
  local_8c = 0x303a2274;
  local_88 = 0x7d;
  httpd_cgi_ret(param_1,&local_90,9,4);
  return;
}

