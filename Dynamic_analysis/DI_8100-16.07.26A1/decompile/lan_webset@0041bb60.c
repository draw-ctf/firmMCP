/* 
 * Function: lan_webset 
 * Address: 0x41bb60 
 * Callers: 0x41e374(base_network1_asp), 0x4835f8(shut_set_asp) 
 * Callees: 0x41b77c(jhl_web_save_parms), 0x41b8e4(jhl_web_save_parm), 0x46a858(user_opt_log_add) 
 */

bool lan_webset(undefined4 param_1)

{
  bool bVar1;
  undefined **ppuVar2;
  undefined4 *puVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  int iVar7;
  undefined *puVar8;
  undefined *puVar9;
  undefined *puVar10;
  undefined **ppuVar11;
  undefined4 *puVar12;
  bool bVar13;
  code *pcVar14;
  undefined4 local_50 [12];
  
  bVar1 = false;
  ppuVar2 = &PTR_s_dhcp_type_005d4490;
  puVar3 = local_50;
  do {
    puVar12 = puVar3;
    ppuVar11 = ppuVar2;
    puVar8 = ppuVar11[1];
    puVar9 = ppuVar11[2];
    puVar10 = ppuVar11[3];
    *puVar12 = *ppuVar11;
    puVar12[1] = puVar8;
    puVar12[2] = puVar9;
    puVar12[3] = puVar10;
    ppuVar2 = ppuVar11 + 4;
    puVar3 = puVar12 + 4;
  } while (ppuVar11 + 4 != &PTR_s_dhcp_bind_ipmac_en_005d44b0);
  puVar8 = ppuVar11[6];
  puVar12[5] = ppuVar11[5];
  puVar12[6] = puVar8;
  puVar12[4] = PTR_s_dhcp_bind_ipmac_en_005d44b0;
  iVar4 = jhl_web_save_parm(param_1,"anyip_en",1);
  iVar5 = jhl_web_save_parm(param_1,"anyip_timectl",1);
  iVar6 = jhl_web_save_parm(param_1,"dnsMaxtm",1);
  iVar7 = jhl_web_save_parm(param_1,"dnsEn",1);
  bVar13 = iVar6 != 0 || iVar7 != 0;
  if (bVar13) {
    dns_srv_start();
  }
  iVar6 = jhl_web_save_parm(param_1,"duolanlist",0);
  if ((iVar6 != 0) || (iVar6 = jhl_web_save_parm(param_1,"duolan_enble",0), iVar6 != 0)) {
    bVar13 = true;
    bVar1 = true;
    duolan_undo();
    jhl_web_save_parm(param_1,"duolanlist",1);
    jhl_web_save_parm(param_1,"duolan_enble",1);
    duolan_do(0);
  }
  iVar6 = jhl_web_save_parm(param_1,"lan_ipaddr",1);
  iVar7 = jhl_web_save_parm(param_1,"lan_netmask",1);
  if (iVar6 == 0 && iVar7 == 0) {
    iVar6 = jhl_web_save_parms(param_1,local_50,1);
    if (iVar6 == 0) goto LAB_0041bda8;
    pcVar14 = start_dhcp_server;
  }
  else {
    user_opt_log_add(param_1,&DAT_0057fcf4);
    jhl_web_save_parms(param_1,local_50,1);
    bVar1 = true;
    lanip_change();
    start_dhcp_server();
    start_rzgl(0);
    pcVar14 = start_arp_sys;
  }
  bVar13 = true;
  (*pcVar14)();
LAB_0041bda8:
  if (((iVar4 != 0) || (bVar1)) || (iVar5 != 0)) {
    bVar13 = true;
    anyip_do();
  }
  else if (bVar13 == false) {
    return false;
  }
  jhl_start_firewall();
  return bVar13;
}

