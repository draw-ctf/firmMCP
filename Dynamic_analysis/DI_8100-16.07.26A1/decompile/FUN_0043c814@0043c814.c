/* 
 * Function: FUN_0043c814 
 * Address: 0x43c814 
 * Callers:  
 * Callees: 0x40cca0(httpd_get_parm), 0x40f5f4(httpd_cgi_ret) 
 */

void FUN_0043c814(undefined4 param_1)

{
  char *__s1;
  undefined1 *puVar1;
  int iVar2;
  int iVar3;
  undefined4 local_f8;
  undefined4 local_f4;
  undefined4 local_f0;
  undefined4 local_ec;
  undefined1 local_e8;
  undefined *local_30;
  char *local_2c;
  char *local_28;
  undefined1 *local_24;
  int local_20;
  undefined4 local_1c;
  
  __s1 = (char *)httpd_get_parm(param_1,"pingfast");
  puVar1 = (undefined1 *)httpd_get_parm(param_1,&DAT_00582914);
  iVar2 = httpd_get_parm(param_1,&DAT_0057f798);
  if (puVar1 == (undefined1 *)0x0) {
    puVar1 = (undefined1 *)nvram_get("pingFip");
    if (puVar1 == (undefined1 *)0x0) {
      puVar1 = &DAT_00580d1c;
    }
  }
  else {
    jhl_parm_set("pingFip",puVar1);
  }
  if (iVar2 == 0) {
    iVar2 = jhl_nv_get_def("pingDns");
  }
  else {
    jhl_parm_set("pingDns",iVar2);
  }
  if (__s1 == (char *)0x0) {
    __s1 = "0";
  }
  iVar3 = strcmp(__s1,"1");
  if (iVar3 != 0) {
    __s1 = "0";
  }
  nvram_set("pingfast",__s1);
  local_2c = "pingfast";
  local_30 = &DAT_00487798;
  local_1c = 0;
  local_28 = __s1;
  local_24 = puVar1;
  local_20 = iVar2;
  _eval(&local_30,0,0,0);
  jhl_parm_commit();
  local_f8 = 0x7465727b;
  local_f4 = 0x6d2c303a;
  local_ec = 0x7d276b6f;
  local_e8 = 0;
  local_f0 = 0x273a6773;
  httpd_cgi_ret(param_1,&local_f8,0x10,4);
  return;
}

