/* 
 * Function: FUN_00419aa0 
 * Address: 0x419aa0 
 * Callers:  
 * Callees: 0x40f5f4(httpd_cgi_ret), 0x413330(mem_malloc) 
 */

void FUN_00419aa0(undefined4 param_1)

{
  int iVar1;
  char *pcVar2;
  undefined4 uVar3;
  char *pcVar4;
  int iVar5;
  char *pcVar6;
  int iVar7;
  int iVar8;
  int iVar9;
  char local_128 [4];
  char local_124 [4];
  char local_120 [4];
  char local_11c [244];
  
  iVar1 = sq_file_get_max_wan();
  pcVar2 = (char *)mem_malloc(0x100000);
  if (pcVar2 == (char *)0x0) {
    local_11c[0] = '[';
    local_11c[1] = ']';
    local_11c[2] = '}';
    local_11c[3] = '\0';
    local_128[0] = '{';
    local_128[1] = 'i';
    local_128[2] = 'n';
    local_128[3] = 't';
    local_124[0] = 'e';
    local_124[1] = 'r';
    local_124[2] = 'f';
    local_124[3] = 'a';
    local_120[0] = 'c';
    local_120[1] = 'e';
    local_120[2] = 's';
    local_120[3] = ':';
    pcVar2 = local_128;
    iVar9 = 0xf;
    uVar3 = 4;
  }
  else {
    builtin_strncpy(pcVar2,"{interfaces:[ {iface:\'lan\',wan_name:\'LAN\'},",0x2c);
    iVar9 = 0x2b;
    iVar8 = 0;
    if (0 < iVar1) {
      do {
        while( true ) {
          uVar3 = jhl_nvget("wan_ifname",iVar8);
          pcVar4 = (char *)nvram_get(uVar3);
          pcVar6 = "";
          if (pcVar4 != (char *)0x0) {
            pcVar6 = pcVar4;
          }
          jhl_get_wan_proto(iVar8);
          if ((pcVar6 == (char *)0x0) || (*pcVar6 == '\0')) goto LAB_00419cd4;
          uVar3 = jhl_nvget("wan_down",iVar8);
          pcVar4 = (char *)nvram_get(uVar3);
          if ((pcVar4 == (char *)0x0) || (iVar5 = strcmp(pcVar4,"1"), iVar5 != 0)) break;
LAB_00419bdc:
          iVar8 = iVar8 + 1;
          if (iVar1 <= iVar8) goto LAB_00419cd4;
        }
        iVar5 = jhl_iface_link_up_check(pcVar6,iVar8);
        iVar7 = iVar8 + 1;
        if (iVar5 != 0) goto LAB_00419bdc;
        iVar8 = sprintf(pcVar2 + iVar9,"{iface:\'wan_%d\',wan_name:\'WAN%d\'},",iVar8,iVar7);
        iVar9 = iVar9 + iVar8;
        iVar8 = iVar7;
      } while (iVar7 < iVar1);
    }
LAB_00419cd4:
    iVar1 = 0;
    do {
      uVar3 = jhl_vpnget("vpn_proto",iVar1);
      pcVar6 = (char *)nvram_get(uVar3);
      if ((pcVar6 == (char *)0x0) || (iVar8 = strcmp(pcVar6,"off"), iVar8 != 0)) {
        iVar8 = sprintf(pcVar2 + iVar9,"{iface:\'vpn_%d\',wan_name:\'vpn%d\'},",iVar1,iVar1 + 1);
        iVar9 = iVar9 + iVar8;
      }
      iVar1 = iVar1 + 1;
    } while (iVar1 < 0x14);
    builtin_strncpy(pcVar2 + iVar9 + -1,"]} ",4);
    iVar9 = iVar9 + 2;
    uVar3 = 8;
  }
  httpd_cgi_ret(param_1,pcVar2,iVar9,uVar3);
  return;
}

