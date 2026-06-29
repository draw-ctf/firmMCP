/* 
 * Function: qj_asp 
 * Address: 0x445148 
 * Callers:  
 * Callees: 0x40cca0(httpd_get_parm), 0x40f5f4(httpd_cgi_ret) 
 */

void qj_asp(undefined4 param_1)

{
  char *__s1;
  char *pcVar1;
  char *pcVar2;
  int iVar3;
  undefined4 local_138;
  undefined4 local_134;
  undefined4 local_130;
  undefined4 local_12c;
  undefined1 local_128;
  undefined1 auStack_70 [32];
  undefined1 auStack_50 [36];
  char *local_2c;
  char *local_28;
  char *local_24;
  
  __s1 = (char *)httpd_get_parm(param_1,"en");
  pcVar1 = (char *)httpd_get_parm(param_1,&DAT_00584a78);
  pcVar2 = (char *)httpd_get_parm(param_1,"id");
  jhl_parm_get("lan_ifname",auStack_50,0x14);
  if ((__s1 == (char *)0x0) || (iVar3 = strcmp(__s1,"on"), local_2c = __s1, iVar3 != 0)) {
    local_2c = "off";
  }
  local_28 = pcVar1;
  if (pcVar1 == (char *)0x0) {
    local_28 = "10000";
  }
  if (pcVar2 == (char *)0x0) {
    pcVar2 = "1";
  }
  local_24 = pcVar2;
  sprintf((char *)&local_138,"%s<%s<%s",local_2c,local_28,pcVar2);
  jhl_parm_set("qjBase",&local_138);
  jhl_parm_get("lan_ipaddr",auStack_70,0x1e);
  local_138 = 0x7465727b;
  local_128 = 0;
  local_134 = 0x6d2c303a;
  local_130 = 0x273a6773;
  local_12c = 0x7d276b6f;
  jhl_parm_commit();
  httpd_cgi_ret(param_1,&local_138,0x10,4);
  return;
}

