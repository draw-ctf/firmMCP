/* 
 * Function: switch_port_speed_asp 
 * Address: 0x45bec8 
 * Callers:  
 * Callees: 0x40cca0(httpd_get_parm), 0x40f5f4(httpd_cgi_ret) 
 */

void switch_port_speed_asp(undefined4 param_1)

{
  char *__s2;
  char *__s1;
  int iVar1;
  undefined4 local_90;
  undefined4 local_8c;
  undefined4 local_88;
  undefined4 local_84;
  undefined1 local_80;
  
  memset(&local_90,0,0x80);
  __s2 = (char *)httpd_get_parm(param_1,"rate");
  if (__s2 != (char *)0x0) {
    __s1 = (char *)nvram_get("switch_port_rate");
    if (__s1 != (char *)0x0) {
      iVar1 = strcmp(__s1,__s2);
      if (iVar1 == 0) goto LAB_0045bf60;
    }
    nvram_set("switch_port_rate",__s2);
    nvram_commit();
    local_90 = 0x7465727b;
    local_80 = 0;
    local_8c = 0x6d2c303a;
    local_88 = 0x273a6773;
    local_84 = 0x7d276b6f;
    httpd_cgi_ret(param_1,&local_90,0x10,4);
    return;
  }
LAB_0045bf60:
  local_90 = 0x7465727b;
  local_80 = 0;
  local_8c = 0x6d2c303a;
  local_88 = 0x273a6773;
  local_84 = 0x7d276b6f;
  httpd_cgi_ret(param_1,&local_90,0x10,4);
  return;
}

