/* 
 * Function: qos_asp 
 * Address: 0x42fc90 
 * Callers:  
 * Callees: 0x40cca0(httpd_get_parm), 0x40f5f4(httpd_cgi_ret) 
 */

void qos_asp(undefined4 param_1)

{
  char cVar1;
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
  char *pcVar15;
  int iVar16;
  int iVar17;
  undefined4 uVar18;
  int iVar19;
  undefined4 *puVar20;
  int iVar21;
  char *pcVar22;
  undefined4 local_15d8;
  undefined4 local_15d4;
  undefined4 local_15d0;
  undefined4 local_15cc;
  undefined4 local_15c8;
  undefined1 local_15c4;
  undefined *local_1510;
  undefined *local_150c;
  char *local_1508;
  char *local_1504;
  char *local_1500;
  char *local_14fc;
  char *local_14f8;
  undefined4 local_14f4;
  char local_14f0 [5120];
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
  undefined *local_c0;
  undefined *local_bc;
  undefined4 local_b8 [16];
  undefined *local_78;
  undefined *local_74;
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
  undefined *local_38;
  undefined *local_34;
  undefined4 local_30;
  
  pcVar12 = (char *)httpd_get_parm(param_1,&DAT_00582914);
  pcVar13 = (char *)httpd_get_parm(param_1,&DAT_0057f798);
  pcVar14 = (char *)httpd_get_parm(param_1,&DAT_00582918);
  pcVar15 = (char *)httpd_get_parm(param_1,&DAT_00582920);
  if (pcVar12 != (char *)0x0) {
    jhl_parm_set(&DAT_0058287c,pcVar12);
  }
  if (pcVar13 != (char *)0x0) {
    jhl_parm_set("qosDns",pcVar13);
  }
  if (pcVar14 != (char *)0x0) {
    jhl_parm_set("qosProt",pcVar14);
  }
  if (pcVar15 != (char *)0x0) {
    jhl_parm_set("qosInip",pcVar15);
  }
  if ((pcVar12 != (char *)0x0) || (pcVar13 != (char *)0x0)) {
    if (((*pcVar12 == ' ') || (*pcVar12 == '\0')) &&
       (pcVar12 = (char *)nvram_get(&DAT_0058287c), pcVar12 == (char *)0x0)) {
      pcVar12 = "not";
    }
    if (((*pcVar13 == ' ') || (*pcVar13 == '\0')) &&
       (pcVar13 = (char *)nvram_get("qosDns"), pcVar13 == (char *)0x0)) {
      pcVar13 = "DLINK";
    }
    if ((((pcVar14 == (char *)0x0) || (*pcVar14 == ' ')) || (*pcVar14 == '\0')) &&
       (pcVar14 = (char *)nvram_get("qosProt"), pcVar14 == (char *)0x0)) {
      pcVar14 = "not";
    }
    if ((((pcVar15 == (char *)0x0) || (*pcVar15 == ' ')) || (*pcVar15 == '\0')) &&
       (pcVar15 = (char *)nvram_get("qosInip"), pcVar15 == (char *)0x0)) {
      pcVar15 = "not";
    }
    local_1510 = &DAT_00487798;
    local_150c = &DAT_00582928;
    local_1508 = "dns_ip";
    local_14f4 = 0;
    local_1504 = pcVar13;
    local_1500 = pcVar12;
    local_14fc = pcVar14;
    local_14f8 = pcVar15;
    _eval(&local_1510,0,0,0);
  }
  local_f0 = (char *)0x0;
  local_ec = (char *)0x0;
  local_e8 = (char *)0x0;
  local_e4 = (char *)0x0;
  local_e0 = (char *)0x0;
  local_dc = (char *)0x0;
  local_d8 = (char *)0x0;
  local_d4 = (char *)0x0;
  local_d0 = (char *)0x0;
  local_cc = (char *)0x0;
  local_c8 = (char *)0x0;
  local_c4 = (char *)0x0;
  local_c0 = (undefined *)0x0;
  local_bc = (undefined *)0x0;
  pcVar12 = (char *)httpd_get_parm(param_1,&DAT_0058015c);
  if (pcVar12 != (char *)0x0) {
    pcVar13 = local_14f0;
    strncpy(pcVar13,pcVar12,0x1400);
    pcVar14 = (char *)0x0;
    pcVar12 = pcVar13;
    while (local_14f0[0] != '\0') {
      while (local_14f0[0] == '{') {
        *pcVar12 = '\0';
        pcVar14 = pcVar12 + 1;
        local_14f0[0] = *pcVar14;
        pcVar12 = pcVar14;
        if (local_14f0[0] == '\0') goto LAB_0042ffac;
      }
      if (local_14f0[0] == '}') {
        *pcVar12 = '\0';
        if (pcVar14 != (char *)0x0) {
          iVar21 = 0;
          iVar16 = J_atoi(pcVar13);
          iVar17 = split_string(pcVar14,0x2c,local_b8,0xe);
          if (0 < iVar17) {
            puVar20 = local_b8;
            do {
              pcVar14 = (char *)*puVar20;
              cVar1 = *pcVar14;
              pcVar13 = pcVar14;
              while (pcVar15 = local_ec, pcVar2 = local_f0, pcVar3 = local_e8, pcVar4 = local_e4,
                    pcVar5 = local_e0, pcVar6 = local_dc, pcVar7 = local_d8, pcVar8 = local_d4,
                    pcVar9 = local_d0, pcVar10 = local_cc, pcVar11 = local_c8, cVar1 != '\0') {
                pcVar22 = pcVar13 + 1;
                if (cVar1 == ':') {
                  *pcVar13 = '\0';
                  if (((((pcVar22 != (char *)0x0) &&
                        (iVar19 = strcmp(pcVar14,"en"), pcVar15 = local_ec, pcVar2 = pcVar22,
                        pcVar3 = local_e8, pcVar4 = local_e4, pcVar5 = local_e0, pcVar6 = local_dc,
                        pcVar7 = local_d8, pcVar8 = local_d4, pcVar9 = local_d0, pcVar10 = local_cc,
                        pcVar11 = local_c8, iVar19 != 0)) &&
                       (iVar19 = strcmp(pcVar14,"type"), pcVar15 = pcVar22, pcVar2 = local_f0,
                       pcVar3 = local_e8, pcVar4 = local_e4, pcVar5 = local_e0, pcVar6 = local_dc,
                       pcVar7 = local_d8, pcVar8 = local_d4, pcVar9 = local_d0, pcVar10 = local_cc,
                       pcVar11 = local_c8, iVar19 != 0)) &&
                      ((iVar19 = strcmp(pcVar14,"up"), pcVar15 = local_ec, pcVar2 = local_f0,
                       pcVar3 = pcVar22, pcVar4 = local_e4, pcVar5 = local_e0, pcVar6 = local_dc,
                       pcVar7 = local_d8, pcVar8 = local_d4, pcVar9 = local_d0, pcVar10 = local_cc,
                       pcVar11 = local_c8, iVar19 != 0 &&
                       (iVar19 = strcmp(pcVar14,"down"), pcVar15 = local_ec, pcVar2 = local_f0,
                       pcVar3 = local_e8, pcVar4 = pcVar22, pcVar5 = local_e0, pcVar6 = local_dc,
                       pcVar7 = local_d8, pcVar8 = local_d4, pcVar9 = local_d0, pcVar10 = local_cc,
                       pcVar11 = local_c8, iVar19 != 0)))) &&
                     ((((iVar19 = strcmp(pcVar14,"up_fast"), pcVar15 = local_ec, pcVar2 = local_f0,
                        pcVar3 = local_e8, pcVar4 = local_e4, pcVar5 = pcVar22, pcVar6 = local_dc,
                        pcVar7 = local_d8, pcVar8 = local_d4, pcVar9 = local_d0, pcVar10 = local_cc,
                        pcVar11 = local_c8, iVar19 != 0 &&
                        ((iVar19 = strcmp(pcVar14,"down_fast"), pcVar15 = local_ec,
                         pcVar2 = local_f0, pcVar3 = local_e8, pcVar4 = local_e4, pcVar5 = local_e0,
                         pcVar6 = pcVar22, pcVar7 = local_d8, pcVar8 = local_d4, pcVar9 = local_d0,
                         pcVar10 = local_cc, pcVar11 = local_c8, iVar19 != 0 &&
                         (iVar19 = strcmp(pcVar14,"up_skb"), pcVar15 = local_ec, pcVar2 = local_f0,
                         pcVar3 = local_e8, pcVar4 = local_e4, pcVar5 = local_e0, pcVar6 = local_dc,
                         pcVar7 = pcVar22, pcVar8 = local_d4, pcVar9 = local_d0, pcVar10 = local_cc,
                         pcVar11 = local_c8, iVar19 != 0)))) &&
                       (iVar19 = strcmp(pcVar14,"down_skb"), pcVar15 = local_ec, pcVar2 = local_f0,
                       pcVar3 = local_e8, pcVar4 = local_e4, pcVar5 = local_e0, pcVar6 = local_dc,
                       pcVar7 = local_d8, pcVar8 = pcVar22, pcVar9 = local_d0, pcVar10 = local_cc,
                       pcVar11 = local_c8, iVar19 != 0)) &&
                      ((((iVar19 = strcmp(pcVar14,"up_ctskb"), pcVar15 = local_ec, pcVar2 = local_f0
                         , pcVar3 = local_e8, pcVar4 = local_e4, pcVar5 = local_e0,
                         pcVar6 = local_dc, pcVar7 = local_d8, pcVar8 = local_d4, pcVar9 = pcVar22,
                         pcVar10 = local_cc, pcVar11 = local_c8, iVar19 != 0 &&
                         (iVar19 = strcmp(pcVar14,"down_ctskb"), pcVar15 = local_ec,
                         pcVar2 = local_f0, pcVar3 = local_e8, pcVar4 = local_e4, pcVar5 = local_e0,
                         pcVar6 = local_dc, pcVar7 = local_d8, pcVar8 = local_d4, pcVar9 = local_d0,
                         pcVar10 = pcVar22, pcVar11 = local_c8, iVar19 != 0)) &&
                        (iVar19 = strcmp(pcVar14,"ge_tm"), pcVar15 = local_ec, pcVar2 = local_f0,
                        pcVar3 = local_e8, pcVar4 = local_e4, pcVar5 = local_e0, pcVar6 = local_dc,
                        pcVar7 = local_d8, pcVar8 = local_d4, pcVar9 = local_d0, pcVar10 = local_cc,
                        pcVar11 = pcVar22, iVar19 != 0)) &&
                       (iVar19 = strcmp(pcVar14,"tcpwin"), pcVar15 = local_ec, pcVar2 = local_f0,
                       pcVar3 = local_e8, pcVar4 = local_e4, pcVar5 = local_e0, pcVar6 = local_dc,
                       pcVar7 = local_d8, pcVar8 = local_d4, pcVar9 = local_d0, pcVar10 = local_cc,
                       pcVar11 = local_c8, iVar19 == 0)))))) {
                    local_c4 = pcVar22;
                  }
                  break;
                }
                pcVar13 = pcVar13 + 1;
                cVar1 = *pcVar13;
              }
              local_c8 = pcVar11;
              local_cc = pcVar10;
              local_d0 = pcVar9;
              local_d4 = pcVar8;
              local_d8 = pcVar7;
              local_dc = pcVar6;
              local_e0 = pcVar5;
              local_e4 = pcVar4;
              local_e8 = pcVar3;
              local_f0 = pcVar2;
              local_ec = pcVar15;
              puVar20 = puVar20 + 1;
              iVar21 = iVar21 + 1;
            } while (iVar21 < iVar17);
          }
          if (local_c4 == (char *)0x0) {
            local_c4 = "1400";
          }
          if (local_c0 == (undefined *)0x0) {
            local_c0 = &DAT_00589b5c;
          }
          if (local_bc == (undefined *)0x0) {
            local_bc = &DAT_0058286c;
          }
          sprintf((char *)&local_15d8,"%s|%s|%s|%s|%s|%s|%s|%s|%s|%s|%s|%s|%s|%s",local_f0,local_ec,
                  local_e8,local_e4,local_e0,local_dc,local_d8,local_d4,local_d0,local_cc,local_c8,
                  local_c4,local_c0,local_bc);
          if (iVar16 < 100) {
            uVar18 = jhl_nvget("qos_dk",iVar16);
            iVar21 = nvram_get(uVar18);
            if (iVar21 == 0) {
LAB_00430218:
              uVar18 = jhl_nvget("qos_dk",iVar16);
              nvram_set(uVar18,&local_15d8);
            }
            else {
              uVar18 = jhl_nvget("qos_dk",iVar16);
              pcVar13 = (char *)nvram_get(uVar18);
              iVar21 = strcmp(pcVar13,(char *)&local_15d8);
              if (iVar21 != 0) goto LAB_00430218;
            }
            pcVar13 = (char *)jhl_get_wan_name(iVar16);
LAB_00430254:
            if (pcVar13 == (char *)0x0) goto LAB_00430334;
          }
          else {
            iVar17 = iVar16 + -100;
            uVar18 = jhl_vpnget("vpnqos_dk",iVar17);
            iVar21 = nvram_get(uVar18);
            if (iVar21 == 0) {
LAB_00430420:
              uVar18 = jhl_vpnget("vpnqos_dk",iVar17);
              nvram_set(uVar18,&local_15d8);
            }
            else {
              uVar18 = jhl_vpnget("vpnqos_dk",iVar17);
              pcVar13 = (char *)nvram_get(uVar18);
              iVar21 = strcmp(pcVar13,(char *)&local_15d8);
              if (iVar21 != 0) goto LAB_00430420;
            }
            uVar18 = jhl_vpnget("vpn_link",iVar17);
            pcVar13 = (char *)nvram_get(uVar18);
            if (pcVar13 != (char *)0x0) goto LAB_00430254;
            pcVar13 = "";
          }
          if (*pcVar13 != '\0') {
            local_78 = &DAT_00487798;
            local_74 = &DAT_00582928;
            local_70 = "set";
            local_64 = local_ec;
            local_60 = local_e8;
            local_5c = local_e4;
            local_58 = local_e0;
            local_54 = local_dc;
            local_50 = local_d8;
            local_4c = local_d4;
            local_48 = local_d0;
            local_44 = local_cc;
            local_40 = local_c8;
            local_3c = local_c4;
            local_38 = local_c0;
            local_34 = local_bc;
            local_f0 = "on";
            local_30 = 0;
            local_6c = pcVar13;
            local_68 = local_f0;
            _eval(&local_78,0,0,0);
            mr_set(iVar16);
          }
        }
LAB_00430334:
        pcVar14 = (char *)0x0;
        pcVar13 = pcVar12 + 1;
      }
      pcVar12 = pcVar12 + 1;
      local_14f0[0] = *pcVar12;
    }
  }
LAB_0042ffac:
  jhl_parm_commit();
  local_15d8 = 0x6572227b;
  local_15d4 = 0x303a2274;
  local_15cc = 0x223a2267;
  local_15c4 = 0;
  local_15d0 = 0x736d222c;
  local_15c8 = 0x7d226b6f;
  httpd_cgi_ret(param_1,&local_15d8,0x14,4);
  return;
}

