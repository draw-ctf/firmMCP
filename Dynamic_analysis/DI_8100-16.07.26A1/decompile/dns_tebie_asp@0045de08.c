/* 
 * Function: dns_tebie_asp 
 * Address: 0x45de08 
 * Callers:  
 * Callees: 0x40cca0(httpd_get_parm), 0x45cd80(dns_tebie_data) 
 */

void dns_tebie_asp(undefined4 param_1)

{
  int iVar1;
  undefined1 auStack_1398 [5000];
  
  memset(auStack_1398,0,5000);
  iVar1 = httpd_get_parm(param_1,"all");
  if (iVar1 != 0) {
    dns_tebie_del();
    dns_tebie_str_add(iVar1);
    jhl_parm_commit();
    dns_tebie_data(param_1);
    return;
  }
  dns_tebie_del(0);
  dns_tebie_str_add(" ");
  jhl_parm_commit();
  dns_tebie_data(param_1);
  return;
}

