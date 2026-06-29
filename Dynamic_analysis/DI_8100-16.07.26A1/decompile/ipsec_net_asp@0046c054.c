/* 
 * Function: ipsec_net_asp 
 * Address: 0x46c054 
 * Callers:  
 * Callees: 0x40cca0(httpd_get_parm), 0x40f5f4(httpd_cgi_ret), 0x46acc0(mask_addr_to_inet), 0x46bd2c(ipsec_net_data) 
 */

void ipsec_net_asp(undefined4 param_1)

{
  char *pcVar1;
  int iVar2;
  char *pcVar3;
  undefined4 uVar4;
  undefined2 *puVar5;
  int iVar6;
  char local_2d30 [16];
  char local_2d20 [2];
  char local_2d1e;
  undefined2 local_2930 [5120];
  int local_130;
  undefined4 local_12c;
  undefined4 local_128;
  undefined4 local_124;
  undefined4 local_120;
  undefined4 local_11c;
  undefined4 local_118;
  undefined4 local_114;
  undefined4 local_110;
  undefined4 local_10c;
  char *local_108;
  char *local_104;
  undefined4 local_100;
  undefined4 local_fc;
  undefined4 local_f8;
  undefined4 local_f4;
  undefined4 local_f0;
  undefined4 local_ec;
  undefined4 local_e8;
  undefined4 local_e4;
  undefined4 local_e0;
  undefined4 local_dc;
  undefined4 local_d8;
  undefined4 local_d4;
  undefined4 local_d0;
  undefined2 *local_cc;
  char local_c0 [64];
  undefined4 local_80;
  undefined4 local_7c;
  undefined4 local_78;
  undefined4 local_74;
  undefined4 local_70;
  undefined4 local_6c;
  undefined4 local_68;
  undefined4 local_64;
  undefined4 local_60;
  undefined4 local_5c;
  undefined4 local_58;
  undefined4 local_54;
  undefined4 local_50;
  undefined4 local_4c;
  undefined4 local_48;
  undefined4 local_44;
  undefined4 local_40;
  undefined4 local_3c;
  undefined4 local_38;
  undefined4 local_34;
  undefined4 local_30;
  
  pcVar1 = (char *)httpd_get_parm(param_1,&DAT_0057e6f4);
  iVar2 = httpd_get_parm(param_1,"name");
  local_80 = httpd_get_parm(param_1,&DAT_00584578);
  local_7c = httpd_get_parm(param_1,&DAT_0058015c);
  local_78 = httpd_get_parm(param_1,"host_ip");
  local_74 = httpd_get_parm(param_1,"host_mask");
  local_70 = httpd_get_parm(param_1,"ipsec_ip");
  local_6c = httpd_get_parm(param_1,"remot_ip");
  local_68 = httpd_get_parm(param_1,"remot_mask");
  local_64 = httpd_get_parm(param_1,"ike_type");
  local_60 = httpd_get_parm(param_1,"psk_key");
  pcVar3 = (char *)httpd_get_parm(param_1,"enable");
  local_5c = httpd_get_parm(param_1,"ike_dh_group");
  local_58 = httpd_get_parm(param_1,"ike_encrypt");
  local_54 = httpd_get_parm(param_1,"ike_auth");
  local_50 = httpd_get_parm(param_1,"ike_lifetime");
  local_4c = httpd_get_parm(param_1,"ike_pfs_group");
  local_48 = httpd_get_parm(param_1,"ipsec_encrypt");
  local_44 = httpd_get_parm(param_1,"ipsec_auth");
  local_40 = httpd_get_parm(param_1,"ipsec_lifetime");
  local_3c = httpd_get_parm(param_1,"ip_compress");
  local_38 = httpd_get_parm(param_1,"ike_pfs");
  local_34 = httpd_get_parm(param_1,"dpd_time");
  local_30 = httpd_get_parm(param_1,"dpd_latertime");
  uVar4 = httpd_get_parm(param_1,"exchange_mode");
  puVar5 = (undefined2 *)httpd_get_parm(param_1,"ping_en");
  if ((pcVar1 != (char *)0x0) &&
     ((((iVar6 = strcmp(pcVar1,"add"), iVar6 == 0 || (iVar6 = strcmp(pcVar1,"mod"), iVar6 == 0)) ||
       (iVar6 = strcmp(pcVar1,"del"), iVar6 == 0)) || (iVar6 = strcmp(pcVar1,"enable"), iVar6 == 0))
     )) {
    iVar6 = strcmp(pcVar1,"enable");
    if (iVar6 == 0) {
      nvram_set("ipsec_net_enable",pcVar3);
      iVar6 = strcmp(pcVar3,"1");
      if (iVar6 == 0) {
        nvram_set("ipsec_mode",&DAT_00485e08);
        nvram_set("ipsec_road_enable",&DAT_00584bf0);
        nvram_set("ipsec_l2tp_enable",&DAT_00584bf0);
      }
      else {
        pcVar3 = (char *)nvram_get("ipsec_mode");
        if (pcVar3 == (char *)0x0) {
          pcVar3 = "none";
        }
        iVar6 = strcmp(pcVar3,"net");
        if (iVar6 == 0) {
          nvram_set("ipsec_mode",&DAT_00588c98);
        }
      }
    }
    iVar6 = strcmp(pcVar1,"del");
    if (((iVar6 == 0) || (iVar6 = strcmp(pcVar1,"mod"), iVar6 == 0)) ||
       (iVar6 = strcmp(pcVar1,"add"), iVar6 == 0)) {
      if (iVar2 == 0) {
        uVar4 = 0x12;
        local_2d1e = '\0';
        local_2d30[0xc] = 'u';
        local_2d30[0xd] = 's';
        local_2d30[0xe] = 'e';
        local_2d30[0xf] = 'r';
        local_2d20[0] = '\"';
        local_2d20[1] = '}';
        goto LAB_0046c744;
      }
      local_2930[0] = 0x20;
      pcVar3 = (char *)nvram_get("ipsec_net_users");
      if (pcVar3 == (char *)0x0) {
        pcVar3 = "";
      }
      iVar6 = strdb_del(pcVar3,local_2930,iVar2,0,0x3c,0x7c,0x1c);
      if (iVar6 == 1) {
        nvram_set("ipsec_net_users",local_2930);
      }
    }
    iVar6 = strcmp(pcVar1,"add");
    if ((iVar6 == 0) || (iVar6 = strcmp(pcVar1,"mod"), iVar6 == 0)) {
      local_12c = local_80;
      local_128 = local_7c;
      local_11c = local_70;
      local_110 = local_64;
      local_10c = local_60;
      local_100 = local_5c;
      local_fc = local_58;
      local_f8 = local_54;
      local_f4 = local_50;
      local_f0 = local_4c;
      local_ec = local_48;
      local_e8 = local_44;
      local_e4 = local_40;
      local_e0 = local_3c;
      local_dc = local_38;
      local_d8 = local_34;
      local_d4 = local_30;
      local_124 = local_78;
      local_120 = local_74;
      local_118 = local_6c;
      local_114 = local_68;
      local_cc = puVar5;
      if (puVar5 == (undefined2 *)0x0) {
        local_cc = &DAT_00584bf0;
      }
      local_130 = iVar2;
      local_d0 = uVar4;
      uVar4 = mask_addr_to_inet(local_74);
      local_c0[0] = '\0';
      local_c0[1] = '\0';
      local_c0[2] = '\0';
      local_c0[3] = '\0';
      local_c0[4] = '\0';
      local_c0[5] = '\0';
      local_c0[6] = '\0';
      local_c0[7] = '\0';
      local_c0[8] = '\0';
      local_c0[9] = '\0';
      local_c0[10] = '\0';
      local_c0[0xb] = '\0';
      local_c0[0xc] = '\0';
      local_c0[0xd] = '\0';
      local_c0[0xe] = '\0';
      local_c0[0xf] = '\0';
      local_c0[0x10] = '\0';
      local_c0[0x11] = '\0';
      local_c0[0x12] = '\0';
      local_c0[0x13] = '\0';
      local_c0[0x14] = '\0';
      local_c0[0x15] = '\0';
      local_c0[0x16] = '\0';
      local_c0[0x17] = '\0';
      local_c0[0x18] = '\0';
      local_c0[0x19] = '\0';
      local_c0[0x1a] = '\0';
      local_c0[0x1b] = '\0';
      local_c0[0x1c] = '\0';
      local_c0[0x1d] = '\0';
      local_c0[0x1e] = '\0';
      local_c0[0x1f] = '\0';
      local_c0[0x20] = '\0';
      local_c0[0x21] = '\0';
      local_c0[0x22] = '\0';
      local_c0[0x23] = '\0';
      local_c0[0x24] = '\0';
      local_c0[0x25] = '\0';
      local_c0[0x26] = '\0';
      local_c0[0x27] = '\0';
      local_c0[0x28] = '\0';
      local_c0[0x29] = '\0';
      local_c0[0x2a] = '\0';
      local_c0[0x2b] = '\0';
      local_c0[0x2c] = '\0';
      local_c0[0x2d] = '\0';
      local_c0[0x2e] = '\0';
      local_c0[0x2f] = '\0';
      local_c0[0x30] = '\0';
      local_c0[0x31] = '\0';
      local_c0[0x32] = '\0';
      local_c0[0x33] = '\0';
      local_c0[0x34] = '\0';
      local_c0[0x35] = '\0';
      local_c0[0x36] = '\0';
      local_c0[0x37] = '\0';
      local_c0[0x38] = '\0';
      local_c0[0x39] = '\0';
      local_c0[0x3a] = '\0';
      local_c0[0x3b] = '\0';
      local_c0[0x3c] = '\0';
      local_c0[0x3d] = '\0';
      local_c0[0x3e] = '\0';
      local_c0[0x3f] = '\0';
      sprintf(local_c0,"%s/%d",local_78,uVar4);
      uVar4 = mask_addr_to_inet(local_68);
      sprintf(local_c0 + 0x20,"%s/%d",local_6c,uVar4);
      local_108 = local_c0;
      local_104 = local_c0 + 0x20;
      pcVar1 = (char *)nvram_get("ipsec_net_users");
      if (pcVar1 == (char *)0x0) {
        pcVar1 = "";
      }
      iVar2 = strdb_add(pcVar1,local_2930,&local_130,0x1a,0x3c,0x7c);
      if (0 < iVar2) {
        nvram_set("ipsec_net_users",local_2930);
      }
    }
    jhl_parm_commit();
    _xstart("do-ipsec",0);
    ipsec_net_data(param_1);
    return;
  }
  uVar4 = 0x11;
  local_2d20[0] = '}';
  local_2d20[1] = '\0';
  local_2d30[0xc] = 'o';
  local_2d30[0xd] = 'p';
  local_2d30[0xe] = 't';
  local_2d30[0xf] = '\"';
LAB_0046c744:
  builtin_strncpy(local_2d30,"{\"err\":\"not ",0xc);
  httpd_cgi_ret(param_1,local_2d30,uVar4,4);
  return;
}

