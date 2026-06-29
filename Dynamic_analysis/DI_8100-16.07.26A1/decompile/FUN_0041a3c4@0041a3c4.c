/* 
 * Function: FUN_0041a3c4 
 * Address: 0x41a3c4 
 * Callers:  
 * Callees:  
 */

undefined4 FUN_0041a3c4(void)

{
  int iVar1;
  undefined4 uVar2;
  char *pcVar3;
  char *pcVar4;
  int iVar5;
  char *pcVar6;
  char *pcVar7;
  int iVar8;
  int iVar9;
  
  iVar9 = 0;
  iVar1 = sq_file_get_max_wan();
  if (0 < iVar1) {
    do {
      uVar2 = jhl_nvget("wan_ifname",iVar9);
      pcVar3 = (char *)nvram_get(uVar2);
      if (pcVar3 == (char *)0x0) {
        pcVar3 = "";
      }
      if (*pcVar3 == '\0') {
        return 0;
      }
      uVar2 = jhl_nvget("wan_down",iVar9);
      pcVar4 = (char *)nvram_get(uVar2);
      if (((pcVar4 == (char *)0x0) || (iVar5 = strcmp(pcVar4,"1"), iVar5 != 0)) &&
         (iVar5 = jhl_iface_link_up_check(pcVar3,iVar9), iVar5 == 0)) {
        pcVar3 = "0.0.0.0";
        iVar5 = jhl_get_wan_proto(iVar9);
        uVar2 = jhl_nvget("wan_ipaddr",iVar9);
        pcVar6 = (char *)nvram_get(uVar2);
        pcVar4 = pcVar3;
        if (pcVar6 != (char *)0x0) {
          pcVar4 = pcVar6;
        }
        uVar2 = jhl_nvget("wan_netmask",iVar9);
        pcVar7 = (char *)nvram_get(uVar2);
        pcVar6 = pcVar3;
        if (pcVar7 != (char *)0x0) {
          pcVar6 = pcVar7;
        }
        uVar2 = jhl_nvget("wan_gateway",iVar9);
        pcVar7 = (char *)nvram_get(uVar2);
        if (pcVar7 != (char *)0x0) {
          pcVar3 = pcVar7;
        }
        iVar8 = jhl_check_wanup(iVar9);
        if (((iVar5 - 3U < 2) || (iVar5 == 7)) || ((iVar5 == 5 || ((iVar5 == 6 || (iVar5 == 10))))))
        {
          if (iVar8 != 0) {
            uVar2 = jhl_nvget("ppp_get_ip",iVar9);
            pcVar4 = (char *)nvram_get(uVar2);
            pcVar6 = "255.255.255.255";
            uVar2 = jhl_nvget("ppp_gw",iVar9);
            pcVar7 = (char *)nvram_get(uVar2);
            pcVar3 = pcVar4;
            if (pcVar7 != (char *)0x0) {
              pcVar3 = pcVar7;
            }
            goto LAB_0041a6d4;
          }
LAB_0041a5d0:
          pcVar6 = "0.0.0.0";
          pcVar3 = pcVar6;
          pcVar4 = pcVar6;
        }
        else {
          if (iVar8 == 0) goto LAB_0041a5d0;
LAB_0041a6d4:
          if (((pcVar4 == (char *)0x0) || (pcVar6 == (char *)0x0)) || (pcVar3 == (char *)0x0))
          goto LAB_0041a430;
        }
        iVar5 = strcmp(pcVar4,"0.0.0.0");
        if (((iVar5 != 0) && (iVar5 = strcmp(pcVar6,"0.0.0.0"), iVar5 != 0)) &&
           (iVar5 = strcmp(pcVar3,"0.0.0.0"), iVar5 != 0)) {
          return 1;
        }
      }
LAB_0041a430:
      iVar9 = iVar9 + 1;
    } while (iVar9 < iVar1);
  }
  return 0;
}

