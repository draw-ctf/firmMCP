/* 
 * Function: portset_asp 
 * Address: 0x445a4c 
 * Callers:  
 * Callees: 0x40cca0(httpd_get_parm), 0x40f5f4(httpd_cgi_ret) 
 */

void portset_asp(undefined4 param_1)

{
  int iVar1;
  int iVar2;
  undefined4 local_410;
  undefined4 local_40c;
  undefined4 local_408;
  undefined4 local_404;
  undefined4 local_400;
  undefined1 local_3fc;
  
  iVar1 = httpd_get_parm(param_1,"vlan_name");
  if (iVar1 != 0) {
    iVar2 = nvram_match_def("vlan_name",iVar1);
    if (iVar2 == 0) {
      nvram_set("vlan_name",iVar1);
      local_410 = 0x6572227b;
      local_3fc = 0;
      local_40c = 0x303a2274;
      local_408 = 0x736d222c;
      local_404 = 0x223a2267;
      local_400 = 0x7d226b6f;
      jhl_parm_commit();
      httpd_cgi_ret(param_1,&local_410,0x14,4);
      return;
    }
  }
  local_410 = 0x6572227b;
  local_3fc = 0;
  local_40c = 0x303a2274;
  local_408 = 0x736d222c;
  local_404 = 0x223a2267;
  local_400 = 0x7d226b6f;
  jhl_parm_commit();
  httpd_cgi_ret(param_1,&local_410,0x14,4);
  return;
}

