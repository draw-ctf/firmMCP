/* 
 * Function: wan_webset 
 * Address: 0x41c430 
 * Callers: 0x41e374(base_network1_asp), 0x42abdc(FUN_0042abdc), 0x4835f8(shut_set_asp) 
 * Callees: 0x40cca0(httpd_get_parm), 0x41be94(stop_wan_reconn_parm), 0x4318f0(qos_parm_apply), 0x46a858(user_opt_log_add) 
 */

int wan_webset(undefined4 param_1)

{
  char cVar1;
  char *pcVar2;
  char *pcVar3;
  char *pcVar4;
  undefined4 uVar5;
  int iVar6;
  undefined4 uVar7;
  undefined4 uVar8;
  int iVar9;
  size_t sVar10;
  int iVar11;
  char *pcVar12;
  char *pcVar13;
  undefined4 *puVar14;
  int iVar15;
  char *__s2;
  int iVar16;
  int aiStack_cb58 [4];
  char local_cb40 [51200];
  char acStack_340 [512];
  undefined4 local_140 [40];
  undefined1 auStack_a0 [32];
  undefined *local_80;
  char *local_7c;
  char *local_78;
  char *local_74;
  undefined2 *local_70;
  char *local_6c;
  undefined2 *local_68;
  undefined4 local_64;
  int local_60;
  char *local_5c;
  int local_58;
  int local_54;
  char *local_50;
  char *local_4c;
  int local_48;
  char *local_44;
  int local_40;
  int local_3c;
  char *local_38;
  int local_34;
  int local_30;
  char *local_2c;
  
  pcVar4 = (char *)httpd_get_parm(param_1,"wans_str");
  local_5c = (char *)httpd_get_parm(param_1,"isbase64");
  iVar16 = 0;
  if (pcVar4 != (char *)0x0) {
    DAT_005d8680 = 0;
    strncpy(local_cb40,pcVar4,0xc800);
    pcVar4 = local_cb40;
    local_58 = 1;
    pcVar12 = (char *)0x0;
    pcVar13 = pcVar4;
    if (local_cb40[0] != '\0') {
      do {
        while (local_cb40[0] == '{') {
          *pcVar13 = '\0';
          pcVar12 = pcVar13 + 1;
          local_cb40[0] = *pcVar12;
          pcVar13 = pcVar12;
          if (local_cb40[0] == '\0') goto LAB_0041c55c;
        }
        if (local_cb40[0] == '}') {
          *pcVar13 = '\0';
          if (pcVar12 != (char *)0x0) {
            local_60 = 0;
            uVar5 = J_atoi(pcVar4);
            iVar6 = split_string(pcVar12,0x2c,local_140,0x28);
            local_54 = 0;
            local_50 = (char *)0x0;
            local_4c = (char *)0x0;
            local_48 = 0;
            local_44 = (char *)0x0;
            local_40 = 0;
            local_3c = 0;
            local_38 = (char *)0x0;
            local_34 = 0;
            local_30 = 0;
            local_2c = (char *)0x0;
            iVar15 = 0;
            if (0 < iVar6) {
              puVar14 = local_140;
              do {
                pcVar12 = (char *)*puVar14;
                cVar1 = *pcVar12;
                pcVar4 = pcVar12;
                while (cVar1 != '\0') {
                  __s2 = pcVar4 + 1;
                  if (cVar1 == ';') {
                    *pcVar4 = '\0';
                    if (__s2 == (char *)0x0) break;
                    iVar9 = strcmp(pcVar12,"qos_dk");
                    iVar11 = 0xcb18;
                    if (iVar9 != 0) {
                      iVar9 = strcmp(pcVar12,"wan_time");
                      iVar11 = 52000;
                      if (iVar9 != 0) {
                        iVar9 = strcmp(pcVar12,"wan_check");
                        iVar11 = 0xcb24;
                        if (iVar9 != 0) {
                          iVar9 = strcmp(pcVar12,"mr_jh_en");
                          iVar11 = 0xcb28;
                          if (iVar9 != 0) {
                            iVar9 = strcmp(pcVar12,"port_speed");
                            if (iVar9 == 0) {
                              local_2c = __s2;
                              break;
                            }
                            uVar7 = jhl_nvget(pcVar12,uVar5);
                            pcVar4 = (char *)nvram_get(uVar7);
                            if ((pcVar4 != (char *)0x0) && (iVar9 = strcmp(pcVar4,__s2), iVar9 == 0)
                               ) break;
                            iVar9 = strcmp(pcVar12,"wan_dns");
                            iVar11 = 0xcb04;
                            if (iVar9 == 0) {
LAB_0041ce9c:
                              *(char **)((int)aiStack_cb58 + iVar11) = __s2;
                              pcVar4 = local_50;
                              pcVar2 = local_4c;
                              pcVar3 = local_44;
                            }
                            else {
                              iVar9 = strcmp(pcVar12,"ppp_passwd");
                              if (iVar9 == 0) {
                                pcVar4 = __s2;
                                if ((local_5c != (char *)0x0) &&
                                   (iVar9 = strcmp(local_5c,"1"), iVar9 == 0)) {
                                  memset(acStack_340,0,0x200);
                                  sVar10 = strlen(__s2);
                                  pcVar4 = acStack_340;
                                  base64_decode(__s2,pcVar4,sVar10);
                                }
                                local_60 = 1;
                                __s2 = pcVar4;
                                pcVar4 = local_50;
                                pcVar2 = local_4c;
                                pcVar3 = local_44;
                              }
                              else {
                                iVar9 = strcmp(pcVar12,"dns_v");
                                pcVar4 = __s2;
                                pcVar2 = local_4c;
                                pcVar3 = local_44;
                                if (((iVar9 != 0) &&
                                    (iVar9 = strcmp(pcVar12,"jb_en"), pcVar4 = local_50,
                                    pcVar2 = __s2, pcVar3 = local_44, iVar9 != 0)) &&
                                   (iVar9 = strcmp(pcVar12,"wk_mode"), pcVar4 = local_50,
                                   pcVar2 = local_4c, pcVar3 = __s2, iVar9 != 0)) {
                                  iVar9 = strcmp(pcVar12,"wan_isp");
                                  if (iVar9 == 0) {
                                    iVar11 = 0xcb1c;
                                    goto LAB_0041ce9c;
                                  }
                                  iVar9 = strcmp(pcVar12,"qos_bh_att");
                                  pcVar4 = local_50;
                                  pcVar2 = local_4c;
                                  pcVar3 = local_44;
                                  if (iVar9 != 0) {
                                    local_60 = 1;
                                  }
                                }
                              }
                            }
                            local_44 = pcVar3;
                            local_4c = pcVar2;
                            local_50 = pcVar4;
                            iVar9 = strcmp(pcVar12,"wan_proto");
                            if (iVar9 != 0) {
                              iVar9 = strcmp(pcVar12,"qos_dk");
                              if (iVar9 != 0) {
                                uVar7 = jhl_nvget(pcVar12,uVar5);
                                nvram_set(uVar7,__s2);
                              }
                              break;
                            }
                            iVar11 = 0xcb10;
                          }
                        }
                      }
                    }
                    *(char **)((int)aiStack_cb58 + iVar11) = __s2;
                    break;
                  }
                  pcVar4 = pcVar4 + 1;
                  cVar1 = *pcVar4;
                }
                puVar14 = puVar14 + 1;
                iVar15 = iVar15 + 1;
              } while (iVar15 < iVar6);
              if (local_38 != (char *)0x0) {
                cVar1 = *local_38;
                pcVar4 = local_38;
                while (cVar1 != '\0') {
                  pcVar12 = strchr(pcVar4,0x7c);
                  pcVar4 = pcVar4 + 1;
                  if (pcVar12 != (char *)0x0) {
                    *pcVar12 = ',';
                  }
                  cVar1 = *pcVar4;
                }
                uVar7 = jhl_nvget("wan_time",uVar5);
                pcVar4 = (char *)nvram_get(uVar7);
                if ((pcVar4 == (char *)0x0) || (iVar15 = strcmp(pcVar4,local_38), iVar15 != 0)) {
                  uVar7 = jhl_nvget("wan_time",uVar5);
                  iVar16 = 1;
                  nvram_set(uVar7,local_38);
                  restart_wan_auto_conn(uVar5);
                }
              }
              if (local_34 != 0) {
                iVar16 = 1;
                uVar7 = jhl_nvget("wan_check",uVar5);
                nvram_set(uVar7,local_34);
                restart_wan_auto_conn(uVar5);
              }
              if (local_40 != 0) {
                qos_parm_apply(uVar5,local_40,1);
                iVar16 = 1;
              }
              if (local_30 != 0) {
                iVar16 = 1;
                mr_set_by_jh_en(uVar5);
              }
              if (local_2c != (char *)0x0) {
                iVar16 = 1;
                uVar7 = J_atoi(local_2c);
                set_port_mode(uVar5,1,uVar7);
              }
              if (local_3c != 0) {
                iVar16 = 1;
              }
              if ((local_54 != 0) || (local_50 != (char *)0x0)) {
                iVar16 = 1;
                jhl_mr_set_dns(uVar5);
                jhl_ctreate_dmresolv();
              }
              if (((local_44 != (char *)0x0) || (local_4c != (char *)0x0)) || (local_3c != 0)) {
                local_80 = &DAT_00487798;
                local_7c = "devmg";
                local_78 = "set";
                uVar7 = jhl_nvget("wan_name",uVar5);
                local_74 = (char *)nvram_get(uVar7);
                if (local_74 == (char *)0x0) {
                  local_74 = "";
                }
                uVar7 = jhl_nvget("jb_en",uVar5);
                local_70 = (undefined2 *)nvram_get(uVar7);
                if (local_70 == (undefined2 *)0x0) {
                  local_70 = &DAT_00584bf0;
                }
                uVar7 = jhl_nvget("wk_mode",uVar5);
                local_6c = (char *)nvram_get(uVar7);
                if (local_6c == (char *)0x0) {
                  local_6c = "gateway";
                }
                uVar7 = jhl_nvget("wan_isp",uVar5);
                local_68 = (undefined2 *)nvram_get(uVar7);
                if (local_68 == (undefined2 *)0x0) {
                  local_68 = &DAT_00584bf0;
                }
                local_64 = 0;
                memcpy(auStack_a0,&local_80,0x20);
                _eval(auStack_a0,0,0,0);
                if (local_44 != (char *)0x0) {
                  jhl_start_firewall();
                }
                iVar16 = 1;
              }
              if (local_60 != 0) {
                if (local_58 != 0) {
                  local_58 = 0;
                  stop_wan_reconn_parm();
                }
                DAT_005d8680 = DAT_005d8680 + 1;
                uVar7 = jhl_nvget("wan_reconn_flag",uVar5);
                nvram_set(uVar7,"1");
                uVar7 = jhl_nvget("wan_redial_stop",uVar5);
                nvram_set(uVar7,"1");
                if (local_48 != 0) {
                  uVar7 = jhl_nvget("wan_proto",uVar5);
                  uVar7 = nvram_get(uVar7);
                  uVar8 = jhl_nvget("wan_old_proto",uVar5);
                  nvram_set(uVar8,uVar7);
                  uVar7 = jhl_nvget("wan_proto",uVar5);
                  nvram_set(uVar7,local_48);
                  uVar5 = jhl_nvget("wan_new_proto",uVar5);
                  nvram_set(uVar5,local_48);
                }
                iVar16 = 1;
              }
            }
          }
          pcVar12 = (char *)0x0;
          pcVar4 = pcVar13 + 1;
        }
        local_cb40[0] = pcVar13[1];
        pcVar13 = pcVar13 + 1;
      } while (local_cb40[0] != '\0');
LAB_0041c55c:
      if (iVar16 != 0) {
        user_opt_log_add(param_1,&DAT_0057fd54);
      }
    }
  }
  return iVar16;
}

