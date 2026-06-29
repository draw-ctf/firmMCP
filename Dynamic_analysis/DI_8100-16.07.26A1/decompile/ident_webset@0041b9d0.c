/* 
 * Function: ident_webset 
 * Address: 0x41b9d0 
 * Callers: 0x41e374(base_network1_asp) 
 * Callees: 0x41b77c(jhl_web_save_parms) 
 */

bool ident_webset(undefined4 param_1)

{
  char *pcVar1;
  int iVar2;
  undefined *local_30;
  char *local_2c;
  char *local_28;
  char *local_24;
  undefined4 local_20;
  
  pcVar1 = (char *)jhl_nv_get_def("router_domain");
  if ((pcVar1 != (char *)0x0) && (*pcVar1 != '\0')) {
    dns_url_del(pcVar1);
  }
  iVar2 = jhl_web_save_parms(param_1,base_ident_nvarms,1);
  local_24 = (char *)jhl_nv_get_def("router_domain");
  if ((local_24 != (char *)0x0) && (*local_24 != '\0')) {
    dns_url_add(local_24,0,1);
    local_2c = "router_domain";
    local_30 = &DAT_00487798;
    local_20 = 0;
    local_28 = "set";
    _eval(&local_30,0,0,0);
    return iVar2 != 0;
  }
  local_2c = "router_domain";
  local_30 = &DAT_00487798;
  local_28 = "set";
  local_20 = 0;
  _eval(&local_30,0,0,0);
  return iVar2 != 0;
}

