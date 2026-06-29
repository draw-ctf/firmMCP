/* 
 * Function: httpd_cgi_user_check_admin 
 * Address: 0x416d14 
 * Callers: 0x41a6f4(login_cgi) 
 * Callees: 0x414e18(FBR_MD5Init), 0x414e54(FBR_MD5Update), 0x414fb0(FBR_MD5Final) 
 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined1 * httpd_cgi_user_check_admin(void)

{
  time_t tVar1;
  undefined1 auStack_70 [88];
  uint local_18;
  uint local_14;
  uint local_10;
  uint local_c;
  
  tVar1 = time((time_t *)0x0);
  if (jhl_realm_init == 0) {
    jhl_realm_init = 1;
    _jhl_realm_str = tVar1;
    _DAT_005f7cf4 = tVar1;
    _DAT_005f7cf8 = tVar1;
    _DAT_005f7cfc = tVar1;
  }
  FBR_MD5Init(auStack_70);
  FBR_MD5Update(auStack_70,&jhl_realm_str,0x10);
  FBR_MD5Final(auStack_70);
  _jhl_realm_str = local_18;
  _DAT_005f7cf4 = local_14;
  _DAT_005f7cf8 = local_10;
  _DAT_005f7cfc = local_c;
  sprintf(cookie_realm,"%02X%02X%02X%02X%02X%02X%02X%02X%02X%02X%02X%02X%02X%02X%02X%02X",
          local_18 & 0xff,local_18 >> 8 & 0xff,local_18 >> 0x10 & 0xff,local_18 >> 0x18,
          local_14 & 0xff,local_14 >> 8 & 0xff,local_14 >> 0x10 & 0xff,local_14 >> 0x18,
          local_10 & 0xff,local_10 >> 8 & 0xff,local_10 >> 0x10 & 0xff,local_10 >> 0x18,
          local_c & 0xff,local_c >> 8 & 0xff,local_c >> 0x10 & 0xff,local_c >> 0x18);
  return cookie_realm;
}

