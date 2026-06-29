/* 
 * Function: restore_usb_cgi 
 * Address: 0x440f58 
 * Callers:  
 * Callees: 0x40cca0(httpd_get_parm), 0x40f5f4(httpd_cgi_ret), 0x413330(mem_malloc), 0x4135d0(mem_free), 0x42bfd0(prepare_upgrade), 0x43e9fc(arp_st_get), 0x4476f8(timeconvert) 
 */

void restore_usb_cgi(undefined4 param_1)

{
  bool bVar1;
  uint *puVar2;
  char *pcVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  char cVar7;
  char cVar8;
  uint uVar9;
  char *pcVar10;
  char *pcVar11;
  uint *puVar12;
  uint *puVar13;
  undefined4 uVar14;
  undefined4 *puVar15;
  char *pcVar16;
  char *pcVar17;
  uint uVar18;
  uint uVar19;
  char *pcVar20;
  int iVar21;
  int iVar22;
  uint *puVar23;
  char *pcVar24;
  char *pcVar25;
  char *pcVar26;
  uint local_4c40 [5];
  uint local_4c2c;
  undefined4 local_4c28;
  ushort local_4c24;
  char local_4bc0 [4];
  char local_4bbc [4];
  char local_4bb8 [4];
  char local_4bb4 [4];
  char local_4bb0 [2];
  char local_4bae;
  char cStack_4b80;
  char acStack_4b7f [63];
  undefined *local_4b40;
  undefined *local_4b3c;
  char *local_4b38;
  undefined4 local_4b34;
  char acStack_4b30 [5120];
  uint local_3730 [512];
  undefined4 local_2f30 [127];
  char local_2d31 [10241];
  char local_530 [1024];
  undefined4 local_130 [30];
  undefined4 local_b8;
  undefined4 local_b4;
  undefined1 auStack_b0 [48];
  int local_80;
  int local_7c;
  char *local_78;
  char *local_74;
  char *local_70;
  char *local_6c;
  char *local_68;
  char *local_64;
  char *local_60;
  char *local_5c;
  undefined4 local_58;
  uint local_54;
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
  
  pcVar3 = (char *)httpd_get_parm(param_1,"id");
  iVar4 = check_usb_state();
  if (iVar4 == 0) {
    uVar14 = 0x1c;
    local_4c40[0] = 0x7465727b;
    local_4c40[1] = 0x6d2c313a;
    local_4c40[2] = 0x273a6773;
    local_4c40[3] = 0xc9425355;
    local_4c40[4] = 0xceb8b1e8;
    local_4c2c = 0xbdacc1b4;
    local_4c28 = 0x7d2721d3;
    local_4c24 = local_4c24 & 0xff00;
    goto LAB_0044100c;
  }
  prepare_upgrade();
  iVar4 = strcmp(pcVar3,"all");
  if (iVar4 == 0) {
    local_4b40 = PTR_s_nvram_005d48d0;
    local_4b3c = PTR_s_restore_005d48d4;
    local_4b34 = DAT_005d48dc;
    local_4b38 = DAT_005d48d8;
    iVar4 = f_exists("/tmp/mnt/sda1/parm/router_parm.cfg");
    if (iVar4 != 0) {
      local_4b38 = "/tmp/mnt/sda1/parm/router_parm.cfg";
      local_4bae = '\0';
      local_4bc0[0] = '/';
      local_4bc0[1] = 't';
      local_4bc0[2] = 'm';
      local_4bc0[3] = 'p';
      local_4bb0[0] = 'X';
      local_4bb0[1] = 'X';
      local_4bb8[0] = 't';
      local_4bb8[1] = 'o';
      local_4bb8[2] = 'r';
      local_4bb8[3] = 'e';
      local_4bbc[0] = '/';
      local_4bbc[1] = 'r';
      local_4bbc[2] = 'e';
      local_4bbc[3] = 's';
      local_4bb4[0] = 'X';
      local_4bb4[1] = 'X';
      local_4bb4[2] = 'X';
      local_4bb4[3] = 'X';
      mkstemp(local_4bc0);
      sprintf(&cStack_4b80,">%s.msg",local_4bc0);
      iVar4 = _eval(&local_4b40,&cStack_4b80,0,0);
      if (iVar4 != 0) {
        unlink(acStack_4b7f);
      }
      goto LAB_004410d8;
    }
  }
  else {
    iVar4 = strcmp(pcVar3,"mr");
    if (iVar4 == 0) {
      local_80 = mem_malloc(0x100000);
      if (local_80 == 0) {
        puVar23 = &DAT_005844c0;
        puVar2 = local_4c40;
        do {
          puVar13 = puVar2;
          puVar12 = puVar23;
          uVar18 = puVar12[1];
          uVar19 = puVar12[2];
          uVar9 = puVar12[3];
          *puVar13 = *puVar12;
          puVar13[1] = uVar18;
          puVar13[2] = uVar19;
          puVar13[3] = uVar9;
          puVar23 = puVar12 + 4;
          puVar2 = puVar13 + 4;
        } while (puVar12 + 4 != &DAT_005844e0);
        uVar14 = 0x25;
        *(short *)(puVar13 + 5) = (short)puVar12[5];
        puVar13[4] = 0x2721e6b4;
        goto LAB_0044100c;
      }
      iVar4 = f_read("/tmp/mnt/sda1/parm/mr_parm.cfg",local_80,0x100000);
      if (-1 < iVar4) {
        pcVar3 = (char *)mem_malloc(0x100000);
        if (pcVar3 != (char *)0x0) {
          jhl_parm_get("mrprot",pcVar3,0x100000);
          local_7c = split_string(local_80,0x3c,local_3730,0x200);
          iVar4 = 0;
          if (0 < local_7c) {
            puVar23 = local_4c40;
            do {
              strncpy(acStack_4b30,(char *)puVar23[0x544],0x1400);
              iVar21 = split_string(puVar23[0x544],0x7c,local_2f30,0x80);
              if ((9 < iVar21) &&
                 (iVar6 = nvparm_find_str(pcVar3,0x3c,0x10,local_2f30[0],0x7c,0), iVar6 == 0)) {
                iVar22 = 0;
                iVar6 = 0;
                set_rule_to_kernel(&DAT_0057fdac,&DAT_0057fdc4,local_2f30);
                if (0 < iVar21) {
                  puVar15 = local_2f30;
                  do {
                    iVar6 = iVar6 + 1;
                    iVar5 = sprintf(local_2d31 + 1 + iVar22,"%s|",*puVar15);
                    iVar22 = iVar22 + iVar5;
                    puVar15 = puVar15 + 1;
                  } while (iVar6 < iVar21);
                }
                local_2d31[iVar22] = '<';
                local_2d31[iVar22 + 1] = '\0';
                strcat(pcVar3,local_2d31 + 1);
              }
              iVar4 = iVar4 + 1;
              puVar23 = puVar23 + 1;
            } while (iVar4 < local_7c);
          }
          jhl_parm_set("mrprot",pcVar3);
          mem_free(pcVar3);
          mem_free(local_80);
          goto LAB_004410d8;
        }
        puVar23 = &DAT_005844c0;
        puVar2 = local_4c40;
        do {
          puVar13 = puVar2;
          puVar12 = puVar23;
          uVar18 = puVar12[1];
          uVar19 = puVar12[2];
          uVar9 = puVar12[3];
          *puVar13 = *puVar12;
          puVar13[1] = uVar18;
          puVar13[2] = uVar19;
          puVar13[3] = uVar9;
          puVar23 = puVar12 + 4;
          puVar2 = puVar13 + 4;
        } while (puVar12 + 4 != &DAT_005844e0);
        *(short *)(puVar13 + 5) = (short)puVar12[5];
        puVar13[4] = 0x2721e6b4;
        uVar14 = 0x25;
        mem_free(local_80);
        goto LAB_0044100c;
      }
      mem_free(local_80);
    }
    else {
      iVar4 = strcmp(pcVar3,"arp");
      if (iVar4 == 0) {
        pcVar3 = (char *)mem_malloc(0x100000);
        if (pcVar3 == (char *)0x0) {
          puVar23 = &DAT_005844c0;
          puVar2 = local_4c40;
          do {
            puVar13 = puVar2;
            puVar12 = puVar23;
            uVar18 = puVar12[1];
            uVar19 = puVar12[2];
            uVar9 = puVar12[3];
            *puVar13 = *puVar12;
            puVar13[1] = uVar18;
            puVar13[2] = uVar19;
            puVar13[3] = uVar9;
            puVar23 = puVar12 + 4;
            puVar2 = puVar13 + 4;
          } while (puVar12 + 4 != &DAT_005844e0);
          uVar14 = 0x25;
          *(short *)(puVar13 + 5) = (short)puVar12[5];
          puVar13[4] = 0x2721e6b4;
          goto LAB_0044100c;
        }
        iVar4 = f_read("/tmp/mnt/sda1/parm/arp_parm.cfg",pcVar3,0x100000);
        if (-1 < iVar4) {
          if (*pcVar3 != '\0') {
            pcVar20 = pcVar3;
            do {
              memset(local_530,0,0x400);
              cVar8 = *pcVar20;
              iVar4 = 0;
              pcVar16 = local_530;
              while( true ) {
                if (((cVar8 == '\0') || (cVar8 == '\n')) || (bVar1 = 1000 < iVar4, cVar8 == '\r'))
                goto joined_r0x004412b8;
                *pcVar16 = cVar8;
                pcVar20 = pcVar20 + 1;
                pcVar16 = pcVar16 + 1;
                iVar4 = iVar4 + 1;
                if (bVar1) break;
                cVar8 = *pcVar20;
              }
              cVar8 = *pcVar20;
joined_r0x004412b8:
              while ((cVar8 == '\n' || (cVar8 == '\r'))) {
                pcVar20 = pcVar20 + 1;
                cVar8 = *pcVar20;
              }
              if ((local_530[0] == '{') && (pcVar16[-1] == '}')) {
                pcVar16[-1] = '\0';
                iVar4 = split_string(local_530 + 1,0x2c,local_130,0x1e);
                pcVar26 = (char *)0x0;
                pcVar17 = (char *)0x0;
                pcVar16 = (char *)0x0;
                pcVar24 = (char *)0x0;
                pcVar25 = (char *)0x0;
                iVar21 = 0;
                if (iVar4 < 1) {
                  cVar8 = *pcVar20;
                }
                else {
                  do {
                    pcVar10 = (char *)local_130[iVar21];
                    cVar8 = *pcVar10;
                    if ((cVar8 == ' ') || (cVar8 == '\t')) {
                      do {
                        do {
                          pcVar11 = pcVar10;
                          pcVar10 = pcVar11 + 1;
                          cVar8 = *pcVar10;
                        } while (cVar8 == ' ');
                      } while (cVar8 == '\t');
                      cVar7 = pcVar11[2];
                    }
                    else {
                      cVar7 = pcVar10[1];
                    }
                    if (cVar7 == ':') {
                      switch(cVar8) {
                      case 'I':
                        pcVar26 = pcVar10 + 2;
                        break;
                      case 'M':
                        pcVar17 = pcVar10 + 2;
                        break;
                      case 'd':
                        pcVar24 = pcVar10 + 2;
                        break;
                      case 'n':
                        pcVar16 = pcVar10 + 2;
                        break;
                      case 't':
                        pcVar25 = pcVar10 + 2;
                      }
                    }
                    iVar21 = iVar21 + 1;
                  } while (iVar21 < iVar4);
                  if (((pcVar26 != (char *)0x0) && (pcVar17 != (char *)0x0)) &&
                     (pcVar24 != (char *)0x0)) {
                    pcVar10 = "undefine";
                    if (pcVar16 != (char *)0x0) {
                      pcVar10 = pcVar16;
                    }
                    pcVar16 = "1";
                    if ((pcVar25 != (char *)0x0) && (iVar4 = strcmp(pcVar25,"only"), iVar4 == 0)) {
                      pcVar16 = "2";
                    }
                    arp_st_add(pcVar10,pcVar24,pcVar26,pcVar17,pcVar16);
                  }
                  cVar8 = *pcVar20;
                }
              }
            } while (cVar8 != '\0');
          }
          iVar4 = arp_st_get(pcVar3,0x100000);
          if (iVar4 == 0) {
            nvram_set("arp_st"," ");
          }
          else {
            nvram_set("arp_st",pcVar3);
          }
          mem_free(pcVar3);
          goto LAB_004410d8;
        }
        mem_free(pcVar3);
      }
      else {
        iVar4 = strcmp(pcVar3,"user");
        if (iVar4 != 0) {
LAB_004410d8:
          jhl_parm_commit_real();
          local_4c40[0] = 0x7465727b;
          local_4c40[1] = 0x6d2c303a;
          local_4c40[3] = 0x7d276b6f;
          local_4c40[2] = 0x273a6773;
          local_4c40[4] = local_4c40[4] & 0xffffff00;
          httpd_cgi_ret(param_1,local_4c40,0x10,4);
          return;
        }
        pcVar3 = (char *)jhl_nv_get_def("jf_en");
        if ((pcVar3 != (char *)0x0) && (iVar4 = strcmp(pcVar3,"1"), iVar4 == 0)) {
          puVar23 = &DAT_0058452c;
          puVar2 = local_4c40;
          do {
            puVar13 = puVar2;
            puVar12 = puVar23;
            uVar18 = puVar12[1];
            uVar19 = puVar12[2];
            uVar9 = puVar12[3];
            *puVar13 = *puVar12;
            puVar13[1] = uVar18;
            puVar13[2] = uVar19;
            puVar13[3] = uVar9;
            puVar23 = puVar12 + 4;
            puVar2 = puVar13 + 4;
          } while (puVar12 + 4 != &DAT_0058454c);
          uVar18 = puVar12[5];
          uVar14 = 0x28;
          *(char *)(puVar13 + 6) = (char)puVar12[6];
          puVar13[4] = 0xc3d3c4b8;
          puVar13[5] = uVar18;
          goto LAB_0044100c;
        }
        pcVar3 = (char *)mem_malloc(0x100000);
        if (pcVar3 == (char *)0x0) {
          puVar23 = &DAT_005844c0;
          puVar2 = local_4c40;
          do {
            puVar13 = puVar2;
            puVar12 = puVar23;
            uVar18 = puVar12[1];
            uVar19 = puVar12[2];
            uVar9 = puVar12[3];
            *puVar13 = *puVar12;
            puVar13[1] = uVar18;
            puVar13[2] = uVar19;
            puVar13[3] = uVar9;
            puVar23 = puVar12 + 4;
            puVar2 = puVar13 + 4;
          } while (puVar12 + 4 != &DAT_005844e0);
          uVar14 = 0x25;
          *(short *)(puVar13 + 5) = (short)puVar12[5];
          puVar13[4] = 0x2721e6b4;
          goto LAB_0044100c;
        }
        iVar4 = f_read("/tmp/mnt/sda1/parm/user_parm.cfg",pcVar3,0x100000);
        if (-1 < iVar4) {
          if (*pcVar3 != '\0') {
            pcVar20 = pcVar3;
            do {
              memset(local_530,0,0x400);
              cVar8 = *pcVar20;
              iVar4 = 0;
              pcVar16 = local_530;
              while( true ) {
                if (((cVar8 == '\0') || (cVar8 == '\n')) || (bVar1 = 1000 < iVar4, cVar8 == '\r'))
                goto joined_r0x0044168c;
                *pcVar16 = cVar8;
                pcVar20 = pcVar20 + 1;
                pcVar16 = pcVar16 + 1;
                iVar4 = iVar4 + 1;
                if (bVar1) break;
                cVar8 = *pcVar20;
              }
              cVar8 = *pcVar20;
joined_r0x0044168c:
              while ((cVar8 == '\n' || (cVar8 == '\r'))) {
                pcVar20 = pcVar20 + 1;
                cVar8 = *pcVar20;
              }
              if ((local_530[0] == '{') && (pcVar16[-1] == '}')) {
                pcVar16[-1] = '\0';
                iVar4 = split_string(local_530 + 1,0x2c,local_130,0x1e);
                pcVar16 = (char *)0x0;
                pcVar25 = (char *)0x0;
                pcVar26 = (char *)0x0;
                local_78 = (char *)0x0;
                local_74 = (char *)0x0;
                local_70 = (char *)0x0;
                local_6c = (char *)0x0;
                local_64 = (char *)0x0;
                local_68 = (char *)0x0;
                local_60 = (char *)0x0;
                local_5c = (char *)0x0;
                local_4c = (char *)0x0;
                local_48 = (char *)0x0;
                local_44 = (char *)0x0;
                local_40 = (char *)0x0;
                local_34 = (char *)0x0;
                local_30 = (char *)0x0;
                local_2c = (char *)0x0;
                local_3c = (char *)0x0;
                local_38 = (char *)0x0;
                iVar21 = 0;
                if (iVar4 < 1) {
                  cVar8 = *pcVar20;
                }
                else {
                  do {
                    pcVar17 = (char *)local_130[iVar21];
                    cVar8 = *pcVar17;
                    if ((cVar8 == ' ') || (cVar8 == '\t')) {
                      do {
                        do {
                          pcVar24 = pcVar17;
                          pcVar17 = pcVar24 + 1;
                          cVar8 = *pcVar17;
                        } while (cVar8 == ' ');
                      } while (cVar8 == '\t');
                      cVar7 = pcVar24[2];
                    }
                    else {
                      cVar7 = pcVar17[1];
                    }
                    if (cVar7 == ':') {
                      switch(cVar8) {
                      case 'D':
                        local_48 = pcVar17 + 2;
                        break;
                      case 'E':
                        local_74 = pcVar17 + 2;
                        break;
                      case 'I':
                        local_78 = pcVar17 + 2;
                        break;
                      case 'M':
                        local_70 = pcVar17 + 2;
                        break;
                      case 'N':
                        local_5c = pcVar17 + 2;
                        break;
                      case 'T':
                        local_44 = pcVar17 + 2;
                        break;
                      case 'U':
                        local_4c = pcVar17 + 2;
                        break;
                      case 'a':
                        local_2c = pcVar17 + 2;
                        break;
                      case 'b':
                        local_3c = pcVar17 + 2;
                        break;
                      case 'c':
                        local_38 = pcVar17 + 2;
                        break;
                      case 'd':
                        local_64 = pcVar17 + 2;
                        break;
                      case 'g':
                        local_60 = pcVar17 + 2;
                        break;
                      case 'm':
                        local_68 = pcVar17 + 2;
                        break;
                      case 'n':
                        pcVar16 = pcVar17 + 2;
                        break;
                      case 'p':
                        pcVar25 = pcVar17 + 2;
                        break;
                      case 's':
                        local_6c = pcVar17 + 2;
                        break;
                      case 't':
                        pcVar26 = pcVar17 + 2;
                        break;
                      case 'v':
                        local_34 = pcVar17 + 2;
                        pcVar17 = strchr(local_34,0x2f);
                        if (pcVar17 != (char *)0x0) {
                          *pcVar17 = '\0';
                          local_30 = pcVar17 + 1;
                        }
                        break;
                      case 'w':
                        local_40 = pcVar17 + 2;
                      }
                    }
                    iVar21 = iVar21 + 1;
                  } while (iVar21 < iVar4);
                  if (((pcVar16 != (char *)0x0) && (pcVar25 != (char *)0x0)) &&
                     (pcVar26 != (char *)0x0)) {
                    local_b8 = 0;
                    local_50 = " ";
                    local_b4 = 0;
                    uVar18 = 0;
                    iVar4 = 0;
                    local_58 = 0;
                    local_54 = 0;
                    if (local_6c != (char *)0x0) {
                      uVar18 = 4;
                      iVar21 = strcmp(local_6c,"off");
                      if (iVar21 != 0) {
                        uVar18 = 0x84;
                        iVar21 = strcmp(local_6c,"offjs");
                        if (iVar21 != 0) {
                          uVar18 = 0x104;
                          iVar21 = strcmp(local_6c,"offll");
                          if (iVar21 != 0) {
                            uVar18 = 0x804;
                            iVar21 = strcmp(local_6c,"offxzjs");
                            if (iVar21 != 0) {
                              uVar18 = 0x80;
                              iVar21 = strcmp(local_6c,"js");
                              if (iVar21 != 0) {
                                uVar18 = 0x100;
                                iVar21 = strcmp(local_6c,"ll");
                                if (iVar21 != 0) {
                                  uVar18 = 0;
                                  iVar21 = strcmp(local_6c,"xzjs");
                                  if (iVar21 == 0) {
                                    uVar18 = 0x800;
                                  }
                                }
                              }
                            }
                          }
                        }
                      }
                    }
                    iVar21 = strcmp(pcVar26,"pppoe");
                    if (iVar21 == 0) {
                      uVar19 = uVar18 | 0x20;
                    }
                    else {
                      iVar21 = strcmp(pcVar26,"web");
                      uVar19 = uVar18 | 0x40;
                      if (iVar21 != 0) {
                        uVar19 = uVar18 | 0x20;
                      }
                    }
                    iVar21 = 0;
                    if (local_78 != (char *)0x0) {
                      iVar6 = strcmp(local_78,"auto");
                      if (iVar6 == 0) {
                        uVar19 = uVar19 | 8;
                      }
                      else {
                        iVar4 = StrToIp(local_78);
                        if (iVar4 != 0) {
                          uVar19 = uVar19 | 1;
                        }
                        iVar21 = iVar4;
                        if ((local_74 != (char *)0x0) &&
                           (iVar6 = strcmp(local_74,"auto"), iVar6 != 0)) {
                          iVar21 = StrToIp(local_74);
                        }
                      }
                    }
                    if (local_70 != (char *)0x0) {
                      iVar6 = strcmp(local_70,"auto");
                      if (iVar6 == 0) {
                        uVar19 = uVar19 | 0x10;
                      }
                      else {
                        iVar6 = StrToMac(local_70,&local_b8);
                        if (iVar6 == 0) {
                          uVar19 = uVar19 | 2;
                        }
                      }
                    }
                    if (local_34 != (char *)0x0) {
                      iVar6 = strcmp(local_34,"auto");
                      if (iVar6 == 0) {
                        uVar19 = uVar19 | 0x1000;
                      }
                      else {
                        iVar6 = J_atoi(local_34);
                        if (iVar6 != 0) {
                          uVar19 = uVar19 | 0x2000;
                        }
                      }
                    }
                    if ((uVar19 & 0x980) == 0) {
                      if (local_64 != (char *)0x0) {
                        local_58 = timeconvert(local_64,auStack_b0);
                      }
                    }
                    else if (local_64 != (char *)0x0) {
                      local_58 = J_atoi(local_64);
                    }
                    if (local_60 != (char *)0x0) {
                      local_54 = J_atoi();
                      local_54 = local_54 & 0xff;
                    }
                    pcVar26 = local_68;
                    if (local_68 == (char *)0x0) {
                      pcVar26 = local_50;
                    }
                    if (local_5c == (char *)0x0) {
                      local_5c = "1";
                    }
                    uVar14 = 0;
                    local_50 = pcVar26;
                    if (local_2c != (char *)0x0) {
                      uVar14 = J_atoi(local_2c);
                    }
                    if (local_3c != (char *)0x0) {
                      iVar6 = strcmp(local_3c,"1");
                      if (iVar6 == 0) {
                        uVar19 = uVar19 | 0x200;
                      }
                    }
                    if (local_38 != (char *)0x0) {
                      iVar6 = strcmp(local_38,"1");
                      if (iVar6 == 0) {
                        uVar19 = uVar19 | 0x400;
                      }
                    }
                    user_add(uVar19,local_54,pcVar16,pcVar25,iVar4,iVar21,&local_b8,local_58,
                             local_50,local_5c,local_4c,local_48,local_44,local_40,uVar14,1,local_34
                             ,local_30);
                  }
                  cVar8 = *pcVar20;
                }
              }
            } while (cVar8 != '\0');
          }
          mem_free(pcVar3);
          goto LAB_004410d8;
        }
        mem_free(pcVar3);
      }
    }
  }
  uVar14 = 0x1d;
  local_4c40[0] = 0x7465727b;
  local_4c24 = 0x7d;
  local_4c40[1] = 0x6d2c313a;
  local_4c40[2] = 0x273a6773;
  local_4c40[3] = 0xfdcaceb2;
  local_4c40[4] = 0xfebcc4ce;
  local_4c2c = 0xe6b4bbb2;
  local_4c28 = 0x2721dad4;
LAB_0044100c:
  httpd_cgi_ret(param_1,local_4c40,uVar14,4);
  return;
}

