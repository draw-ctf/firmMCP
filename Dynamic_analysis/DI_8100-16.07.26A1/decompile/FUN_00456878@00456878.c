/* 
 * Function: FUN_00456878 
 * Address: 0x456878 
 * Callers:  
 * Callees: 0x40cca0(httpd_get_parm), 0x40f5f4(httpd_cgi_ret) 
 */

void FUN_00456878(undefined4 param_1)

{
  bool bVar1;
  char *pcVar2;
  char *__s2;
  char *__s2_00;
  char *__s2_01;
  char *pcVar3;
  char *__s1;
  int iVar4;
  undefined4 local_438;
  undefined4 local_434;
  undefined4 local_430;
  undefined4 local_42c;
  undefined4 local_428;
  undefined1 local_424;
  undefined *local_38;
  char *local_34;
  char *local_30;
  undefined4 local_2c;
  
  pcVar2 = (char *)httpd_get_parm(param_1,"en");
  bVar1 = false;
  __s2 = (char *)httpd_get_parm(param_1,"lan");
  __s2_00 = (char *)httpd_get_parm(param_1,"wan");
  __s2_01 = (char *)httpd_get_parm(param_1,"mem");
  pcVar3 = (char *)httpd_get_parm(param_1,"vlan");
  if (pcVar3 != (char *)0x0) {
    __s1 = (char *)nvram_get("x86_lan_vlan_en");
    if (__s1 != (char *)0x0) {
      iVar4 = strcmp(__s1,pcVar3);
      if (iVar4 == 0) goto LAB_00456978;
    }
    nvram_set("x86_lan_vlan_en",pcVar3);
    local_2c = 0;
    local_38 = &DAT_00487798;
    local_34 = "x86_lan_vlan";
    local_30 = pcVar3;
    _eval(&local_38,0,0,0);
    bVar1 = true;
  }
LAB_00456978:
  if (pcVar2 != (char *)0x0) {
    pcVar3 = (char *)nvram_get("x86_select_ifname_en");
    if (pcVar3 != (char *)0x0) {
      iVar4 = strcmp(pcVar3,pcVar2);
      if (iVar4 == 0) goto LAB_004569c8;
    }
    nvram_set("x86_select_ifname_en",pcVar2);
    bVar1 = true;
  }
LAB_004569c8:
  if (__s2 != (char *)0x0) {
    pcVar2 = (char *)nvram_get("x86_select_ifname_lan");
    if (pcVar2 != (char *)0x0) {
      iVar4 = strcmp(pcVar2,__s2);
      if (iVar4 == 0) goto LAB_00456a18;
    }
    nvram_set("x86_select_ifname_lan",__s2);
    bVar1 = true;
  }
LAB_00456a18:
  if (__s2_00 != (char *)0x0) {
    pcVar2 = (char *)nvram_get("x86_select_ifname_wan");
    if (pcVar2 != (char *)0x0) {
      iVar4 = strcmp(pcVar2,__s2_00);
      if (iVar4 == 0) goto LAB_00456a68;
    }
    nvram_set("x86_select_ifname_wan",__s2_00);
    bVar1 = true;
  }
LAB_00456a68:
  if (__s2_01 == (char *)0x0) {
LAB_00456b9c:
    if (!bVar1) {
      local_438 = 0x6572227b;
      local_434 = 0x303a2274;
      local_42c = 0x223a2267;
      local_424 = 0;
      local_430 = 0x736d222c;
      local_428 = 0x7d226b6f;
      httpd_cgi_ret(param_1,&local_438,0x14,4);
      return;
    }
  }
  else {
    pcVar2 = (char *)nvram_get("x86_select_ifname_mem");
    if (pcVar2 != (char *)0x0) {
      iVar4 = strcmp(pcVar2,__s2_01);
      if (iVar4 == 0) goto LAB_00456b9c;
    }
    nvram_set("x86_select_ifname_mem",__s2_01);
  }
  jhl_parm_commit();
  local_438 = 0x6572227b;
  local_434 = 0x303a2274;
  local_42c = 0x223a2267;
  local_424 = 0;
  local_430 = 0x736d222c;
  local_428 = 0x7d226b6f;
  httpd_cgi_ret(param_1,&local_438,0x14,4);
  return;
}

