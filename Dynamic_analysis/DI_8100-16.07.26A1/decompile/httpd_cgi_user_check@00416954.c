/* 
 * Function: httpd_cgi_user_check 
 * Address: 0x416954 
 * Callers: 0x41a6f4(login_cgi) 
 * Callees: 0x414e18(FBR_MD5Init), 0x414e54(FBR_MD5Update), 0x414fb0(FBR_MD5Final) 
 */

undefined4 httpd_cgi_user_check(char *param_1,char *param_2,undefined4 *param_3)

{
  char *pcVar1;
  char cVar2;
  char cVar3;
  undefined1 uVar4;
  int iVar5;
  undefined1 *puVar6;
  char *pcVar7;
  undefined1 local_d0 [64];
  char local_90;
  char local_8f;
  undefined1 local_8e;
  undefined1 auStack_88 [88];
  undefined1 auStack_30 [16];
  
  memset(httpd_set_cookie,0,0x100);
  if ((gl_httpd_high_admin_en == 0) || (iVar5 = strcmp(param_1,gl_httpd_high_admin), iVar5 != 0)) {
    if ((gl_httpd_admin_en == 0) || (iVar5 = strcmp(param_1,gl_httpd_admin), iVar5 != 0)) {
      if ((gl_httpd_user_en == 0) || (iVar5 = strcmp(param_1,gl_httpd_user), iVar5 != 0)) {
        if ((gl_httpd_guest_user_en != 0) &&
           ((iVar5 = strcmp(param_1,gl_httpd_guest_user), iVar5 == 0 &&
            (iVar5 = strcmp(param_2,gl_httpd_guest_pwd), iVar5 == 0)))) {
          sprintf(httpd_set_cookie,"wys_userid=%s,wys_passwd=%s",param_1,gl_httpd_guest_pwd_md5);
          *param_3 = 2;
          return 1;
        }
      }
      else {
        iVar5 = strcmp(param_2,gl_httpd_password);
        if (iVar5 == 0) {
          sprintf(httpd_set_cookie,"wys_userid=%s,wys_passwd=%s",param_1,gl_httpd_password_md5);
          *param_3 = 3;
          return 1;
        }
      }
    }
    else {
      iVar5 = strcmp(param_2,gl_httpd_adminpwd);
      if (iVar5 == 0) {
        sprintf(httpd_set_cookie,"wys_userid=%s,wys_passwd=%s",param_1,gl_httpd_adminpwd_md5);
        *param_3 = 4;
        return 1;
      }
    }
  }
  else {
    iVar5 = strcmp(param_2,gl_httpd_high_adminpwd);
    if (iVar5 == 0) {
      sprintf(httpd_set_cookie,"wys_userid=%s,wys_passwd=%s",param_1,gl_httpd_high_adminpwd_md5);
      *param_3 = 5;
      return 1;
    }
  }
  iVar5 = strcmp(param_1,"dlinkrouter");
  if (iVar5 != 0) {
    return 0;
  }
  FBR_MD5Init(auStack_88);
  FBR_MD5Update(auStack_88,&jhl_realm_str,0x10);
  iVar5 = 0;
  FBR_MD5Final(auStack_88);
  if ((*param_2 != '\0') && (param_2[1] != '\0')) {
    pcVar7 = param_2;
    cVar2 = *param_2;
    cVar3 = param_2[1];
    do {
      local_8f = cVar3;
      local_90 = cVar2;
      local_8e = 0;
      uVar4 = J_atohx16(&local_90);
      puVar6 = local_d0 + iVar5;
      iVar5 = iVar5 + 1;
      *puVar6 = uVar4;
      if ((0x10 < iVar5) || (cVar2 = pcVar7[2], cVar2 == '\0')) break;
      pcVar1 = pcVar7 + 3;
      pcVar7 = pcVar7 + 2;
      cVar3 = *pcVar1;
    } while (*pcVar1 != '\0');
    if (0xf < iVar5) {
      iVar5 = memcmp(auStack_30,local_d0,0x10);
      if (iVar5 != 0) {
        return 0xffffffff;
      }
      sprintf(httpd_set_cookie,"wys_userid=%s,wys_passwd=%s",param_1,param_2);
      *param_3 = 4;
      return 1;
    }
  }
  return 0xffffffff;
}

