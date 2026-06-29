/* 
 * Function: set_jhttpd_info 
 * Address: 0x412d6c 
 * Callers: 0x413264(jhl_httpd_reset_user) 
 * Callees: 0x4150d0(httpd_passwd_md5) 
 */

/* WARNING: Type propagation algorithm not settling */

undefined4
set_jhttpd_info(char *param_1,char *param_2,undefined2 *param_3,char *param_4,char *param_5,
               undefined2 *param_6)

{
  undefined2 uVar1;
  char *pcVar2;
  char *pcVar3;
  char *pcVar4;
  char *pcVar5;
  char *__src;
  char *pcVar6;
  char *__src_00;
  undefined4 uVar7;
  char acStack_128 [256];
  
  memset(acStack_128,0,0x100);
  pcVar2 = (char *)nvram_get("http_gname_en");
  pcVar3 = (char *)nvram_get("http_gname");
  pcVar4 = (char *)nvram_get("http_gpwd");
  pcVar5 = (char *)nvram_get("http_lanport");
  __src = (char *)nvram_get("http_username");
  pcVar6 = (char *)nvram_get("http_username_en");
  __src_00 = (char *)nvram_get("http_passwd");
  if ((__src == (char *)0x0) || (*__src == '\0')) {
    __src = "root";
  }
  if ((pcVar6 == (char *)0x0) || (*pcVar6 == '\0')) {
    pcVar6 = "1";
  }
  if ((pcVar2 == (char *)0x0) || (*pcVar2 == '\0')) {
    pcVar2 = "0";
  }
  if ((pcVar3 == (char *)0x0) || (*pcVar3 == '\0')) {
    pcVar3 = "guest";
  }
  if ((pcVar4 == (char *)0x0) || (*pcVar4 == '\0')) {
    pcVar4 = "guest";
  }
  if ((pcVar5 == (char *)0x0) || (*pcVar5 == '\0')) {
    pcVar5 = "80";
  }
  if ((__src_00 == (char *)0x0) || (*__src_00 == '\0')) {
    __src_00 = "admin";
  }
  uVar7 = jhl_nv_get_def("usb_username");
  sprintf(acStack_128,"echo \"%s = %s\" > /etc/smbusers",__src,uVar7);
  system(acStack_128);
  strcpy(param_4,__src);
  strcpy(param_5,__src_00);
  strcpy(param_1,pcVar3);
  strcpy(param_2,pcVar4);
  uVar1 = J_atoi(pcVar5);
  *param_3 = uVar1;
  pcVar5 = (char *)nvram_get("tggl_port");
  if ((pcVar5 == (char *)0x0) || (*pcVar5 == '\0')) {
    uVar1 = *param_3;
  }
  else {
    uVar1 = J_atoi(pcVar5);
  }
  *param_6 = uVar1;
  pcVar5 = (char *)jhl_nv_get_def("http_hadmin");
  pcVar3 = (char *)jhl_nv_get_def("http_hadminpwd");
  uVar7 = jhl_nv_get_def("http_hadmin_en");
  strcpy(gl_httpd_high_admin,pcVar5);
  strcpy(gl_httpd_high_adminpwd,pcVar3);
  gl_httpd_high_admin_en = J_atoi(uVar7);
  gl_httpd_admin_en = J_atoi(pcVar6);
  gl_httpd_user_en = J_atoi(pcVar2);
  memset(gl_httpd_adminpwd_md5,0,0x40);
  memset(gl_httpd_password_md5,0,0x40);
  memset(gl_httpd_high_adminpwd_md5,0,0x40);
  httpd_passwd_md5(gl_httpd_adminpwd_md5,__src_00);
  httpd_passwd_md5(gl_httpd_password_md5,pcVar4);
  httpd_passwd_md5(gl_httpd_high_adminpwd_md5,pcVar3);
  pcVar5 = (char *)jhl_nv_get_def("http_guest_user");
  pcVar4 = (char *)jhl_nv_get_def("http_guest_pwd");
  uVar7 = jhl_nv_get_def("http_guest_en");
  strcpy(gl_httpd_guest_user,pcVar5);
  strcpy(gl_httpd_guest_pwd,pcVar4);
  gl_httpd_guest_user_en = J_atoi(uVar7);
  memset(gl_httpd_guest_pwd_md5,0,0x40);
  httpd_passwd_md5(gl_httpd_guest_pwd_md5,pcVar4);
  return 0;
}

