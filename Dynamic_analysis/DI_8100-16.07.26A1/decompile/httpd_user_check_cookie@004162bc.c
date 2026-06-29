/* 
 * Function: httpd_user_check_cookie 
 * Address: 0x4162bc 
 * Callers: 0x41660c(httpd_conn_check_user), 0x416810(httpd_user_auth_cookie) 
 * Callees: 0x414e18(FBR_MD5Init), 0x414e54(FBR_MD5Update), 0x414fb0(FBR_MD5Final), 0x415564(jhl_user_login_add) 
 */

undefined4 httpd_user_check_cookie(int param_1,char *param_2,char *param_3)

{
  char *pcVar1;
  char cVar2;
  char cVar3;
  undefined1 uVar4;
  int iVar5;
  undefined1 *puVar6;
  undefined4 uVar7;
  uint uVar8;
  undefined1 local_c8 [64];
  char local_88;
  char local_87;
  undefined1 local_86;
  undefined1 auStack_80 [88];
  undefined1 auStack_28 [16];
  
  if ((gl_httpd_high_admin_en == 0) || (iVar5 = strcmp(param_2,gl_httpd_high_admin), iVar5 != 0)) {
    if ((gl_httpd_admin_en != 0) && (iVar5 = strcmp(param_2,gl_httpd_admin), iVar5 == 0)) {
      iVar5 = strcmp(param_3,gl_httpd_adminpwd_md5);
      if (iVar5 == 0) {
        uVar8 = *(uint *)(param_1 + 0x1924c);
        uVar7 = 1;
        goto LAB_004164e0;
      }
      goto LAB_00416334;
    }
    if ((gl_httpd_user_en == 0) || (iVar5 = strcmp(param_2,gl_httpd_user), iVar5 != 0)) {
      if ((gl_httpd_guest_user_en == 0) || (iVar5 = strcmp(param_2,gl_httpd_guest_user), iVar5 != 0)
         ) goto LAB_00416334;
      iVar5 = strcmp(param_3,gl_httpd_guest_pwd_md5);
      uVar7 = 2;
    }
    else {
      iVar5 = strcmp(param_3,gl_httpd_password_md5);
      uVar7 = 3;
    }
    if (iVar5 == 0) {
      return uVar7;
    }
    iVar5 = strcmp(param_2,"dlinkrouter");
  }
  else {
    iVar5 = strcmp(param_3,gl_httpd_high_adminpwd_md5);
    if (iVar5 == 0) {
      uVar8 = *(uint *)(param_1 + 0x1924c);
      jhl_user_login_add(uVar8 >> 0x18 | uVar8 >> 8 & 0xff00 | (uVar8 & 0xff00) << 8 | uVar8 << 0x18
                         ,3);
      return 5;
    }
LAB_00416334:
    iVar5 = strcmp(param_2,"dlinkrouter");
  }
  if (iVar5 != 0) {
    return 0;
  }
  memset(local_c8,0,0x40);
  FBR_MD5Init(auStack_80);
  FBR_MD5Update(auStack_80,&jhl_realm_str,0x10);
  iVar5 = 0;
  FBR_MD5Final(auStack_80);
  if (*param_3 == '\0') {
    return 0xffffffff;
  }
  cVar2 = *param_3;
  cVar3 = param_3[1];
  if (param_3[1] == '\0') {
    return 0xffffffff;
  }
  do {
    local_87 = cVar3;
    local_88 = cVar2;
    local_86 = 0;
    uVar4 = J_atohx16(&local_88);
    puVar6 = local_c8 + iVar5;
    iVar5 = iVar5 + 1;
    *puVar6 = uVar4;
    if ((0x10 < iVar5) || (cVar2 = param_3[2], cVar2 == '\0')) break;
    pcVar1 = param_3 + 3;
    param_3 = param_3 + 2;
    cVar3 = *pcVar1;
  } while (*pcVar1 != '\0');
  if (iVar5 < 0x10) {
    return 0xffffffff;
  }
  iVar5 = memcmp(auStack_28,local_c8,0x10);
  if (iVar5 != 0) {
    return 0xffffffff;
  }
  uVar8 = *(uint *)(param_1 + 0x1924c);
  uVar7 = 2;
LAB_004164e0:
  jhl_user_login_add(uVar8 >> 0x18 | uVar8 >> 8 & 0xff00 | (uVar8 & 0xff00) << 8 | uVar8 << 0x18,
                     uVar7);
  return 4;
}

