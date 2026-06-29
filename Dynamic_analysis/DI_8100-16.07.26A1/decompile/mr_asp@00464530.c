/* 
 * Function: mr_asp 
 * Address: 0x464530 
 * Callers:  
 * Callees: 0x40cca0(httpd_get_parm), 0x40f5f4(httpd_cgi_ret) 
 */

/* WARNING: Type propagation algorithm not settling */

void mr_asp(undefined4 param_1)

{
  char cVar1;
  bool bVar2;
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
  char *pcVar15;
  int iVar16;
  undefined4 uVar17;
  char *pcVar18;
  int iVar19;
  int iVar20;
  char **ppcVar21;
  undefined4 *puVar22;
  char *pcVar23;
  int iVar24;
  undefined4 local_19b0;
  undefined4 local_19ac;
  undefined4 local_19a8;
  undefined4 local_19a4;
  undefined4 local_19a0;
  undefined1 local_199c;
  char acStack_18e8 [32];
  char local_18c8 [5120];
  char acStack_4c8 [512];
  undefined1 auStack_2c8 [24];
  undefined4 local_2b0;
  undefined4 local_2ac;
  undefined4 local_2a8;
  undefined4 local_2a4;
  undefined4 local_2a0;
  undefined4 local_29c;
  undefined4 local_298;
  undefined4 local_294;
  undefined4 local_290;
  undefined4 local_28c;
  undefined4 local_288;
  undefined4 local_284;
  undefined4 local_280;
  undefined4 local_27c;
  undefined2 local_278 [32];
  char *local_238;
  char *local_234;
  char *local_230;
  char *local_22c;
  char *local_228;
  char *local_224;
  char *local_220;
  char *local_21c;
  char *local_218;
  char *local_214;
  char *local_210;
  char *local_20c;
  char *local_208;
  undefined *local_1f8;
  undefined *local_1f4;
  char *local_1f0;
  undefined4 local_1ec;
  undefined4 local_1e8;
  undefined *local_1e0;
  undefined *local_1dc;
  char *local_1d8;
  undefined4 local_1d4;
  undefined4 local_1d0;
  undefined *local_1c8;
  undefined *local_1c4;
  char *local_1c0;
  char *local_1bc;
  char *local_1b8;
  undefined4 local_1b4;
  undefined4 local_1b0 [40];
  undefined *local_110;
  undefined *local_10c;
  undefined *local_108;
  undefined4 *local_104;
  char *local_100;
  char *local_fc;
  char *local_f8;
  undefined4 local_f4;
  undefined *local_f0;
  undefined *local_ec;
  undefined *local_e8;
  undefined4 *local_e4;
  char *local_e0;
  char *local_dc;
  char *local_d8;
  undefined4 local_d4;
  undefined *local_d0;
  undefined *local_cc;
  undefined *local_c8;
  undefined4 *local_c4;
  char *local_c0;
  char *local_bc;
  undefined4 local_b8;
  undefined4 local_b0 [16];
  char *local_70 [16];
  char *local_30 [2];
  
  pcVar13 = (char *)httpd_get_parm(param_1,"mode");
  pcVar14 = (char *)httpd_get_parm(param_1,"onlywan");
  pcVar15 = (char *)httpd_get_parm(param_1,"onlywan_tcp");
  local_2b0 = 0;
  local_2ac = 0;
  local_2a8 = 0;
  local_2a4 = 0;
  local_2a0 = 0;
  local_29c = 0;
  local_298 = 0;
  local_294 = 0;
  local_290 = 0;
  local_28c = 0;
  local_288 = 0;
  local_284 = 0;
  local_280 = 0;
  local_27c = 0;
  memset(local_278,0,0x40);
  if ((pcVar13 != (char *)0x0) &&
     ((iVar16 = strcmp(pcVar13,"hi"), iVar16 == 0 || (iVar16 = strcmp(pcVar13,"ct"), iVar16 == 0))))
  {
    nvram_set("mr_mode",pcVar13);
  }
  local_1d8 = "mode";
  local_1dc = &DAT_0057fdac;
  local_1e0 = &DAT_00487798;
  local_1ec = jhl_nv_get_def("mr_mode");
  local_1f8 = local_1e0;
  local_1f4 = local_1dc;
  local_1f0 = local_1d8;
  local_1d0 = 0;
  local_1e8 = 0;
  local_1d4 = local_1ec;
  _eval(&local_1f8,0,0,0);
  if (((pcVar14 != (char *)0x0) &&
      ((iVar16 = strcmp(pcVar14,"1"), iVar16 == 0 || (iVar16 = strcmp(pcVar14,"0"), iVar16 == 0))))
     || ((pcVar15 != (char *)0x0 &&
         ((iVar16 = strcmp(pcVar15,"1"), iVar16 == 0 || (iVar16 = strcmp(pcVar15,"0"), iVar16 == 0))
         )))) {
    if (pcVar15 == (char *)0x0) {
      pcVar15 = (char *)jhl_nv_get_def("mr_onlywan_tcp");
    }
    if (pcVar14 == (char *)0x0) {
      pcVar14 = (char *)jhl_nv_get_def("mr_onlywan");
    }
    nvram_set("mr_onlywan_tcp",pcVar15);
    nvram_set("mr_onlywan",pcVar14);
    local_1c8 = &DAT_00487798;
    local_1c4 = &DAT_0057fdac;
    local_1c0 = "onlywan";
    local_1b4 = 0;
    local_1bc = pcVar14;
    local_1b8 = pcVar15;
    _eval(&local_1c8,0,0,0);
  }
  pcVar13 = (char *)httpd_get_parm(param_1,"wans_str");
  if (pcVar13 != (char *)0x0) {
    pcVar14 = local_18c8;
    strncpy(pcVar14,pcVar13,0x1400);
    pcVar15 = (char *)0x0;
    pcVar13 = pcVar14;
    while (local_18c8[0] != '\0') {
      while (local_18c8[0] == '{') {
        *pcVar13 = '\0';
        pcVar15 = pcVar13 + 1;
        local_18c8[0] = *pcVar15;
        pcVar13 = pcVar15;
        if (local_18c8[0] == '\0') goto LAB_00464830;
      }
      if (local_18c8[0] == '}') {
        *pcVar13 = '\0';
        if (pcVar15 != (char *)0x0) {
          iVar16 = J_atoi(pcVar14);
          bVar2 = iVar16 < 100;
          if (bVar2) {
            jhl_wan_route_id(iVar16,auStack_2c8);
            uVar17 = jhl_nvget("mr_parm",iVar16);
            pcVar18 = (char *)nvram_get(uVar17);
            pcVar14 = "";
            if (pcVar18 != (char *)0x0) {
              pcVar14 = pcVar18;
            }
            local_30[0] = (char *)jhl_get_wan_proto(iVar16);
            if (pcVar14 == (char *)0x0) goto LAB_00464ee8;
LAB_00464964:
            if (*pcVar14 == '\0') goto LAB_00464ee8;
            strncpy(acStack_4c8,pcVar14,0x200);
            iVar19 = split_string(acStack_4c8,0x3c,&local_238,0xd);
            if (iVar19 < 0xb) goto LAB_004649b4;
LAB_00464f30:
            if (iVar19 < 0xc) {
              local_20c = "0";
              goto LAB_00464f58;
            }
            if (iVar19 < 0xd) {
              local_20c = "0";
              goto LAB_00464f58;
            }
          }
          else {
            jhl_vpnclient_route_id(iVar16 + -100,auStack_2c8);
            uVar17 = jhl_vpnget("vpnmr_parm",iVar16 + -100);
            local_30[0] = (char *)0x0;
            pcVar18 = (char *)nvram_get(uVar17);
            pcVar14 = "";
            if (pcVar18 != (char *)0x0) {
              pcVar14 = pcVar18;
            }
            if (pcVar14 != (char *)0x0) goto LAB_00464964;
LAB_00464ee8:
            strncpy(acStack_4c8," ",0x200);
            iVar19 = split_string(acStack_4c8,0x3c,&local_238,0xd);
            if (10 < iVar19) goto LAB_00464f30;
LAB_004649b4:
            local_238 = "1";
            local_234 = "10000";
            if (bVar2) {
              local_230 = "0";
              if (1 < (int)local_30[0] - 10U) {
                local_230 = local_238;
              }
            }
            else {
              local_230 = "0";
            }
            local_21c = "1";
            local_224 = "2";
            local_228 = "5";
            local_214 = "www.baidu.com";
            local_22c = "10";
            local_210 = "";
            local_220 = local_22c;
            local_218 = local_21c;
            local_20c = local_21c;
LAB_00464f58:
            local_208 = "0";
          }
          iVar19 = split_string(pcVar15,0x2c,local_1b0,0x28);
          iVar24 = 0;
          if (0 < iVar19) {
            puVar22 = local_1b0;
            do {
              pcVar15 = (char *)*puVar22;
              cVar1 = *pcVar15;
              pcVar14 = pcVar15;
              while (pcVar18 = local_238, pcVar3 = local_230, pcVar4 = local_22c, pcVar5 = local_228
                    , pcVar6 = local_224, pcVar7 = local_220, pcVar8 = local_21c, pcVar9 = local_218
                    , pcVar10 = local_214, pcVar11 = local_210, pcVar12 = local_20c, cVar1 != '\0')
              {
                if (cVar1 == ';') {
                  pcVar23 = pcVar14 + 1;
                  *pcVar14 = '\0';
                  if ((pcVar23 != (char *)0x0) &&
                     (iVar20 = strcmp(pcVar15,"jh_en"), pcVar18 = pcVar23, pcVar3 = local_230,
                     pcVar4 = local_22c, pcVar5 = local_228, pcVar6 = local_224, pcVar7 = local_220,
                     pcVar8 = local_21c, pcVar9 = local_218, pcVar10 = local_214,
                     pcVar11 = local_210, pcVar12 = local_20c, iVar20 != 0)) {
                    iVar20 = strcmp(pcVar15,"qz");
                    if (iVar20 == 0) {
                      pcVar18 = local_238;
                      pcVar3 = local_230;
                      pcVar4 = local_22c;
                      pcVar5 = local_228;
                      pcVar6 = local_224;
                      pcVar7 = local_220;
                      pcVar8 = local_21c;
                      pcVar9 = local_218;
                      pcVar10 = local_214;
                      pcVar11 = local_210;
                      pcVar12 = local_20c;
                      if (*pcVar23 != '\0') {
                        local_234 = pcVar23;
                      }
                    }
                    else {
                      iVar20 = strcmp(pcVar15,"zc_en");
                      pcVar18 = local_238;
                      pcVar3 = pcVar23;
                      pcVar4 = local_22c;
                      pcVar5 = local_228;
                      pcVar6 = local_224;
                      pcVar7 = local_220;
                      pcVar8 = local_21c;
                      pcVar9 = local_218;
                      pcVar10 = local_214;
                      pcVar11 = local_210;
                      pcVar12 = local_20c;
                      if (((((((iVar20 != 0) &&
                              (iVar20 = strcmp(pcVar15,"tm"), pcVar18 = local_238,
                              pcVar3 = local_230, pcVar4 = pcVar23, pcVar5 = local_228,
                              pcVar6 = local_224, pcVar7 = local_220, pcVar8 = local_21c,
                              pcVar9 = local_218, pcVar10 = local_214, pcVar11 = local_210,
                              pcVar12 = local_20c, iVar20 != 0)) &&
                             (iVar20 = strcmp(pcVar15,"times"), pcVar18 = local_238,
                             pcVar3 = local_230, pcVar4 = local_22c, pcVar5 = pcVar23,
                             pcVar6 = local_224, pcVar7 = local_220, pcVar8 = local_21c,
                             pcVar9 = local_218, pcVar10 = local_214, pcVar11 = local_210,
                             pcVar12 = local_20c, iVar20 != 0)) &&
                            ((iVar20 = strcmp(pcVar15,"act"), pcVar18 = local_238,
                             pcVar3 = local_230, pcVar4 = local_22c, pcVar5 = local_228,
                             pcVar6 = pcVar23, pcVar7 = local_220, pcVar8 = local_21c,
                             pcVar9 = local_218, pcVar10 = local_214, pcVar11 = local_210,
                             pcVar12 = local_20c, iVar20 != 0 &&
                             (iVar20 = strcmp(pcVar15,"su"), pcVar18 = local_238, pcVar3 = local_230
                             , pcVar4 = local_22c, pcVar5 = local_228, pcVar6 = local_224,
                             pcVar7 = pcVar23, pcVar8 = local_21c, pcVar9 = local_218,
                             pcVar10 = local_214, pcVar11 = local_210, pcVar12 = local_20c,
                             iVar20 != 0)))) &&
                           ((iVar20 = strcmp(pcVar15,"gw_en"), pcVar18 = local_238,
                            pcVar3 = local_230, pcVar4 = local_22c, pcVar5 = local_228,
                            pcVar6 = local_224, pcVar7 = local_220, pcVar8 = pcVar23,
                            pcVar9 = local_218, pcVar10 = local_214, pcVar11 = local_210,
                            pcVar12 = local_20c, iVar20 != 0 &&
                            ((iVar20 = strcmp(pcVar15,"srv_en"), pcVar18 = local_238,
                             pcVar3 = local_230, pcVar4 = local_22c, pcVar5 = local_228,
                             pcVar6 = local_224, pcVar7 = local_220, pcVar8 = local_21c,
                             pcVar9 = pcVar23, pcVar10 = local_214, pcVar11 = local_210,
                             pcVar12 = local_20c, iVar20 != 0 &&
                             (iVar20 = strcmp(pcVar15,"srv_ip"), pcVar18 = local_238,
                             pcVar3 = local_230, pcVar4 = local_22c, pcVar5 = local_228,
                             pcVar6 = local_224, pcVar7 = local_220, pcVar8 = local_21c,
                             pcVar9 = local_218, pcVar10 = pcVar23, pcVar11 = local_210,
                             pcVar12 = local_20c, iVar20 != 0)))))) &&
                          (iVar20 = strcmp(pcVar15,"gw_ip"), pcVar18 = local_238, pcVar3 = local_230
                          , pcVar4 = local_22c, pcVar5 = local_228, pcVar6 = local_224,
                          pcVar7 = local_220, pcVar8 = local_21c, pcVar9 = local_218,
                          pcVar10 = local_214, pcVar11 = pcVar23, pcVar12 = local_20c, iVar20 != 0))
                         && ((iVar20 = strcmp(pcVar15,"qz_t"), pcVar18 = local_238,
                             pcVar3 = local_230, pcVar4 = local_22c, pcVar5 = local_228,
                             pcVar6 = local_224, pcVar7 = local_220, pcVar8 = local_21c,
                             pcVar9 = local_218, pcVar10 = local_214, pcVar11 = local_210,
                             pcVar12 = pcVar23, iVar20 != 0 &&
                             (iVar20 = strcmp(pcVar15,"host"), pcVar18 = local_238,
                             pcVar3 = local_230, pcVar4 = local_22c, pcVar5 = local_228,
                             pcVar6 = local_224, pcVar7 = local_220, pcVar8 = local_21c,
                             pcVar9 = local_218, pcVar10 = local_214, pcVar11 = local_210,
                             pcVar12 = local_20c, iVar20 == 0)))) {
                        local_208 = pcVar23;
                      }
                    }
                  }
                  break;
                }
                pcVar14 = pcVar14 + 1;
                cVar1 = *pcVar14;
              }
              local_20c = pcVar12;
              local_210 = pcVar11;
              local_214 = pcVar10;
              local_218 = pcVar9;
              local_21c = pcVar8;
              local_220 = pcVar7;
              local_224 = pcVar6;
              local_228 = pcVar5;
              local_22c = pcVar4;
              local_230 = pcVar3;
              local_238 = pcVar18;
              iVar24 = iVar24 + 1;
              puVar22 = puVar22 + 1;
            } while (iVar24 < iVar19);
          }
          sprintf((char *)&local_19b0,"%s<%s<%s<%s<%s<%s<%s<%s<%s<%s<%s<%s<%s",local_238,local_234,
                  local_230,local_22c,local_228,local_224,local_220,local_21c,local_218,local_214,
                  local_210,local_20c,local_208);
          if (bVar2) {
            uVar17 = jhl_nvget("mr_parm",iVar16);
            nvram_set(uVar17,&local_19b0);
            iVar19 = J_atoi(local_234);
            if (iVar19 != 0) goto LAB_00465094;
LAB_00464b38:
            pcVar14 = "100000";
            if (!bVar2) goto LAB_004650b4;
LAB_00464b5c:
            local_29c = 0;
            local_2a0 = 0;
            local_2a4 = 0;
            local_2a8 = 0;
            local_2ac = 0;
            local_2b0 = 0;
            sprintf((char *)&local_2b0,"%d",iVar16 + 1);
            local_298 = 0;
            local_294 = 0;
            local_290 = 0;
            local_28c = 0;
            local_288 = 0;
            local_284 = 0;
            local_280 = 0;
            local_27c = 0;
            iVar19 = strcmp(local_21c,"1");
            if (iVar19 == 0) goto LAB_00465110;
LAB_00464bb8:
            local_298 = CONCAT22(local_298._2_2_,0x30);
          }
          else {
            uVar17 = jhl_vpnget("vpnmr_parm",iVar16 + -100);
            nvram_set(uVar17,&local_19b0);
            iVar19 = J_atoi(local_234);
            if (iVar19 == 0) goto LAB_00464b38;
LAB_00465094:
            pcVar14 = local_234;
            if (bVar2) goto LAB_00464b5c;
LAB_004650b4:
            local_29c = 0;
            local_2a0 = 0;
            local_2a4 = 0;
            local_2a8 = 0;
            local_2ac = 0;
            local_2b0 = 0;
            sprintf((char *)&local_2b0,"%d",iVar16);
            local_298 = 0;
            local_294 = 0;
            local_290 = 0;
            local_28c = 0;
            local_288 = 0;
            local_284 = 0;
            local_280 = 0;
            local_27c = 0;
            iVar19 = strcmp(local_21c,"1");
            if (iVar19 != 0) goto LAB_00464bb8;
LAB_00465110:
            iVar19 = StrToIp(local_210);
            pcVar15 = local_210;
            if (iVar19 == 0) {
              if (bVar2) {
                pcVar15 = (char *)jhl_get_wangw(iVar16);
              }
              else {
                uVar17 = jhl_vpnget("vpn_peerip",iVar16);
                pcVar15 = (char *)nvram_get(uVar17);
                if (pcVar15 == (char *)0x0) {
                  pcVar15 = "0.0.0.0";
                }
              }
            }
            strncpy((char *)&local_298,pcVar15,0x20);
          }
          memset(local_278,0,0x40);
          iVar19 = strcmp(local_218,"1");
          if (iVar19 == 0) {
            snprintf((char *)local_278,0x40,"%s",local_214);
          }
          else {
            local_278[0] = 0x30;
          }
          pcVar15 = "1";
          iVar19 = jhl_get_wan_proto(iVar16);
          if (iVar19 != 10) {
            pcVar15 = "0";
          }
          local_e8 = &DAT_00587c78;
          local_e0 = local_238;
          local_dc = local_208;
          local_f0 = &DAT_00487798;
          local_ec = &DAT_0057fdac;
          local_e4 = &local_2b0;
          uVar17 = jhl_nvget("wan_proto",iVar16);
          pcVar18 = "";
          local_f8 = (char *)nvram_get(uVar17);
          local_110 = local_f0;
          local_10c = local_ec;
          local_108 = local_e8;
          local_104 = local_e4;
          if (local_f8 == (char *)0x0) {
            local_f8 = pcVar18;
          }
          local_100 = local_e0;
          local_fc = local_dc;
          local_d4 = 0;
          local_f4 = 0;
          local_d8 = local_f8;
          _eval(&local_110,0,0,0);
          local_c8 = &DAT_00584a78;
          local_d0 = &DAT_00487798;
          local_bc = local_20c;
          local_cc = &DAT_0057fdac;
          local_b8 = 0;
          local_c4 = &local_2b0;
          local_c0 = pcVar14;
          _eval(&local_d0,0,0,0);
          snprintf(acStack_18e8,0x20,"%u",local_30[0]);
          local_70[5] = local_224;
          local_70[2] = &DAT_00587c7c;
          local_70[7] = local_228;
          local_70[4] = local_230;
          local_70[6] = local_22c;
          local_70[0] = "wys";
          local_70[8] = local_220;
          local_70[10] = (char *)local_278;
          local_70[1] = &DAT_0057fdac;
          local_70[0xc] = acStack_18e8;
          local_70[3] = (char *)&local_2b0;
          local_70[9] = (char *)&local_298;
          local_70[0xb] = pcVar15;
          uVar17 = jhl_nvget("wan_ifname",iVar16);
          local_70[0xd] = (char *)nvram_get(uVar17);
          if (local_70[0xd] == (char *)0x0) {
            local_70[0xd] = pcVar18;
          }
          uVar17 = jhl_nvget("wan_gateway",iVar16);
          pcVar14 = (char *)nvram_get(uVar17);
          if (pcVar14 != (char *)0x0) {
            pcVar18 = pcVar14;
          }
          local_70[0xe] = pcVar18;
          local_70[0xf] = (char *)0x0;
          ppcVar21 = local_70;
          puVar22 = local_b0;
          do {
            pcVar14 = *ppcVar21;
            pcVar15 = ppcVar21[2];
            pcVar18 = ppcVar21[3];
            puVar22[1] = ppcVar21[1];
            ppcVar21 = ppcVar21 + 4;
            *puVar22 = pcVar14;
            puVar22[2] = pcVar15;
            puVar22[3] = pcVar18;
            puVar22 = puVar22 + 4;
          } while (ppcVar21 != local_70 + 0x10);
          _eval(local_b0,0,0,0);
        }
        pcVar15 = (char *)0x0;
        pcVar14 = pcVar13 + 1;
      }
      pcVar13 = pcVar13 + 1;
      local_18c8[0] = *pcVar13;
    }
  }
LAB_00464830:
  jhl_parm_commit();
  local_19b0 = 0x6572227b;
  local_19ac = 0x303a2274;
  local_19a4 = 0x223a2267;
  local_199c = 0;
  local_19a8 = 0x736d222c;
  local_19a0 = 0x7d226b6f;
  httpd_cgi_ret(param_1,&local_19b0,0x14,4);
  return;
}

