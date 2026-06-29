/* 
 * Function: macset_data 
 * Address: 0x420410 
 * Callers:  
 * Callees: 0x40f5f4(httpd_cgi_ret), 0x413330(mem_malloc), 0x417d2c(get_client_info), 0x41a100(get_nvarms), 0x41a8a4(get_wan_nvarms) 
 */

void macset_data(int param_1)

{
  undefined1 *puVar1;
  int iVar2;
  int iVar3;
  char local_80 [2];
  char local_7e;
  undefined1 auStack_78 [32];
  undefined1 auStack_58 [32];
  undefined *local_38;
  undefined *local_34;
  undefined *local_30;
  undefined *local_2c;
  undefined *local_28;
  undefined *local_24;
  undefined *local_20;
  undefined *local_1c;
  
  local_2c = PTR_s__005d44dc;
  local_1c = PTR_s__005d44ec;
  local_38 = PTR_s_mac_deflan_005d44d0;
  local_34 = PTR_s_mac_lan_005d44d4;
  local_30 = PTR_s__005d44d8;
  local_28 = PTR_s_mac_defwan_005d44e0;
  local_24 = PTR_s_mac_wan_005d44e4;
  local_20 = PTR_s__005d44e8;
  puVar1 = (undefined1 *)mem_malloc(0x100000);
  if (puVar1 != (undefined1 *)0x0) {
    *puVar1 = 0x7b;
    puVar1[1] = 0;
    iVar2 = get_nvarms(&local_38,puVar1 + 1,0xfffff);
    iVar2 = iVar2 + 1;
    iVar3 = get_wan_nvarms(&local_28,puVar1 + iVar2,0x100000 - iVar2);
    iVar2 = iVar2 + iVar3;
    iVar3 = get_client_info(auStack_78,auStack_58,param_1 + 0x19248);
    if (iVar3 == 0) {
      iVar2 = iVar2 + -1;
      (puVar1 + iVar2)[1] = 0;
      puVar1[iVar2] = 0x7d;
      iVar3 = 1;
    }
    else {
      iVar3 = sprintf(puVar1 + iVar2,"compmac:\'%s\'}",auStack_78);
    }
    httpd_cgi_ret(param_1,puVar1,iVar2 + iVar3,8);
    return;
  }
  local_7e = '\0';
  local_80[0] = '{';
  local_80[1] = '}';
  httpd_cgi_ret(param_1,local_80,2,4);
  return;
}

