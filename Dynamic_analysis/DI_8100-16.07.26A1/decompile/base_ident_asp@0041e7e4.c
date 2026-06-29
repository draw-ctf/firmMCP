/* 
 * Function: base_ident_asp 
 * Address: 0x41e7e4 
 * Callers:  
 * Callees: 0x40cca0(httpd_get_parm), 0x40f5f4(httpd_cgi_ret), 0x42b92c(resmsg_get), 0x42b95c(save_variables) 
 */

void base_ident_asp(undefined4 param_1)

{
  bool bVar1;
  char *pcVar2;
  char *__s1;
  int iVar3;
  undefined4 uVar4;
  undefined4 local_430;
  undefined4 local_42c;
  undefined4 local_428;
  undefined4 local_424;
  undefined4 local_420;
  undefined2 local_41c;
  undefined1 local_41a;
  undefined *local_30;
  char *local_2c;
  char *local_28;
  char *local_24;
  undefined4 local_20;
  
  pcVar2 = (char *)httpd_get_parm(param_1,"H323_en");
  bVar1 = false;
  __s1 = (char *)httpd_get_parm(param_1,"sip_en");
  if ((pcVar2 != (char *)0x0) && (iVar3 = strcmp(pcVar2,"undefined"), iVar3 != 0)) {
    nvram_set("h323_enable",pcVar2);
    bVar1 = true;
  }
  if ((__s1 != (char *)0x0) && (iVar3 = strcmp(__s1,"undefined"), iVar3 != 0)) {
    nvram_set("sip_enable",__s1);
    bVar1 = true;
  }
  iVar3 = save_variables(param_1,0);
  if (iVar3 != 0) {
    pcVar2 = (char *)jhl_nv_get_def("router_domain");
    if ((pcVar2 != (char *)0x0) && (*pcVar2 != '\0')) {
      dns_url_del(pcVar2);
    }
    iVar3 = save_variables(param_1,1);
    if ((iVar3 != 0) || (bVar1)) {
      jhl_parm_commit();
      set_host_domain_name();
    }
    local_24 = (char *)jhl_nv_get_def("router_domain");
    if ((local_24 != (char *)0x0) && (*local_24 != '\0')) {
      dns_url_add(local_24,0,1);
    }
    local_2c = "router_domain";
    local_30 = &DAT_00487798;
    local_28 = "set";
    local_20 = 0;
    _eval(&local_30,0,0,0);
    local_430 = 0x6572227b;
    local_42c = 0x223a2274;
    local_424 = 0x2267736d;
    local_420 = 0x6b6f223a;
    local_41a = 0;
    local_428 = 0x222c2230;
    local_41c = 0x7d22;
    httpd_cgi_ret(param_1,&local_430,0x16,4);
    return;
  }
  uVar4 = resmsg_get();
  iVar3 = sprintf((char *)&local_430,"{ret:1,msg:\'%s\'}",uVar4);
  httpd_cgi_ret(param_1,&local_430,iVar3,4);
  return;
}

