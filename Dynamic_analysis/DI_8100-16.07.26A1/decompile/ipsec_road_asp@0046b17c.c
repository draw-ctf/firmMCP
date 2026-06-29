/* 
 * Function: ipsec_road_asp 
 * Address: 0x46b17c 
 * Callers:  
 * Callees: 0x40cca0(httpd_get_parm), 0x46acc0(mask_addr_to_inet), 0x46ad50(ipsec_road_data) 
 */

void ipsec_road_asp(undefined4 param_1)

{
  undefined4 uVar1;
  undefined4 uVar2;
  undefined4 uVar3;
  undefined4 uVar4;
  undefined4 uVar5;
  undefined4 uVar6;
  undefined4 uVar7;
  undefined4 uVar8;
  undefined4 uVar9;
  int iVar10;
  char *pcVar11;
  undefined *puVar12;
  char local_70 [32];
  undefined4 local_50;
  undefined4 local_4c;
  char *local_48;
  undefined4 local_44;
  undefined4 local_40;
  undefined4 local_3c;
  undefined4 local_38;
  undefined4 local_34;
  undefined4 local_30;
  
  local_70[0] = '\0';
  local_70[1] = '\0';
  local_70[2] = '\0';
  local_70[3] = '\0';
  local_70[4] = '\0';
  local_70[5] = '\0';
  local_70[6] = '\0';
  local_70[7] = '\0';
  local_70[8] = '\0';
  local_70[9] = '\0';
  local_70[10] = '\0';
  local_70[0xb] = '\0';
  local_70[0xc] = '\0';
  local_70[0xd] = '\0';
  local_70[0xe] = '\0';
  local_70[0xf] = '\0';
  local_70[0x10] = '\0';
  local_70[0x11] = '\0';
  local_70[0x12] = '\0';
  local_70[0x13] = '\0';
  local_70[0x14] = '\0';
  local_70[0x15] = '\0';
  local_70[0x16] = '\0';
  local_70[0x17] = '\0';
  local_70[0x18] = '\0';
  local_70[0x19] = '\0';
  local_70[0x1a] = '\0';
  local_70[0x1b] = '\0';
  local_70[0x1c] = '\0';
  local_70[0x1d] = '\0';
  local_70[0x1e] = '\0';
  local_70[0x1f] = '\0';
  uVar1 = httpd_get_parm(param_1,"host_ip");
  uVar2 = httpd_get_parm(param_1,"host_mask");
  local_50 = httpd_get_parm(param_1,"ike_type");
  local_4c = httpd_get_parm(param_1,"psk_key");
  local_48 = (char *)httpd_get_parm(param_1,"enable");
  local_44 = httpd_get_parm(param_1,"ike_dh_group");
  local_40 = httpd_get_parm(param_1,"ike_encrypt");
  local_3c = httpd_get_parm(param_1,"ike_auth");
  local_38 = httpd_get_parm(param_1,"ike_lifetime");
  local_34 = httpd_get_parm(param_1,"ike_pfs_group");
  local_30 = httpd_get_parm(param_1,"ipsec_encrypt");
  uVar3 = httpd_get_parm(param_1,"ipsec_auth");
  uVar4 = httpd_get_parm(param_1,"ipsec_lifetime");
  uVar5 = httpd_get_parm(param_1,"ip_compress");
  uVar6 = httpd_get_parm(param_1,"ike_pfs");
  uVar7 = httpd_get_parm(param_1,"dpd_time");
  uVar8 = httpd_get_parm(param_1,"dpd_latertime");
  uVar9 = mask_addr_to_inet(uVar2);
  sprintf(local_70,"%s/%d",uVar1,uVar9);
  nvram_set("ipsec_road_enable",local_48);
  nvram_set("ipsec_road_host_ip",uVar1);
  nvram_set("ipsec_road_host_mask",uVar2);
  nvram_set("ipsec_road_host_ip_mask",local_70);
  nvram_set("ipsec_road_ike_type",local_50);
  nvram_set("ipsec_road_psk_key",local_4c);
  nvram_set("ipsec_road_ike_dh_group",local_44);
  nvram_set("ipsec_road_ike_encrypt",local_40);
  nvram_set("ipsec_road_ike_auth",local_3c);
  nvram_set("ipsec_road_ike_lifetime",local_38);
  nvram_set("ipsec_road_ike_pfs_group",local_34);
  nvram_set("ipsec_road_ipsec_encrypt",local_30);
  nvram_set("ipsec_road_ipsec_auth",uVar3);
  nvram_set("ipsec_road_ipsec_lifetime",uVar4);
  nvram_set("ipsec_road_ip_compress",uVar5);
  nvram_set("ipsec_road_ike_pfs",uVar6);
  nvram_set("ipsec_road_dpd_time",uVar7);
  nvram_set("ipsec_road_dpd_latertime",uVar8);
  iVar10 = strcmp(local_48,"1");
  if (iVar10 == 0) {
    nvram_set("ipsec_mode",&DAT_00588c5c);
    nvram_set("ipsec_l2tp_enable",PTR_DAT_005cfad4);
    pcVar11 = "ipsec_net_enable";
    puVar12 = PTR_DAT_005cfad4;
  }
  else {
    pcVar11 = (char *)nvram_get("ipsec_mode");
    if (pcVar11 == (char *)0x0) {
      pcVar11 = "none";
    }
    iVar10 = strcmp(pcVar11,"road");
    if (iVar10 != 0) goto LAB_0046b610;
    pcVar11 = "ipsec_mode";
    puVar12 = &DAT_00588c98;
  }
  nvram_set(pcVar11,puVar12);
LAB_0046b610:
  jhl_parm_commit();
  _xstart("do-ipsec",0);
  ipsec_road_data(param_1);
  return;
}

