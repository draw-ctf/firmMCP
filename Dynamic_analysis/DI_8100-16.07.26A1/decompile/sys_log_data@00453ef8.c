/* 
 * Function: sys_log_data 
 * Address: 0x453ef8 
 * Callers:  
 * Callees: 0x40cca0(httpd_get_parm), 0x40f5f4(httpd_cgi_ret), 0x413330(mem_malloc), 0x453774(read_vpnmessage_file), 0x453a54(read_ipsec_file), 0x453c68(read_error_by_ipsec_file) 
 */

void sys_log_data(undefined4 param_1)

{
  char *__s1;
  int iVar1;
  undefined1 *puVar2;
  undefined4 uVar3;
  int iVar4;
  undefined1 *puVar5;
  bool bVar6;
  code *pcVar7;
  char local_88 [12];
  char local_7c [4];
  uint local_78;
  char local_74 [4];
  char local_70;
  
  __s1 = (char *)httpd_get_parm(param_1,"id");
  bVar6 = false;
  iVar1 = httpd_get_parm(param_1,"mode");
  if (iVar1 != 0) {
    iVar1 = J_atoi(iVar1);
    bVar6 = iVar1 != 0;
  }
  if (__s1 == (char *)0x0) {
LAB_00454384:
    local_7c[0] = 'r';
    local_7c[1] = 'r';
    local_7c[2] = '\"';
    local_7c[3] = '}';
    local_88[8] = 'i';
    local_88[9] = 'd';
    local_88[10] = ' ';
    local_88[0xb] = 'e';
    local_78 = local_78 & 0xffffff00;
    uVar3 = 0x10;
LAB_004543c8:
    builtin_strncpy(local_88,"{\"err\":\"",8);
    httpd_cgi_ret(param_1,local_88,uVar3,4);
    return;
  }
  iVar1 = strcmp(__s1,"arp");
  iVar4 = 1;
  if (iVar1 != 0) {
    iVar1 = strcmp(__s1,"wan");
    iVar4 = 3;
    if (iVar1 != 0) {
      iVar1 = strcmp(__s1,"prog");
      iVar4 = 4;
      if (iVar1 != 0) {
        iVar1 = strcmp(__s1,"ddos");
        iVar4 = 5;
        if (iVar1 != 0) {
          iVar1 = strcmp(__s1,"pppoe");
          iVar4 = 6;
          if (iVar1 != 0) {
            iVar1 = strcmp(__s1,"web");
            iVar4 = 7;
            if (iVar1 != 0) {
              iVar1 = strcmp(__s1,"acc");
              iVar4 = 9;
              if (iVar1 != 0) {
                iVar1 = strcmp(__s1,"tg");
                iVar4 = 10;
                if (iVar1 != 0) {
                  iVar1 = strcmp(__s1,"mrzc");
                  iVar4 = 0xb;
                  if (iVar1 != 0) {
                    iVar1 = strcmp(__s1,"url");
                    iVar4 = 0xc;
                    if (iVar1 != 0) {
                      iVar1 = strcmp(__s1,"urlrd");
                      iVar4 = 0xe;
                      if (iVar1 != 0) {
                        iVar1 = strcmp(__s1,"pg2");
                        iVar4 = 0xf;
                        if (iVar1 != 0) {
                          iVar1 = strcmp(__s1,"homepage");
                          iVar4 = 0x12;
                          if (iVar1 != 0) {
                            iVar1 = strcmp(__s1,"vpn");
                            iVar4 = 2;
                            if (iVar1 != 0) {
                              iVar1 = strcmp(__s1,"dns");
                              iVar4 = 0x13;
                              if (iVar1 != 0) {
                                iVar1 = strcmp(__s1,"wifidog");
                                iVar4 = 0x14;
                                if (iVar1 != 0) {
                                  iVar1 = strcmp(__s1,"ac_server");
                                  iVar4 = 0x15;
                                  if (iVar1 != 0) {
                                    iVar1 = strcmp(__s1,"wan_err");
                                    iVar4 = 0x17;
                                    if (iVar1 != 0) {
                                      iVar1 = strcmp(__s1,"lan_pppoe_err");
                                      iVar4 = 0x18;
                                      if (iVar1 != 0) {
                                        iVar1 = strcmp(__s1,"vpn_error");
                                        iVar4 = 0x1a;
                                        if (iVar1 != 0) {
                                          iVar1 = strcmp(__s1,"ipsec_debug");
                                          iVar4 = 0x1c;
                                          if (iVar1 != 0) {
                                            iVar1 = strcmp(__s1,"message");
                                            iVar4 = -1;
                                            if (iVar1 != 0) {
                                              iVar1 = strcmp(__s1,"ovpn");
                                              iVar4 = -2;
                                              if (iVar1 != 0) {
                                                iVar1 = strcmp(__s1,"offline");
                                                iVar4 = 0x19;
                                                if (iVar1 != 0) goto LAB_00454384;
                                              }
                                            }
                                          }
                                        }
                                      }
                                    }
                                  }
                                }
                              }
                            }
                          }
                        }
                      }
                    }
                  }
                }
              }
            }
          }
        }
      }
    }
  }
  puVar2 = (undefined1 *)mem_malloc(0x7d000);
  if (puVar2 == (undefined1 *)0x0) {
    local_7c[0] = 'm';
    local_7c[1] = 'a';
    local_7c[2] = 'l';
    local_7c[3] = 'l';
    local_70 = '\0';
    local_88[8] = 'm';
    local_88[9] = 'e';
    local_88[10] = 'm';
    local_88[0xb] = '_';
    local_78._0_1_ = 'o';
    local_78._1_1_ = 'c';
    local_78._2_1_ = ' ';
    local_78._3_1_ = 'e';
    local_74[0] = 'r';
    local_74[1] = 'r';
    local_74[2] = '\"';
    local_74[3] = '}';
    uVar3 = 0x18;
    goto LAB_004543c8;
  }
  iVar1 = 0;
  puVar5 = puVar2 + 1;
  puVar2[1] = 0;
  *puVar2 = 0x5b;
  if (iVar4 == -1) {
    iVar4 = nvram_match_def("usblogd_en","1");
    if (iVar4 == 0) {
      iVar4 = 0;
    }
    else {
      iVar1 = read_sysmessage_file("/var/log/messages2",puVar5,0x7cfff);
      iVar4 = -iVar1;
    }
    iVar4 = read_sysmessage_file("/var/log/messages",puVar5 + iVar1,iVar4 + 0x7cfff);
LAB_00454454:
    iVar1 = iVar1 + iVar4;
  }
  else {
    if (iVar4 == -2) {
      iVar4 = nvram_match_def("usblogd_en","1");
      if (iVar4 == 0) {
        iVar4 = 0;
      }
      else {
        iVar1 = read_ovpn_file("/var/log/openvpn2.log",puVar5,0x7cfff);
        iVar4 = -iVar1;
      }
      iVar4 = read_ovpn_file("/var/log/openvpn.log",puVar5 + iVar1,iVar4 + 0x7cfff);
      goto LAB_00454454;
    }
    if (iVar4 == -3) goto LAB_0045404c;
    if (iVar4 == 2) {
      iVar1 = read_vpnmessage_file(puVar5,0x7cfff);
      iVar4 = read_ipsec_file(puVar5 + iVar1,0x7cfff);
      iVar1 = iVar1 + iVar4;
    }
    else {
      pcVar7 = read_error_by_ipsec_file;
      if (iVar4 != 0x1a) {
        if (iVar4 != 0x1c) {
          iVar1 = read_log_data(iVar4,puVar5,0x7cfff,bVar6);
          goto LAB_00454034;
        }
        pcVar7 = read_ipsec_file;
      }
      iVar1 = (*pcVar7)(puVar5,0x7cfff);
    }
  }
LAB_00454034:
  if (iVar1 != 0) {
    puVar5 = puVar5 + iVar1 + -1;
    iVar1 = iVar1 + -1;
  }
LAB_0045404c:
  *puVar5 = 0x5d;
  puVar5[1] = 0;
  httpd_cgi_ret(param_1,puVar2,iVar1 + 2,8);
  return;
}

