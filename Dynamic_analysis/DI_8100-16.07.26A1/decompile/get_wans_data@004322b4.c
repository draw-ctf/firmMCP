/* 
 * Function: get_wans_data 
 * Address: 0x4322b4 
 * Callers: 0x420e0c(router_data), 0x42127c(nat_base_data), 0x421b44(menu_nat_data), 0x423664(menu_nat_more_data), 0x424b04(upnp_data_send), 0x428de8(mrcl_rule_data), 0x432a10(wansvpns_data), 0x4363e0(spqos_data), 0x43f49c(arp_st_data), 0x43fe80(arp_list_data), 0x445320(jingx_data), 0x45cd80(dns_tebie_data), 0x462f80(mrprot_data), 0x46e188(vpn_client_data), 0x482de0(menu_1_1_data) 
 * Callees:  
 */

int get_wans_data(undefined1 *param_1,int param_2)

{
  int iVar1;
  undefined4 uVar2;
  char *pcVar3;
  char *pcVar4;
  int iVar5;
  char *pcVar6;
  undefined1 *puVar7;
  int iVar8;
  int iVar9;
  
  iVar1 = sq_file_get_max_wan();
  iVar9 = 2;
  iVar8 = 0;
  param_1[2] = 0;
  *param_1 = 0x5b;
  param_1[1] = 0x20;
  if (0 < iVar1) {
    do {
      while( true ) {
        if (param_2 + -100 < iVar9) goto LAB_004324a0;
        uVar2 = jhl_nvget("wan_ifname",iVar8);
        pcVar3 = (char *)nvram_get(uVar2);
        if (pcVar3 == (char *)0x0) {
          pcVar3 = "";
        }
        if (*pcVar3 == '\0') goto LAB_004324a0;
        uVar2 = jhl_nvget("wan_down",iVar8);
        pcVar4 = (char *)nvram_get(uVar2);
        if (((pcVar4 == (char *)0x0) || (iVar5 = strcmp(pcVar4,"1"), iVar5 != 0)) &&
           (iVar5 = jhl_iface_link_up_check(pcVar3,iVar8), iVar5 == 0)) break;
        iVar8 = iVar8 + 1;
        if (iVar1 <= iVar8) goto LAB_004324a0;
      }
      uVar2 = jhl_nvget("wan_name",iVar8);
      pcVar6 = (char *)nvram_get(uVar2);
      pcVar4 = "";
      if (pcVar6 != (char *)0x0) {
        pcVar4 = pcVar6;
      }
      iVar5 = sprintf(param_1 + iVar9,"{\"iface\":%d,\"wan_ifname\":\"%s\",\"wan_name\":\"%s\"",
                      iVar8,pcVar3,pcVar4);
      puVar7 = param_1 + iVar9 + iVar5;
      iVar8 = iVar8 + 1;
      *puVar7 = 0x7d;
      puVar7[1] = 0x2c;
      puVar7[2] = 0;
      iVar9 = iVar9 + iVar5 + 2;
    } while (iVar8 < iVar1);
  }
LAB_004324a0:
  (param_1 + iVar9 + -1)[1] = 0;
  param_1[iVar9 + -1] = 0x5d;
  return iVar9;
}

