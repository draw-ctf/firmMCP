/* 
 * Function: FUN_0045a0d0 
 * Address: 0x45a0d0 
 * Callers:  
 * Callees: 0x40cca0(httpd_get_parm), 0x40f5f4(httpd_cgi_ret) 
 */

void FUN_0045a0d0(undefined4 param_1)

{
  bool bVar1;
  int iVar2;
  int iVar3;
  char *pcVar4;
  int iVar5;
  undefined4 local_218;
  undefined4 local_214;
  undefined2 local_210;
  
  iVar2 = httpd_get_parm(param_1,"enable");
  bVar1 = false;
  iVar3 = httpd_get_parm(param_1,"time");
  if ((iVar2 != 0) &&
     ((pcVar4 = (char *)nvram_get(iVar2), pcVar4 == (char *)0x0 ||
      (iVar5 = strcmp(pcVar4,"filter_auto_upgrade_enable"), iVar5 != 0)))) {
    nvram_set("filter_auto_upgrade_enable",iVar2);
    bVar1 = true;
  }
  if ((iVar3 == 0) ||
     ((pcVar4 = (char *)nvram_get(iVar3), pcVar4 != (char *)0x0 &&
      (iVar2 = strcmp(pcVar4,"filter_auto_upgrade_time"), iVar2 == 0)))) {
    if (!bVar1) {
      local_218 = 0x6572227b;
      local_214 = 0x303a2274;
      local_210 = 0x7d;
      httpd_cgi_ret(param_1,&local_218,9,4);
      return;
    }
  }
  else {
    nvram_set("filter_auto_upgrade_time",iVar3);
  }
  start_module_upgrade_auto();
  jhl_parm_commit();
  local_218 = 0x6572227b;
  local_214 = 0x303a2274;
  local_210 = 0x7d;
  httpd_cgi_ret(param_1,&local_218,9,4);
  return;
}

