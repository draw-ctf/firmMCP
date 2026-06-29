/* 
 * Function: usersfile_cgi 
 * Address: 0x4477d0 
 * Callers:  
 * Callees: 0x40f5f4(httpd_cgi_ret), 0x413330(mem_malloc), 0x4135d0(mem_free), 0x42c770(find_file_head), 0x42c7c8(find_file_end), 0x4476f8(timeconvert) 
 */

void usersfile_cgi(int param_1)

{
  char cVar1;
  char cVar2;
  bool bVar3;
  int iVar4;
  byte *pbVar5;
  undefined1 *puVar6;
  int iVar7;
  byte bVar8;
  byte *pbVar9;
  char *pcVar10;
  char *pcVar11;
  uint uVar12;
  uint uVar13;
  int iVar14;
  int iVar15;
  char *pcVar16;
  undefined4 uVar17;
  undefined4 uVar18;
  undefined4 local_930;
  undefined4 local_92c;
  undefined2 local_928;
  byte local_530 [1024];
  undefined4 local_130 [30];
  undefined4 local_b8;
  undefined4 local_b4;
  undefined1 auStack_b0 [48];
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
  uint local_58;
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
  
  pcVar16 = "Error reading file";
  iVar4 = mem_malloc(0x100000);
  if (iVar4 != 0) {
    iVar14 = *(int *)(param_1 + 0x19220);
    pbVar5 = (byte *)find_file_head(param_1,*(undefined4 *)(param_1 + 0x192a8),iVar14);
    if ((pbVar5 != (byte *)0x0) &&
       (puVar6 = (undefined1 *)
                 find_file_end(param_1,pbVar5,iVar14 - ((int)pbVar5 - *(int *)(param_1 + 0x192a8))),
       puVar6 != (undefined1 *)0x0)) {
      *puVar6 = 0;
      pcVar16 = (char *)jhl_nv_get_def("jf_en");
      if ((pcVar16 == (char *)0x0) || (iVar14 = strcmp(pcVar16,"1"), iVar14 != 0)) {
        if (*pbVar5 != 0) {
          do {
            memset(local_530,0,0x400);
            bVar8 = *pbVar5;
            iVar14 = 0;
            pbVar9 = local_530;
            while( true ) {
              if (((bVar8 == 0) || (bVar8 == 10)) || (bVar3 = 1000 < iVar14, bVar8 == 0xd))
              goto LAB_00447938;
              *pbVar9 = bVar8;
              pbVar5 = pbVar5 + 1;
              pbVar9 = pbVar9 + 1;
              iVar14 = iVar14 + 1;
              if (bVar3) break;
              bVar8 = *pbVar5;
            }
            bVar8 = *pbVar5;
LAB_00447938:
            if ((bVar8 == 10) || (bVar8 == 0xd)) {
              do {
                do {
                  pbVar5 = pbVar5 + 1;
                  bVar8 = *pbVar5;
                } while (bVar8 == 10);
              } while (bVar8 == 0xd);
              iVar14 = (uint)bVar8 << 0x18;
              if (local_530[0] == 0x7b) goto LAB_00447a3c;
            }
            else {
              if (local_530[0] == 0x7b) {
LAB_00447a3c:
                iVar14 = (uint)bVar8 << 0x18;
                if (pbVar9[-1] != 0x7d) goto LAB_00447964;
                pbVar9[-1] = 0;
                iVar14 = split_string(local_530 + 1,0x2c,local_130,0x1e);
                local_80 = (char *)0x0;
                local_7c = (char *)0x0;
                local_78 = (char *)0x0;
                local_74 = (char *)0x0;
                local_70 = (char *)0x0;
                local_6c = (char *)0x0;
                pcVar16 = (char *)0x0;
                local_64 = (char *)0x0;
                local_68 = (char *)0x0;
                local_60 = (char *)0x0;
                local_5c = (char *)0x0;
                local_50 = (char *)0x0;
                local_4c = (char *)0x0;
                local_48 = (char *)0x0;
                local_44 = (char *)0x0;
                local_38 = (char *)0x0;
                local_34 = (char *)0x0;
                local_30 = (char *)0x0;
                local_40 = (char *)0x0;
                local_3c = (char *)0x0;
                iVar15 = 0;
                if (0 < iVar14) {
                  do {
                    pcVar10 = (char *)local_130[iVar15];
                    cVar2 = *pcVar10;
                    if ((cVar2 == ' ') || (cVar2 == '\t')) {
                      do {
                        do {
                          pcVar11 = pcVar10;
                          pcVar10 = pcVar11 + 1;
                          cVar2 = *pcVar10;
                        } while (cVar2 == ' ');
                      } while (cVar2 == '\t');
                      cVar1 = pcVar11[2];
                    }
                    else {
                      cVar1 = pcVar10[1];
                    }
                    if (cVar1 == ':') {
                      switch(cVar2) {
                      case 'D':
                        local_4c = pcVar10 + 2;
                        break;
                      case 'E':
                        local_70 = pcVar10 + 2;
                        break;
                      case 'I':
                        local_74 = pcVar10 + 2;
                        break;
                      case 'M':
                        local_6c = pcVar10 + 2;
                        break;
                      case 'N':
                        local_5c = pcVar10 + 2;
                        break;
                      case 'T':
                        local_48 = pcVar10 + 2;
                        break;
                      case 'U':
                        local_50 = pcVar10 + 2;
                        break;
                      case 'a':
                        local_30 = pcVar10 + 2;
                        break;
                      case 'b':
                        local_40 = pcVar10 + 2;
                        break;
                      case 'c':
                        local_3c = pcVar10 + 2;
                        break;
                      case 'd':
                        local_64 = pcVar10 + 2;
                        break;
                      case 'g':
                        local_60 = pcVar10 + 2;
                        break;
                      case 'm':
                        local_68 = pcVar10 + 2;
                        break;
                      case 'n':
                        local_80 = pcVar10 + 2;
                        break;
                      case 'p':
                        local_7c = pcVar10 + 2;
                        break;
                      case 's':
                        pcVar16 = pcVar10 + 2;
                        break;
                      case 't':
                        local_78 = pcVar10 + 2;
                        break;
                      case 'v':
                        local_38 = pcVar10 + 2;
                        pcVar10 = strchr(local_38,0x2f);
                        if (pcVar10 != (char *)0x0) {
                          *pcVar10 = '\0';
                          local_34 = pcVar10 + 1;
                        }
                        break;
                      case 'w':
                        local_44 = pcVar10 + 2;
                        local_30 = pcVar10 + 2;
                      }
                    }
                    iVar15 = iVar15 + 1;
                  } while (iVar15 < iVar14);
                  if (((local_80 != (char *)0x0) && (local_7c != (char *)0x0)) &&
                     (local_78 != (char *)0x0)) {
                    local_b8 = 0;
                    local_b4 = 0;
                    local_54 = " ";
                    uVar12 = 0;
                    iVar14 = 0;
                    uVar18 = 0;
                    local_58 = 0;
                    if (pcVar16 != (char *)0x0) {
                      iVar15 = strcmp(pcVar16,"off");
                      uVar12 = 4;
                      if (iVar15 != 0) {
                        iVar15 = strcmp(pcVar16,"offjs");
                        uVar12 = 0x84;
                        if (iVar15 != 0) {
                          iVar15 = strcmp(pcVar16,"offll");
                          uVar12 = 0x104;
                          if (iVar15 != 0) {
                            iVar15 = strcmp(pcVar16,"offxzjs");
                            uVar12 = 0x804;
                            if (iVar15 != 0) {
                              iVar15 = strcmp(pcVar16,"js");
                              uVar12 = 0x80;
                              if (iVar15 != 0) {
                                iVar15 = strcmp(pcVar16,"ll");
                                uVar12 = 0x100;
                                if (iVar15 != 0) {
                                  iVar15 = strcmp(pcVar16,"xzjs");
                                  uVar12 = 0;
                                  if (iVar15 == 0) {
                                    uVar12 = 0x800;
                                  }
                                }
                              }
                            }
                          }
                        }
                      }
                    }
                    iVar15 = strcmp(local_78,"pppoe");
                    if (iVar15 == 0) {
                      uVar13 = uVar12 | 0x20;
                    }
                    else {
                      iVar15 = strcmp(local_78,"web");
                      if (iVar15 == 0) {
                        uVar13 = uVar12 | 0x40;
                      }
                      else {
                        iVar15 = strcmp(local_78,"mobile");
                        if (iVar15 == 0) {
                          uVar13 = uVar12 | 0x400;
                        }
                        else {
                          iVar15 = strcmp(local_78,"pppoe/mobile");
                          if (iVar15 == 0) {
                            uVar13 = uVar12 | 0x420;
                          }
                          else {
                            iVar15 = strcmp(local_78,"pppoe/web");
                            uVar13 = uVar12 | 0x60;
                            if (iVar15 != 0) {
                              uVar13 = uVar12 | 0x20;
                            }
                          }
                        }
                      }
                    }
                    iVar15 = 0;
                    if (local_74 != (char *)0x0) {
                      iVar7 = strcmp(local_74,"auto");
                      if (iVar7 == 0) {
                        uVar13 = uVar13 | 8;
                      }
                      else {
                        iVar14 = StrToIp(local_74);
                        if (iVar14 != 0) {
                          uVar13 = uVar13 | 1;
                        }
                        iVar15 = iVar14;
                        if ((local_70 != (char *)0x0) &&
                           (iVar7 = strcmp(local_70,"auto"), iVar7 != 0)) {
                          iVar15 = StrToIp(local_70);
                        }
                      }
                    }
                    if (local_6c != (char *)0x0) {
                      iVar7 = strcmp(local_6c,"auto");
                      if (iVar7 == 0) {
                        uVar13 = uVar13 | 0x10;
                      }
                      else {
                        iVar7 = StrToMac(local_6c,&local_b8);
                        if (iVar7 == 0) {
                          uVar13 = uVar13 | 2;
                        }
                      }
                    }
                    if (local_38 != (char *)0x0) {
                      iVar7 = strcmp(local_38,"auto");
                      if (iVar7 == 0) {
                        uVar13 = uVar13 | 0x1000;
                      }
                      else {
                        iVar7 = J_atoi(local_38);
                        if (iVar7 != 0) {
                          uVar13 = uVar13 | 0x2000;
                        }
                      }
                    }
                    if ((uVar13 & 0x980) == 0) {
                      if (local_64 != (char *)0x0) {
                        uVar18 = timeconvert(local_64,auStack_b0);
                      }
                    }
                    else if (local_64 != (char *)0x0) {
                      uVar18 = J_atoi();
                    }
                    if (local_60 != (char *)0x0) {
                      local_58 = J_atoi(local_60);
                      local_58 = local_58 & 0xff;
                    }
                    pcVar16 = local_68;
                    if (local_68 == (char *)0x0) {
                      pcVar16 = local_54;
                    }
                    if (local_5c == (char *)0x0) {
                      local_5c = "1";
                    }
                    uVar17 = 0;
                    local_54 = pcVar16;
                    if (local_30 != (char *)0x0) {
                      uVar17 = J_atoi();
                    }
                    if (local_40 != (char *)0x0) {
                      iVar7 = strcmp(local_40,"1");
                      if (iVar7 == 0) {
                        uVar13 = uVar13 | 0x200;
                      }
                    }
                    if (local_3c != (char *)0x0) {
                      iVar7 = strcmp(local_3c,"1");
                      if (iVar7 == 0) {
                        uVar13 = uVar13 | 0x400;
                      }
                    }
                    user_add(uVar13,local_58,local_80,local_7c,iVar14,iVar15,&local_b8,uVar18,
                             local_54,local_5c,local_50,local_4c,local_48,local_44,uVar17,1,local_38
                             ,local_34);
                  }
                }
                bVar8 = *pbVar5;
              }
              iVar14 = (uint)bVar8 << 0x18;
            }
LAB_00447964:
          } while (iVar14 >> 0x18 != 0);
        }
        pcVar16 = (char *)0x0;
        jhl_parm_commit();
      }
      else {
        pcVar16 = &UNK_00584e3c;
      }
    }
  }
  mem_free(iVar4);
  if (pcVar16 == (char *)0x0) {
    local_928 = 0x21;
    local_930 = 0xbbbde1cc;
    local_92c = 0xa6b9c9b3;
    httpd_cgi_ret(param_1,&local_930,9,4);
    return;
  }
  iVar4 = sprintf((char *)&local_930,&DAT_00580454,pcVar16);
  httpd_cgi_ret(param_1,&local_930,iVar4,4);
  return;
}

