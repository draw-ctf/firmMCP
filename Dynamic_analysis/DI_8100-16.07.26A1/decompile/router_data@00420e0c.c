/* 
 * Function: router_data 
 * Address: 0x420e0c 
 * Callers:  
 * Callees: 0x40f5f4(httpd_cgi_ret), 0x413330(mem_malloc), 0x417e70(asp_activeroutes), 0x41a100(get_nvarms), 0x4322b4(get_wans_data) 
 */

void router_data(undefined4 param_1)

{
  char *__s;
  int iVar1;
  int iVar2;
  int iVar3;
  undefined4 uVar4;
  char *pcVar5;
  undefined4 uVar6;
  char *pcVar7;
  int iVar8;
  int iVar9;
  int iVar10;
  char local_38 [2];
  char local_36;
  undefined *local_30;
  undefined *local_2c;
  undefined *local_28;
  undefined *local_24;
  
  local_30 = PTR_s_routes_static_005d4504;
  local_2c = PTR_s_lan_ifname_005d4508;
  local_24 = PTR_s__005d4510;
  local_28 = PTR_s__005d450c;
  __s = (char *)mem_malloc(0x100000);
  iVar10 = 0;
  if (__s == (char *)0x0) {
    local_38[0] = '{';
    local_38[1] = '}';
    local_36 = '\0';
    httpd_cgi_ret(param_1,local_38,2,4);
    return;
  }
  iVar1 = sprintf(__s,"{\"dual_lan\":\"%d\",",0);
  iVar2 = get_nvarms(&local_30,__s + iVar1,0x100000 - iVar1);
  iVar8 = iVar1 + iVar2;
  iVar3 = asp_activeroutes(__s + iVar8);
  iVar9 = iVar8 + iVar3 + 8;
  builtin_strncpy(__s + iVar1 + iVar2 + iVar3,",\"wans\":",9);
  iVar1 = get_wans_data(__s + iVar9,0x100000 - iVar9);
  builtin_strncpy(__s + iVar8 + iVar3 + iVar1 + 8,",\"vpns\":[ ",0xb);
  iVar1 = iVar9 + iVar1 + 10;
  do {
    uVar4 = jhl_vpnget("vpn_proto",iVar10);
    pcVar5 = (char *)nvram_get(uVar4);
    if (pcVar5 == (char *)0x0) {
LAB_00420fb8:
      iVar2 = sprintf(__s + iVar1,"{\"iface\":%d},",iVar10);
      iVar1 = iVar1 + iVar2;
    }
    else {
      iVar2 = strcmp(pcVar5,"off");
      if (iVar2 != 0) goto LAB_00420fb8;
    }
    iVar10 = iVar10 + 1;
    if (0x13 < iVar10) {
      builtin_strncpy(__s + iVar1 + -1,"],\"lans\":[ ",0xc);
      pcVar7 = "{\"iface\":0,\"ifname\":\"LAN\",\"show_ifname\":\"LAN\"} ";
      pcVar5 = __s + iVar1 + 10;
      do {
        uVar4 = *(undefined4 *)(pcVar7 + 4);
        uVar6 = *(undefined4 *)(pcVar7 + 8);
        *(undefined4 *)pcVar5 = *(undefined4 *)pcVar7;
        *(undefined4 *)(pcVar5 + 4) = uVar4;
        uVar4 = *(undefined4 *)(pcVar7 + 0xc);
        *(undefined4 *)(pcVar5 + 8) = uVar6;
        pcVar7 = pcVar7 + 0x10;
        *(undefined4 *)(pcVar5 + 0xc) = uVar4;
        pcVar5 = pcVar5 + 0x10;
      } while (pcVar7 != "portforward");
      (__s + iVar1 + 0x38)[1] = '\0';
      __s[iVar1 + 0x38] = ']';
      __s[iVar1 + 0x39] = '}';
      (__s + iVar1 + 0x39)[1] = '\0';
      httpd_cgi_ret(param_1,__s,iVar1 + 0x3a,8);
      return;
    }
  } while( true );
}

