/* 
 * Function: jhl_nat_onebyone_add_iface 
 * Address: 0x421cd4 
 * Callers: 0x4221bc(menu_nat_asp), 0x422ae0(FUN_00422ae0) 
 * Callees:  
 */

undefined4 jhl_nat_onebyone_add_iface(undefined4 param_1,undefined4 param_2)

{
  undefined4 uVar1;
  char *pcVar2;
  char *pcVar3;
  int iVar4;
  char *__s1;
  undefined1 auStack_138 [256];
  undefined *local_38;
  char *local_34;
  undefined *local_30;
  undefined1 *local_2c;
  undefined *local_28;
  char *local_24;
  undefined4 local_20;
  
  memset(auStack_138,0,0x100);
  uVar1 = jhl_nvget("wan_ifname",param_1);
  pcVar2 = (char *)nvram_get(uVar1);
  if (pcVar2 == (char *)0x0) {
    pcVar2 = "";
  }
  uVar1 = jhl_nvget("wan_name",param_1);
  pcVar3 = (char *)nvram_get(uVar1);
  if (pcVar3 == (char *)0x0) {
    pcVar3 = "";
  }
  iVar4 = get_duolan_ip(0,0,param_2,0);
  if (iVar4 != 0) {
    return 0xffffffff;
  }
  if ((pcVar3 != (char *)0x0) && (*pcVar3 != '\0')) {
    if (pcVar2 == (char *)0x0) {
      return 0;
    }
    if (*pcVar2 == '\0') {
      return 0;
    }
    uVar1 = jhl_nvget("wan_down",param_1);
    __s1 = (char *)nvram_get(uVar1);
    if ((__s1 != (char *)0x0) && (iVar4 = strcmp(__s1,"1"), iVar4 == 0)) {
      return 0;
    }
    iVar4 = jhl_iface_link_up_check(pcVar2,param_1);
    if (iVar4 != 0) {
      return 0;
    }
    iVar4 = jhl_get_wan_proto(param_1);
    if ((iVar4 != 0) && (iVar4 != 8)) {
      iVar4 = jhl_check_wanup(param_1);
      if (iVar4 == 0) {
        return 0;
      }
      uVar1 = jhl_nvget("wan_netmask",param_1);
      uVar1 = jhl_nv_get_def(uVar1);
      ip_get_duolan(param_2,uVar1,auStack_138);
      local_38 = &DAT_00582880;
      local_34 = "addr";
      local_30 = &DAT_0057fdc4;
      local_20 = 0;
      local_28 = &DAT_00580534;
      local_2c = auStack_138;
      local_24 = pcVar3;
      _eval(&local_38,0,0,0);
    }
  }
  return 0;
}

