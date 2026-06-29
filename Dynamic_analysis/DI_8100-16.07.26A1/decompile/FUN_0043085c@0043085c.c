/* 
 * Function: FUN_0043085c 
 * Address: 0x43085c 
 * Callers:  
 * Callees: 0x40cca0(httpd_get_parm), 0x40f5f4(httpd_cgi_ret) 
 */

/* WARNING: Type propagation algorithm not settling */

void FUN_0043085c(undefined4 param_1)

{
  char *pcVar1;
  char *pcVar2;
  char *pcVar3;
  char *pcVar4;
  char *pcVar5;
  char *pcVar6;
  char *pcVar7;
  char *pcVar8;
  char *pcVar9;
  char *pcVar10;
  char *pcVar11;
  char *pcVar12;
  char *pcVar13;
  char *pcVar14;
  undefined4 local_9b8;
  undefined4 local_9b4;
  undefined4 local_9b0;
  undefined4 local_9ac;
  undefined1 local_9a8;
  char acStack_5b8 [1024];
  char *local_1b8;
  char *local_1b4;
  char *local_1b0;
  char *local_1ac;
  char *local_1a8;
  char *local_1a4;
  char *local_1a0;
  char *local_19c;
  char *local_198;
  char *local_194;
  char *local_190;
  char *local_18c;
  char *local_188;
  char *local_184;
  char *local_180;
  char *local_17c;
  char *local_178;
  char *local_174;
  char *local_170;
  char *local_16c;
  char *local_168;
  char *local_164;
  char *local_160;
  char *local_15c;
  char *local_158;
  char *local_154;
  char *local_150;
  char *local_14c;
  char *local_148;
  char *local_144;
  char *local_140;
  char *local_13c;
  char *local_138;
  char *local_134;
  undefined *local_128;
  undefined *local_124;
  char *local_120;
  char *local_11c;
  char *local_118;
  char *local_114;
  char *local_110;
  char *local_10c;
  char *local_108;
  char *local_104;
  char *local_100;
  char *local_fc;
  char *local_f8;
  char *local_f4;
  char *local_f0;
  char *local_ec;
  char *local_e8;
  char *local_e4;
  char *local_e0;
  char *local_dc;
  char *local_d8;
  char *local_d4;
  char *local_d0;
  char *local_cc;
  char *local_c8;
  char *local_c4;
  char *local_c0;
  char *local_bc;
  char *local_b8;
  char *local_b4;
  char *local_b0;
  char *local_ac;
  char *local_a8;
  char *local_a4;
  char *local_a0;
  char *local_9c;
  char *local_98;
  undefined4 local_94;
  char *local_90;
  char *local_8c;
  char *local_88;
  char *local_84;
  char *local_80;
  char *local_7c;
  char *local_78;
  char *local_74;
  char *local_70;
  char *local_6c;
  char *local_68;
  char *local_64;
  char *local_60;
  char *local_5c;
  char *local_58;
  char *local_54;
  char *local_50;
  char *local_4c;
  char *local_48;
  char *local_44;
  char *local_40;
  char *local_3c;
  char *local_38;
  char *local_34;
  char *local_30;
  char *local_2c;
  
  memset(&local_9b8,0,0x400);
  memset(acStack_5b8,0,0x400);
  local_90 = (char *)httpd_get_parm(param_1,"hi_up");
  local_8c = (char *)httpd_get_parm(param_1,"hi_down");
  local_88 = (char *)httpd_get_parm(param_1,"hi_num1");
  local_84 = (char *)httpd_get_parm(param_1,"hi_num2");
  local_80 = (char *)httpd_get_parm(param_1,"hi_num21");
  local_7c = (char *)httpd_get_parm(param_1,"hi_num22");
  local_78 = (char *)httpd_get_parm(param_1,"ct_num1");
  local_74 = (char *)httpd_get_parm(param_1,"ct_num2");
  local_70 = (char *)httpd_get_parm(param_1,"ct_num21");
  local_6c = (char *)httpd_get_parm(param_1,"ct_num22");
  local_68 = (char *)httpd_get_parm(param_1,"ct_tcp");
  local_64 = (char *)httpd_get_parm(param_1,"ct_udp");
  local_60 = (char *)httpd_get_parm(param_1,"hi_tcp");
  local_5c = (char *)httpd_get_parm(param_1,"hi_udp");
  local_58 = (char *)httpd_get_parm(param_1,"http_mod_win");
  local_54 = (char *)httpd_get_parm(param_1,"tcpwin");
  local_50 = (char *)httpd_get_parm(param_1,"tcp_waiting_en");
  local_4c = (char *)httpd_get_parm(param_1,"hi_wait_tm");
  local_48 = (char *)httpd_get_parm(param_1,"ct_wait_tm");
  local_44 = (char *)httpd_get_parm(param_1,"hi_udp_num1");
  local_40 = (char *)httpd_get_parm(param_1,"hi_udp_num2");
  local_3c = (char *)httpd_get_parm(param_1,"hi_udp_num21");
  local_38 = (char *)httpd_get_parm(param_1,"hi_udp_num22");
  local_34 = (char *)httpd_get_parm(param_1,"ct_udp_num1");
  local_30 = (char *)httpd_get_parm(param_1,"ct_udp_num2");
  local_2c = (char *)httpd_get_parm(param_1,"ct_udp_num21");
  pcVar6 = (char *)httpd_get_parm(param_1,"ct_udp_num22");
  pcVar7 = (char *)httpd_get_parm(param_1,"hi_wait_tm2");
  pcVar8 = (char *)httpd_get_parm(param_1,"ct_wait_tm2");
  pcVar9 = (char *)httpd_get_parm(param_1,"ct_udp_wait_tm2");
  pcVar10 = (char *)httpd_get_parm(param_1,"sqos_limit_num");
  pcVar11 = (char *)httpd_get_parm(param_1,"sqos_ct_limit_num");
  pcVar12 = (char *)httpd_get_parm(param_1,"sqos_ct_xz_num");
  pcVar13 = (char *)httpd_get_parm(param_1,"p2p_yz_en");
  pcVar14 = (char *)nvram_get("qos2Et03");
  if ((pcVar14 == (char *)0x0) || (*pcVar14 == '\0')) {
    pcVar14 = (char *)get_qos_ext_def_parm();
    strncpy(acStack_5b8,pcVar14,0x400);
    split_string(acStack_5b8,0x7c,&local_1b8,0x22);
    local_118 = local_1b4;
    local_114 = local_1b0;
    local_110 = local_1ac;
    local_10c = local_1a8;
    local_108 = local_1a4;
    local_104 = local_1a0;
    local_100 = local_19c;
    local_fc = local_198;
    local_f8 = local_194;
    local_f4 = local_190;
    local_f0 = local_18c;
    local_ec = local_188;
    local_e8 = local_184;
    local_e4 = local_180;
    local_e0 = local_17c;
    local_dc = local_178;
    local_d8 = local_174;
    local_d4 = local_170;
    local_d0 = local_16c;
    local_cc = local_168;
    local_c8 = local_164;
    local_c4 = local_160;
    local_c0 = local_15c;
    local_bc = local_158;
    pcVar5 = local_150;
    pcVar4 = local_14c;
    pcVar3 = local_148;
    pcVar2 = local_144;
    pcVar1 = local_140;
    pcVar14 = local_13c;
    local_11c = local_90;
    local_b8 = local_2c;
  }
  else {
    strncpy(acStack_5b8,pcVar14,0x400);
    split_string(acStack_5b8,0x7c,&local_1b8,0x22);
    local_118 = local_1b4;
    local_114 = local_1b0;
    local_110 = local_1ac;
    local_10c = local_1a8;
    local_108 = local_1a4;
    local_104 = local_1a0;
    local_100 = local_19c;
    local_fc = local_198;
    local_f8 = local_194;
    local_f4 = local_190;
    local_f0 = local_18c;
    local_ec = local_188;
    local_e8 = local_184;
    local_e4 = local_180;
    local_e0 = local_17c;
    local_dc = local_178;
    local_d8 = local_174;
    local_d4 = local_170;
    local_d0 = local_16c;
    local_cc = local_168;
    local_c8 = local_164;
    local_c4 = local_160;
    local_c0 = local_15c;
    local_bc = local_158;
    pcVar5 = local_150;
    pcVar4 = local_14c;
    pcVar3 = local_148;
    pcVar2 = local_144;
    pcVar1 = local_140;
    pcVar14 = local_13c;
    local_11c = local_90;
    local_b8 = local_2c;
  }
  if ((local_11c == (char *)0x0) || (*local_11c == '\0')) {
    local_11c = local_1b8;
  }
  if ((local_8c != (char *)0x0) && (*local_8c != '\0')) {
    local_118 = local_8c;
  }
  if ((local_88 != (char *)0x0) && (*local_88 != '\0')) {
    local_114 = local_88;
  }
  if ((local_84 != (char *)0x0) && (*local_84 != '\0')) {
    local_110 = local_84;
  }
  if ((local_80 != (char *)0x0) && (*local_80 != '\0')) {
    local_10c = local_80;
  }
  if ((local_7c != (char *)0x0) && (*local_7c != '\0')) {
    local_108 = local_7c;
  }
  if ((local_78 != (char *)0x0) && (*local_78 != '\0')) {
    local_104 = local_78;
  }
  if ((local_74 != (char *)0x0) && (*local_74 != '\0')) {
    local_100 = local_74;
  }
  if ((local_70 != (char *)0x0) && (*local_70 != '\0')) {
    local_fc = local_70;
  }
  if ((local_6c != (char *)0x0) && (*local_6c != '\0')) {
    local_f8 = local_6c;
  }
  if ((local_68 != (char *)0x0) && (*local_68 != '\0')) {
    local_f4 = local_68;
  }
  if ((local_64 != (char *)0x0) && (*local_64 != '\0')) {
    local_f0 = local_64;
  }
  if ((local_60 != (char *)0x0) && (*local_60 != '\0')) {
    local_ec = local_60;
  }
  if ((local_5c != (char *)0x0) && (*local_5c != '\0')) {
    local_e8 = local_5c;
  }
  if ((local_58 != (char *)0x0) && (*local_58 != '\0')) {
    local_e4 = local_58;
  }
  if ((local_54 != (char *)0x0) && (*local_54 != '\0')) {
    local_e0 = local_54;
  }
  if ((local_50 != (char *)0x0) && (*local_50 != '\0')) {
    local_dc = local_50;
  }
  if ((local_4c != (char *)0x0) && (*local_4c != '\0')) {
    local_d8 = local_4c;
  }
  if ((local_48 != (char *)0x0) && (*local_48 != '\0')) {
    local_d4 = local_48;
  }
  if ((local_44 != (char *)0x0) && (*local_44 != '\0')) {
    local_d0 = local_44;
  }
  if ((local_40 != (char *)0x0) && (*local_40 != '\0')) {
    local_cc = local_40;
  }
  if ((local_3c != (char *)0x0) && (*local_3c != '\0')) {
    local_c8 = local_3c;
  }
  if ((local_38 != (char *)0x0) && (*local_38 != '\0')) {
    local_c4 = local_38;
  }
  if ((local_34 != (char *)0x0) && (*local_34 != '\0')) {
    local_c0 = local_34;
  }
  if ((local_30 != (char *)0x0) && (*local_30 != '\0')) {
    local_bc = local_30;
  }
  if ((local_b8 == (char *)0x0) || (*local_b8 == '\0')) {
    local_b8 = local_154;
  }
  if ((pcVar6 != (char *)0x0) && (*pcVar6 != '\0')) {
    pcVar5 = pcVar6;
  }
  if ((pcVar7 != (char *)0x0) && (*pcVar7 != '\0')) {
    pcVar4 = pcVar7;
  }
  if ((pcVar8 != (char *)0x0) && (*pcVar8 != '\0')) {
    pcVar3 = pcVar8;
  }
  if ((pcVar9 != (char *)0x0) && (*pcVar9 != '\0')) {
    pcVar2 = pcVar9;
  }
  if ((pcVar10 != (char *)0x0) && (*pcVar10 != '\0')) {
    pcVar1 = pcVar10;
  }
  if ((pcVar11 != (char *)0x0) && (*pcVar11 != '\0')) {
    pcVar14 = pcVar11;
  }
  if ((pcVar12 == (char *)0x0) || (*pcVar12 == '\0')) {
    pcVar12 = local_138;
  }
  if ((pcVar13 == (char *)0x0) || (*pcVar13 == '\0')) {
    pcVar13 = local_134;
  }
  local_128 = &DAT_00487798;
  local_124 = &DAT_00582928;
  local_120 = "ext_set";
  local_94 = 0;
  local_b4 = pcVar5;
  local_b0 = pcVar4;
  local_ac = pcVar3;
  local_a8 = pcVar2;
  local_a4 = pcVar1;
  local_a0 = pcVar14;
  local_9c = pcVar12;
  local_98 = pcVar13;
  local_90 = local_11c;
  local_8c = local_118;
  local_88 = local_114;
  local_84 = local_110;
  local_80 = local_10c;
  local_7c = local_108;
  local_78 = local_104;
  local_74 = local_100;
  local_70 = local_fc;
  local_6c = local_f8;
  local_68 = local_f4;
  local_64 = local_f0;
  local_60 = local_ec;
  local_5c = local_e8;
  local_58 = local_e4;
  local_54 = local_e0;
  local_50 = local_dc;
  local_4c = local_d8;
  local_48 = local_d4;
  local_44 = local_d0;
  local_40 = local_cc;
  local_3c = local_c8;
  local_38 = local_c4;
  local_34 = local_c0;
  local_30 = local_bc;
  local_2c = local_b8;
  _eval(&local_128,0,0,0);
  sprintf((char *)&local_9b8,
          "%s|%s|%s|%s|%s|%s|%s|%s|%s|%s|%s|%s|%s|%s|%s|%s|%s|%s|%s|%s|%s|%s|%s|%s|%s|%s|%s|%s|%s|%s|%s|%s|%s|%s"
          ,local_90,local_8c,local_88,local_84,local_80,local_7c,local_78,local_74,local_70,local_6c
          ,local_68,local_64,local_60,local_5c,local_58,local_54,local_50,local_4c,local_48,local_44
          ,local_40,local_3c,local_38,local_34,local_30,local_2c,pcVar5,pcVar4,pcVar3,pcVar2,pcVar1,
          pcVar14,pcVar12,pcVar13);
  nvram_set("qos2Et03",&local_9b8);
  jhl_parm_commit();
  local_9b8 = 0x7465727b;
  local_9b4 = 0x6d2c303a;
  local_9ac = 0x7d276b6f;
  local_9a8 = 0;
  local_9b0 = 0x273a6773;
  httpd_cgi_ret(param_1,&local_9b8,0x10,4);
  return;
}

