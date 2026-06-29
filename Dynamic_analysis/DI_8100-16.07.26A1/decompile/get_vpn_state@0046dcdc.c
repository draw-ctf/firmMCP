/* 
 * Function: get_vpn_state 
 * Address: 0x46dcdc 
 * Callers: 0x46e698(vpn_state_data) 
 * Callees: 0x41841c(jhl_vpn_link_uptime) 
 */

int get_vpn_state(uint param_1)

{
  uint uVar1;
  uint *puVar2;
  undefined4 uVar3;
  char *pcVar4;
  int iVar5;
  undefined2 *puVar6;
  undefined1 *puVar7;
  int iVar8;
  char *pcVar9;
  char *pcVar10;
  undefined2 *puVar11;
  int iVar12;
  int iVar13;
  undefined1 auStack_a8 [128];
  
  uVar1 = param_1 + 3 & 3;
  puVar2 = (uint *)((param_1 + 3) - uVar1);
  *puVar2 = *puVar2 & -1 << (uVar1 + 1) * 8 | 0x61747322U >> (3 - uVar1) * 8;
  uVar1 = param_1 & 3;
  *(uint *)(param_1 - uVar1) =
       *(uint *)(param_1 - uVar1) & 0xffffffffU >> (4 - uVar1) * 8 | 0x61747322 << uVar1 * 8;
  iVar12 = 10;
  iVar13 = 0;
  *(undefined4 *)(param_1 + 4) = 0x3a226574;
  *(undefined1 *)(param_1 + 8) = 0x5b;
  *(undefined1 *)(param_1 + 9) = 0x20;
  *(undefined1 *)(param_1 + 10) = 0;
  do {
    while( true ) {
      uVar3 = jhl_vpnget("vpn_proto",iVar13);
      pcVar4 = (char *)jhl_nv_get_def(uVar3);
      iVar5 = sprintf((char *)(param_1 + iVar12),"{\"iface\":%d,\"vpn_proto\":\"%s\",",iVar13,pcVar4
                     );
      iVar12 = iVar12 + iVar5;
      iVar5 = strcmp(pcVar4,"off");
      if (iVar5 == 0) break;
      uVar3 = jhl_vpnget("vpn_run",iVar13);
      puVar6 = (undefined2 *)nvram_get(uVar3);
      puVar11 = &DAT_00584bf0;
      if (puVar6 != (undefined2 *)0x0) {
        puVar11 = puVar6;
      }
      iVar5 = sprintf((char *)(param_1 + iVar12),"\"vpn_run\":\"%s\",",puVar11);
      iVar12 = iVar12 + iVar5;
      iVar5 = J_atoi(puVar11);
      if (iVar5 == 2) {
        jhl_vpn_link_uptime(auStack_a8,iVar13);
        iVar5 = sprintf((char *)(param_1 + iVar12),"\"vpn_time\":\"%s\",",auStack_a8);
        uVar3 = jhl_vpnget("vpn_run_wan",iVar13);
        pcVar4 = " ";
        puVar6 = (undefined2 *)nvram_get(uVar3);
        puVar11 = &DAT_00584bf0;
        if (puVar6 != (undefined2 *)0x0) {
          puVar11 = puVar6;
        }
        iVar8 = J_atoi(puVar11);
        iVar8 = sprintf((char *)(param_1 + iVar12 + iVar5),"\"vpn_run_wan\":\"WAN%lu\",",iVar8 + 1);
        iVar8 = iVar12 + iVar5 + iVar8;
        uVar3 = jhl_vpnget("vpn_localip",iVar13);
        pcVar9 = (char *)nvram_get(uVar3);
        pcVar10 = pcVar4;
        if (pcVar9 != (char *)0x0) {
          pcVar10 = pcVar9;
        }
        iVar12 = sprintf((char *)(param_1 + iVar8),"\"vpn_localip\":\"%s\",",pcVar10);
        iVar8 = iVar8 + iVar12;
        uVar3 = jhl_vpnget("vpn_peerip",iVar13);
        pcVar9 = (char *)nvram_get(uVar3);
        pcVar10 = pcVar4;
        if (pcVar9 != (char *)0x0) {
          pcVar10 = pcVar9;
        }
        iVar12 = sprintf((char *)(param_1 + iVar8),"\"vpn_peerip\":\"%s\",",pcVar10);
        iVar8 = iVar8 + iVar12;
        uVar3 = jhl_vpnget("vpn_link",iVar13);
        pcVar9 = (char *)nvram_get(uVar3);
        pcVar10 = pcVar4;
        if (pcVar9 != (char *)0x0) {
          pcVar10 = pcVar9;
        }
        iVar12 = sprintf((char *)(param_1 + iVar8),"\"vpn_link\":\"%s\",",pcVar10);
        iVar8 = iVar8 + iVar12;
        uVar3 = jhl_vpnget("vpn_run_mtu",iVar13);
        pcVar9 = (char *)nvram_get(uVar3);
        pcVar10 = pcVar4;
        if (pcVar9 != (char *)0x0) {
          pcVar10 = pcVar9;
        }
        iVar12 = sprintf((char *)(param_1 + iVar8),"\"vpn_run_mtu\":\"%s\",",pcVar10);
        iVar8 = iVar8 + iVar12;
        uVar3 = jhl_vpnget("vpn_get_dns",iVar13);
        pcVar10 = (char *)nvram_get(uVar3);
        if (pcVar10 != (char *)0x0) {
          pcVar4 = pcVar10;
        }
        iVar12 = sprintf((char *)(param_1 + iVar8),"\"vpn_get_dns\":\"%s\",",pcVar4);
        iVar12 = iVar8 + iVar12;
      }
      else {
        if (iVar5 != 1) break;
        uVar3 = jhl_vpnget("vpn_run_wan",iVar13);
        puVar6 = (undefined2 *)nvram_get(uVar3);
        puVar11 = &DAT_00584bf0;
        if (puVar6 != (undefined2 *)0x0) {
          puVar11 = puVar6;
        }
        iVar5 = J_atoi(puVar11);
        iVar5 = sprintf((char *)(param_1 + iVar12),"\"vpn_run_wan\":\"WAN%lu\",",iVar5 + 1);
        iVar12 = iVar12 + iVar5;
      }
      iVar13 = iVar13 + 1;
      puVar7 = (undefined1 *)(param_1 + iVar12 + -1);
      puVar7[2] = 0;
      *puVar7 = 0x7d;
      puVar7[1] = 0x2c;
      iVar12 = iVar12 + 1;
      if (0x13 < iVar13) goto LAB_0046df14;
    }
    iVar13 = iVar13 + 1;
    puVar7 = (undefined1 *)(param_1 + iVar12 + -1);
    puVar7[2] = 0;
    *puVar7 = 0x7d;
    puVar7[1] = 0x2c;
    iVar12 = iVar12 + 1;
  } while (iVar13 < 0x14);
LAB_0046df14:
  puVar7 = (undefined1 *)(param_1 + iVar12 + -1);
  puVar7[2] = 0;
  *puVar7 = 0x5d;
  puVar7[1] = 0x2c;
  return iVar12 + 1;
}

