/* 
 * Function: huser_asp 
 * Address: 0x4198ac 
 * Callers:  
 * Callees: 0x40cca0(httpd_get_parm), 0x40f5f4(httpd_cgi_ret), 0x413264(jhl_httpd_reset_user) 
 */

void huser_asp(undefined4 param_1)

{
  uint uVar1;
  int iVar2;
  int iVar3;
  undefined4 local_218;
  undefined4 local_214;
  undefined4 local_210;
  undefined4 local_20c;
  undefined1 local_208;
  
  uVar1 = time((time_t *)0x0);
  iVar2 = httpd_get_parm(param_1,"http_username");
  iVar3 = httpd_get_parm(param_1,"http_passwd");
  if (iVar2 != 0) {
    nvram_set("http_hadmin",iVar2);
  }
  if (iVar3 != 0) {
    nvram_set("http_hadminpwd",iVar3);
  }
  if (uVar1 < 0x54a41d81) {
    jhl_parm_commit();
    jhl_httpd_reset_user();
    local_218 = 0x7465727b;
    local_214 = 0x6d2c303a;
    local_20c = 0x7d276b6f;
    local_208 = 0;
    local_210 = 0x273a6773;
    httpd_cgi_ret(param_1,&local_218,0x10,4);
    return;
  }
  nvram_set_int("http_hadmin_time",uVar1);
  jhl_parm_commit();
  jhl_httpd_reset_user();
  local_218 = 0x7465727b;
  local_214 = 0x6d2c303a;
  local_20c = 0x7d276b6f;
  local_208 = 0;
  local_210 = 0x273a6773;
  httpd_cgi_ret(param_1,&local_218,0x10,4);
  return;
}

