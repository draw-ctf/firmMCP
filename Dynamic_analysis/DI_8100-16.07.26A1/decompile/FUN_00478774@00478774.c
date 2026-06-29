/* 
 * Function: FUN_00478774 
 * Address: 0x478774 
 * Callers:  
 * Callees: 0x40cca0(httpd_get_parm), 0x40f5f4(httpd_cgi_ret), 0x42b73c(jhl_gl_reboot_timer), 0x478424(WPSRestart) 
 */

void FUN_00478774(undefined4 param_1)

{
  undefined2 uVar1;
  char *pcVar2;
  undefined *puVar3;
  undefined *puVar4;
  int iVar5;
  char *__s1;
  char *pcVar6;
  int iVar7;
  int iVar8;
  uint uVar9;
  int iVar10;
  int iVar11;
  int iVar12;
  int iVar13;
  int iVar14;
  undefined4 uVar15;
  undefined4 local_178;
  undefined4 local_174;
  undefined4 local_170;
  uint local_16c;
  undefined4 local_168;
  undefined1 local_164;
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
  undefined4 local_cc;
  undefined4 local_c8;
  undefined4 local_c4;
  undefined4 local_c0;
  undefined4 local_bc;
  char local_b8 [16];
  char *local_a8;
  char *local_a4;
  char *local_a0;
  char *local_9c;
  char *local_98;
  char *local_94;
  char *local_90;
  char *local_8c;
  char *local_88;
  char *local_84;
  char *local_80;
  char *local_7c;
  char *local_78;
  char *local_74;
  int local_70;
  char *local_6c;
  char *local_68;
  int local_64;
  int local_60;
  int local_5c;
  int local_58;
  int local_54;
  int local_50;
  int local_4c;
  int local_48;
  int local_44;
  int local_40;
  int local_3c;
  int local_38;
  int local_34;
  int local_30;
  int local_2c;
  
  memset(&local_178,0,0x80);
  local_a8 = (char *)httpd_get_parm(param_1,"SSID1");
  local_a4 = (char *)httpd_get_parm(param_1,"SSID2");
  local_a0 = (char *)httpd_get_parm(param_1,"SSID3");
  local_9c = (char *)httpd_get_parm(param_1,"SSID4");
  local_98 = (char *)httpd_get_parm(param_1,"SSID5");
  local_94 = (char *)httpd_get_parm(param_1,"SSID6");
  local_90 = (char *)httpd_get_parm(param_1,"SSID7");
  local_8c = (char *)httpd_get_parm(param_1,&DAT_00589b58);
  local_88 = (char *)httpd_get_parm(param_1,"HideSSID");
  local_84 = (char *)httpd_get_parm(param_1,"NoForwarding");
  local_80 = (char *)httpd_get_parm(param_1,"NoForwardingBTNBSSID");
  pcVar2 = (char *)httpd_get_parm(param_1,"wlmode_en");
  local_7c = (char *)httpd_get_parm(param_1,"HT_BSSCoexistence");
  puVar3 = (undefined *)httpd_get_parm(param_1,"WirelessMode");
  local_78 = (char *)httpd_get_parm(param_1,"Channel");
  puVar4 = (undefined *)httpd_get_parm(param_1,"TxPower");
  local_74 = (char *)httpd_get_parm(param_1,"HT_BW");
  local_70 = httpd_get_parm(param_1,"HT_EXTCHA");
  local_6c = (char *)httpd_get_parm(param_1,"rssi_down");
  local_68 = (char *)httpd_get_parm(param_1,"rssi_interval");
  iVar5 = httpd_get_parm(param_1,"wifi_mode");
  __s1 = (char *)httpd_get_parm(param_1,&DAT_0057e6f4);
  pcVar6 = (char *)httpd_get_parm(param_1,"user_max");
  iVar7 = httpd_get_parm(param_1,"shortgi");
  iVar8 = httpd_get_parm(param_1,"rts");
  local_f8 = 0;
  local_f4 = 0;
  local_f0 = 0;
  local_ec = 0;
  local_e8 = 0;
  local_e4 = 0;
  local_e0 = 0;
  local_dc = 0;
  local_d8 = 0;
  local_d4 = 0;
  local_d0 = 0;
  local_cc = 0;
  local_c8 = 0;
  local_c4 = 0;
  local_c0 = 0;
  local_bc = 0;
  if (iVar8 == 0) {
    if (iVar7 == 0) {
      if ((__s1 == (char *)0x0) || (iVar8 = strcmp(__s1,"qos"), iVar8 != 0)) {
        if (pcVar2 != (char *)0x0) {
          pcVar6 = (char *)nvram_get("wlmode_en");
          iVar8 = strcmp(pcVar2,"1");
          if (iVar8 != 0) {
            pcVar2 = "0";
          }
          iVar8 = strcmp(pcVar2,pcVar6);
          if (iVar8 == 0) {
            uVar15 = 2;
            local_178 = CONCAT13(local_178._3_1_,0x7d7b);
          }
          else {
            nvram_set("wlmode_en",pcVar2);
            jhl_parm_commit_real();
            jhl_gl_reboot_timer(2000);
            uVar15 = 0xc;
            local_178 = 0x6572227b;
            local_174 = 0x746f6f62;
            local_170 = 0x7d313a22;
            local_16c = local_16c & 0xffffff00;
          }
          httpd_cgi_ret(param_1,&local_178,uVar15,4);
          return;
        }
        pcVar2 = (char *)nvram_get("wlmode_en");
        iVar8 = strcmp(pcVar2,"1");
        if (iVar8 == 0) {
          nvram_set("RadioOff",&DAT_00584bf0);
          if (puVar3 == (undefined *)0x0) {
            puVar3 = &DAT_0058a114;
          }
          nvram_set("WirelessMode",puVar3);
          if (iVar5 != 0) {
            nvram_set("wys_wifi_mode",iVar5);
          }
          if (pcVar6 != (char *)0x0) {
            uVar9 = J_atoi(pcVar6);
            if (uVar9 < 0x21) {
              iVar8 = J_atoi(pcVar6);
              if (iVar8 == 0) {
                pcVar6 = "1";
              }
            }
            else {
              pcVar6 = "32";
            }
            nvram_set("ap_client_maxnum",pcVar6);
          }
          if (local_6c != (char *)0x0) {
            iVar8 = atoi(local_6c);
            local_b8[0] = '\0';
            local_b8[1] = '\0';
            local_b8[2] = '\0';
            local_b8[3] = '\0';
            local_b8[4] = '\0';
            local_b8[5] = '\0';
            local_b8[6] = '\0';
            local_b8[7] = '\0';
            local_b8[8] = '\0';
            local_b8[9] = '\0';
            local_b8[10] = '\0';
            local_b8[0xb] = '\0';
            local_b8[0xc] = '\0';
            local_b8[0xd] = '\0';
            local_b8[0xe] = '\0';
            local_b8[0xf] = '\0';
            if (((char)iVar8 != -0x80) && ((char)iVar8 < '\x01')) {
              sprintf(local_b8,"%d");
              nvram_set("ap_rssi_down",local_b8);
            }
          }
          if (local_68 != (char *)0x0) {
            iVar8 = atoi(local_68);
            local_b8[0] = '\0';
            local_b8[1] = '\0';
            local_b8[2] = '\0';
            local_b8[3] = '\0';
            local_b8[4] = '\0';
            local_b8[5] = '\0';
            local_b8[6] = '\0';
            local_b8[7] = '\0';
            local_b8[8] = '\0';
            local_b8[9] = '\0';
            local_b8[10] = '\0';
            local_b8[0xb] = '\0';
            local_b8[0xc] = '\0';
            local_b8[0xd] = '\0';
            local_b8[0xe] = '\0';
            local_b8[0xf] = '\0';
            if (iVar8 - 3U < 0x1c) {
              sprintf(local_b8,"%d",iVar8);
              nvram_set("ap_rssi_interval",local_b8);
            }
          }
          if ((puVar4 == (undefined *)0x0) || (iVar8 = J_atoi(puVar4), 99 < iVar8 - 1U)) {
            puVar4 = &DAT_0057e06c;
          }
          nvram_set("TxPower",puVar4);
          pcVar6 = "1";
          if (local_74 != (char *)0x0) {
            uVar9 = J_atoi(local_74);
            pcVar6 = local_74;
            if (1 < uVar9) {
              pcVar6 = "1";
            }
          }
          local_74 = pcVar6;
          nvram_set("HT_BW",pcVar6);
          pcVar6 = "1";
          if (local_7c != (char *)0x0) {
            uVar9 = J_atoi(local_7c);
            pcVar6 = local_7c;
            if (1 < uVar9) {
              pcVar6 = "1";
            }
          }
          local_7c = pcVar6;
          nvram_set("HT_BSSCoexistence",pcVar6);
          if (local_78 != (char *)0x0) {
            nvram_set("Channel",local_78);
            iVar8 = strncmp(local_78,"0",2);
            if (iVar8 == 0) {
              pcVar6 = "1";
            }
            else {
              pcVar6 = "0";
            }
            nvram_set("AutoChannelSelect",pcVar6);
          }
          if (local_70 != 0) {
            nvram_set("HT_EXTCHA",local_70);
          }
          if (local_84 == (char *)0x0) {
            local_84 = "0";
          }
          if (local_88 == (char *)0x0) {
            local_88 = "0";
          }
          iVar8 = 0;
          if ((local_a8 == (char *)0x0) || (*local_a8 == '\0')) {
            nvram_set("SSID1","");
          }
          else {
            nvram_set("SSID1",local_a8);
            pcVar6 = strchr(local_88,0x31);
            if (pcVar6 == (char *)0x0) {
              uVar1 = 0x30;
            }
            else {
              uVar1 = 0x31;
            }
            local_f8 = CONCAT22(local_f8._2_2_,uVar1);
            pcVar6 = strchr(local_84,0x31);
            if (pcVar6 == (char *)0x0) {
              iVar8 = 1;
              local_d8 = CONCAT22(local_d8._2_2_,0x30);
            }
            else {
              iVar8 = 1;
              local_d8 = CONCAT22(local_d8._2_2_,0x31);
            }
          }
          if ((local_a4 == (char *)0x0) || (*local_a4 == '\0')) {
            nvram_set("SSID2","");
          }
          else {
            nvram_set("SSID2",local_a4);
            pcVar6 = strchr(local_88,0x32);
            if (pcVar6 == (char *)0x0) {
              puVar3 = &DAT_0058a118;
            }
            else {
              puVar3 = &DAT_0058a110;
            }
            sprintf((char *)&local_f8,"%s%s",&local_f8,puVar3);
            pcVar6 = strchr(local_84,0x32);
            if (pcVar6 == (char *)0x0) {
              puVar3 = &DAT_0058a118;
            }
            else {
              puVar3 = &DAT_0058a110;
            }
            sprintf((char *)&local_d8,"%s%s",&local_d8,puVar3);
            iVar8 = iVar8 + 1;
          }
          if ((local_a0 == (char *)0x0) || (*local_a0 == '\0')) {
            nvram_set("SSID3","");
          }
          else {
            nvram_set("SSID3",local_a0);
            pcVar6 = strchr(local_88,0x33);
            if (pcVar6 == (char *)0x0) {
              puVar3 = &DAT_0058a118;
            }
            else {
              puVar3 = &DAT_0058a110;
            }
            sprintf((char *)&local_f8,"%s%s",&local_f8,puVar3);
            pcVar6 = strchr(local_84,0x33);
            if (pcVar6 == (char *)0x0) {
              puVar3 = &DAT_0058a118;
            }
            else {
              puVar3 = &DAT_0058a110;
            }
            sprintf((char *)&local_d8,"%s%s",&local_d8,puVar3);
            iVar8 = iVar8 + 1;
          }
          if ((local_9c == (char *)0x0) || (*local_9c == '\0')) {
            nvram_set("SSID4","");
          }
          else {
            nvram_set("SSID4",local_9c);
            pcVar6 = strchr(local_88,0x34);
            if (pcVar6 == (char *)0x0) {
              puVar3 = &DAT_0058a118;
            }
            else {
              puVar3 = &DAT_0058a110;
            }
            sprintf((char *)&local_f8,"%s%s",&local_f8,puVar3);
            pcVar6 = strchr(local_84,0x34);
            if (pcVar6 == (char *)0x0) {
              puVar3 = &DAT_0058a118;
            }
            else {
              puVar3 = &DAT_0058a110;
            }
            sprintf((char *)&local_d8,"%s%s",&local_d8,puVar3);
            iVar8 = iVar8 + 1;
          }
          if ((local_98 == (char *)0x0) || (*local_98 == '\0')) {
            nvram_set("SSID5","");
          }
          else {
            nvram_set("SSID5",local_98);
            pcVar6 = strchr(local_88,0x35);
            if (pcVar6 == (char *)0x0) {
              puVar3 = &DAT_0058a118;
            }
            else {
              puVar3 = &DAT_0058a110;
            }
            sprintf((char *)&local_f8,"%s%s",&local_f8,puVar3);
            pcVar6 = strchr(local_84,0x35);
            if (pcVar6 == (char *)0x0) {
              puVar3 = &DAT_0058a118;
            }
            else {
              puVar3 = &DAT_0058a110;
            }
            sprintf((char *)&local_d8,"%s%s",&local_d8,puVar3);
            iVar8 = iVar8 + 1;
          }
          if ((local_94 == (char *)0x0) || (*local_94 == '\0')) {
            nvram_set("SSID6","");
          }
          else {
            nvram_set("SSID6",local_94);
            pcVar6 = strchr(local_88,0x36);
            if (pcVar6 == (char *)0x0) {
              puVar3 = &DAT_0058a118;
            }
            else {
              puVar3 = &DAT_0058a110;
            }
            sprintf((char *)&local_f8,"%s%s",&local_f8,puVar3);
            pcVar6 = strchr(local_84,0x36);
            if (pcVar6 == (char *)0x0) {
              puVar3 = &DAT_0058a118;
            }
            else {
              puVar3 = &DAT_0058a110;
            }
            sprintf((char *)&local_d8,"%s%s",&local_d8,puVar3);
            iVar8 = iVar8 + 1;
          }
          if ((local_90 == (char *)0x0) || (*local_90 == '\0')) {
            nvram_set("SSID7","");
          }
          else {
            nvram_set("SSID7",local_90);
            pcVar6 = strchr(local_88,0x37);
            if (pcVar6 == (char *)0x0) {
              puVar3 = &DAT_0058a118;
            }
            else {
              puVar3 = &DAT_0058a110;
            }
            sprintf((char *)&local_f8,"%s%s",&local_f8,puVar3);
            pcVar6 = strchr(local_84,0x37);
            if (pcVar6 == (char *)0x0) {
              puVar3 = &DAT_0058a118;
            }
            else {
              puVar3 = &DAT_0058a110;
            }
            sprintf((char *)&local_d8,"%s%s",&local_d8,puVar3);
            iVar8 = iVar8 + 1;
          }
          if ((local_8c == (char *)0x0) || (*local_8c == '\0')) {
            nvram_set(&DAT_00589b58,"");
          }
          else {
            nvram_set(&DAT_00589b58,local_8c);
            pcVar6 = strchr(local_88,0x38);
            if (pcVar6 == (char *)0x0) {
              puVar3 = &DAT_0058a118;
            }
            else {
              puVar3 = &DAT_0058a110;
            }
            sprintf((char *)&local_f8,"%s%s",&local_f8,puVar3);
            pcVar6 = strchr(local_84,0x38);
            if (pcVar6 == (char *)0x0) {
              puVar3 = &DAT_0058a118;
            }
            else {
              puVar3 = &DAT_0058a110;
            }
            sprintf((char *)&local_d8,"%s%s",&local_d8,puVar3);
            iVar8 = iVar8 + 1;
          }
          uVar15 = nvram_get_int("BssidNum");
          sprintf((char *)&local_178,"%d",iVar8);
          nvram_set("BssidNum",&local_178);
          nvram_set("HideSSID",&local_f8);
          nvram_set("NoForwarding",&local_d8);
          if ((local_80 == (char *)0x0) || (iVar5 = strcmp(local_80,"1"), iVar5 != 0)) {
            local_80 = "0";
          }
          nvram_set("NoForwardingBTNBSSID",local_80);
          revise_mbss_value(uVar15,iVar8);
          stop_wlan();
          jhl_parm_commit();
          sleep(5);
          start_wlan();
          WPSRestart();
        }
      }
      else {
        local_64 = httpd_get_parm(param_1,&DAT_0058a100);
        local_60 = httpd_get_parm(param_1,&DAT_0058a108);
        local_5c = httpd_get_parm(param_1,"BeaconPeriod");
        local_58 = httpd_get_parm(param_1,"RTSThreshold");
        local_54 = httpd_get_parm(param_1,"FragThreshold");
        local_50 = httpd_get_parm(param_1,"DtimPeriod");
        local_4c = httpd_get_parm(param_1,"PktAggregate");
        local_48 = httpd_get_parm(param_1,"TxBurst");
        local_44 = httpd_get_parm(param_1,"ShortSlot");
        local_40 = httpd_get_parm(param_1,"TxPreamble");
        iVar8 = httpd_get_parm(param_1,"BGProtection");
        iVar5 = httpd_get_parm(param_1,"HT_OpMode");
        iVar7 = httpd_get_parm(param_1,"HT_GI");
        iVar10 = httpd_get_parm(param_1,"HT_MCS");
        iVar11 = httpd_get_parm(param_1,"HT_RDG");
        iVar12 = httpd_get_parm(param_1,"HT_STBC");
        iVar13 = httpd_get_parm(param_1,"HT_AMSDU");
        iVar14 = httpd_get_parm(param_1,"HT_AutoBA");
        local_3c = httpd_get_parm(param_1,"HT_BADecline");
        local_38 = httpd_get_parm(param_1,"HT_DisallowTKIP");
        local_34 = httpd_get_parm(param_1,"HT_TxStream");
        local_30 = httpd_get_parm(param_1,"HT_RxStream");
        local_2c = httpd_get_parm(param_1,"HT_PROTECT");
        if (local_64 != 0) {
          nvram_set("wys_wifi_qos_s",local_64);
        }
        if (local_60 != 0) {
          nvram_set("wys_wifi_qos_r",local_60);
        }
        if (local_5c != 0) {
          nvram_set("BeaconPeriod",local_5c);
        }
        if (local_58 != 0) {
          nvram_set("RTSThreshold",local_58);
        }
        if (local_54 != 0) {
          nvram_set("FragThreshold",local_54);
        }
        if (local_50 != 0) {
          nvram_set("DtimPeriod",local_50);
        }
        if (local_4c != 0) {
          nvram_set("PktAggregate",local_4c);
        }
        if (local_48 != 0) {
          nvram_set("TxBurst",local_48);
        }
        if (local_44 != 0) {
          nvram_set("ShortSlot",local_44);
        }
        if (local_40 != 0) {
          nvram_set("TxPreamble",local_40);
        }
        if (iVar8 != 0) {
          nvram_set("BGProtection",iVar8);
        }
        if (iVar5 != 0) {
          nvram_set("HT_OpMode",iVar5);
        }
        if (iVar7 != 0) {
          nvram_set("HT_GI",iVar7);
        }
        if (iVar10 != 0) {
          nvram_set("HT_MCS",iVar10);
        }
        if (iVar11 != 0) {
          nvram_set("HT_RDG",iVar11);
        }
        if (iVar12 != 0) {
          nvram_set("HT_STBC",iVar12);
        }
        if (iVar13 != 0) {
          nvram_set("HT_AMSDU",iVar13);
        }
        if (iVar14 != 0) {
          nvram_set("HT_AutoBA",iVar14);
        }
        if (local_3c != 0) {
          nvram_set("HT_BADecline",local_3c);
        }
        if (local_38 != 0) {
          nvram_set("HT_DisallowTKIP",local_38);
        }
        if (local_34 != 0) {
          nvram_set("HT_TxStream",local_34);
        }
        if (local_30 != 0) {
          nvram_set("HT_RxStream",local_30);
        }
        if (local_2c != 0) {
          nvram_set("HT_PROTECT",local_2c);
        }
        jhl_parm_commit();
        stop_wlan();
        sleep(5);
        start_wlan();
      }
      goto LAB_00478bcc;
    }
    pcVar6 = "wifi_shortgi";
    iVar8 = iVar7;
  }
  else {
    pcVar6 = "wifi_rts_en";
  }
  nvram_set(pcVar6,iVar8);
  jhl_parm_commit();
LAB_00478bcc:
  local_178 = 0x6572227b;
  local_174 = 0x303a2274;
  local_16c = 0x223a2267;
  local_164 = 0;
  local_170 = 0x736d222c;
  local_168 = 0x7d226b6f;
  httpd_cgi_ret(param_1,&local_178,0x14,4);
  return;
}

