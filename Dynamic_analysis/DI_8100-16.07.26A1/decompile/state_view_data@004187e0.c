/* 
 * Function: state_view_data 
 * Address: 0x4187e0 
 * Callers:  
 * Callees: 0x40f5f4(httpd_cgi_ret), 0x413330(mem_malloc), 0x418360(jhl_link_uptime), 0x41857c(asp_dns), 0x4186ac(asp_jhl_dns) 
 */

void state_view_data(int param_1)

{
  undefined1 *puVar1;
  undefined4 uVar2;
  int iVar3;
  int iVar4;
  undefined4 *puVar5;
  int iVar6;
  int iVar7;
  undefined4 uVar8;
  undefined2 *puVar9;
  char *pcVar10;
  char *pcVar11;
  char *pcVar12;
  char *pcVar13;
  undefined *puVar14;
  undefined1 *puVar15;
  int iVar16;
  undefined1 auStack_3238 [128];
  char local_31b8 [2];
  char local_31b6;
  undefined1 auStack_30b8 [576];
  undefined1 auStack_2e78 [64];
  undefined1 auStack_2e38 [128];
  undefined1 auStack_2db8 [11520];
  int local_b8;
  undefined1 auStack_b0 [128];
  char *local_30;
  int local_2c;
  
  local_2c = sq_file_get_max_wan();
  puVar1 = (undefined1 *)mem_malloc(0x100000);
  if (puVar1 == (undefined1 *)0x0) {
    local_31b8[0] = '{';
    local_31b8[1] = '}';
    local_31b6 = '\0';
    httpd_cgi_ret(param_1,local_31b8,2,4);
    return;
  }
  *puVar1 = 0x7b;
  puVar1[2] = 0;
  puVar1[1] = 0x20;
  get_cpuinfo(auStack_30b8);
  iVar16 = 1;
  asp_dns(auStack_3238);
  uVar2 = nvram_get("router_name");
  uVar2 = get_json_data_safe(uVar2,local_31b8);
  puVar14 = &DAT_0057e420;
  pcVar13 = "512 K";
  iVar3 = sprintf(puVar1 + 2,
                  "\"rt_name\":\"%s\",\"rt_type\":\"%s\", \"cpu\":[{\"info\":\"%s\",\"mips\":\"%s bogomips\",\"cache\":\"%s\",\"mhz\":\"%s MHz\"} "
                  ,uVar2,&DAT_0057e068,&DAT_0057e424,&DAT_0057e420,"512 K",&DAT_0057e420);
  iVar3 = iVar3 + 2;
  if (1 < local_b8) {
    puVar15 = auStack_2db8;
    do {
      iVar4 = sprintf(puVar1 + iVar3,
                      ",{\"info\":\"%s\",\"mips\":\"%s bogomips\",\"cache\":\"%s\",\"mhz\":\"%s MHz\"}  "
                      ,puVar15,puVar15 + 0x200,auStack_2e38,auStack_2e78,pcVar13,puVar14);
      iVar3 = iVar3 + iVar4;
      iVar16 = iVar16 + 1;
      puVar15 = puVar15 + 0x300;
    } while (iVar16 < local_b8);
  }
  *(undefined4 *)(puVar1 + iVar3) = 0x202c5d;
  puVar5 = (undefined4 *)(puVar1 + iVar3 + 3);
  *puVar5 = 0x6e617722;
  puVar5[1] = 0x5b3a2273;
  *(undefined1 *)((int)puVar5 + 9) = 0;
  *(undefined1 *)(puVar5 + 2) = 0x20;
  iVar3 = iVar3 + 0xc;
  if ((2 < *(int *)(param_1 + 0x192c0)) && (iVar16 = 0, 0 < local_2c)) {
    do {
      while( true ) {
        uVar2 = jhl_nvget("wan_ifname",iVar16);
        pcVar13 = (char *)nvram_get(uVar2);
        if (pcVar13 == (char *)0x0) {
          pcVar13 = "";
        }
        if (*pcVar13 == '\0') goto LAB_00418d44;
        uVar2 = jhl_nvget("wan_down",iVar16);
        pcVar10 = (char *)nvram_get(uVar2);
        if (((pcVar10 == (char *)0x0) || (iVar4 = strcmp(pcVar10,PTR_s_1_005cfaa4), iVar4 != 0)) &&
           (iVar4 = jhl_iface_link_up_check(pcVar13,iVar16), iVar4 == 0)) break;
        iVar16 = iVar16 + 1;
        if (local_2c <= iVar16) goto LAB_00418d44;
      }
      local_30 = "";
      iVar4 = jhl_get_wan_proto(iVar16);
      iVar6 = sprintf(puVar1 + iVar3,"{\"iface\":%d,\"wan_ifname\":\"%s\",",iVar16,pcVar13);
      uVar2 = jhl_nvget("wan_proto",iVar16);
      pcVar13 = "0.0.0.0";
      pcVar10 = (char *)nvram_get(uVar2);
      if (pcVar10 != (char *)0x0) {
        local_30 = pcVar10;
      }
      uVar2 = jhl_nvget("wan_ipaddr",iVar16);
      pcVar11 = (char *)nvram_get(uVar2);
      pcVar10 = pcVar13;
      if (pcVar11 != (char *)0x0) {
        pcVar10 = pcVar11;
      }
      uVar2 = jhl_nvget("wan_netmask",iVar16);
      pcVar12 = (char *)nvram_get(uVar2);
      pcVar11 = pcVar13;
      if (pcVar12 != (char *)0x0) {
        pcVar11 = pcVar12;
      }
      uVar2 = jhl_nvget("wan_gateway",iVar16);
      pcVar12 = (char *)nvram_get(uVar2);
      if (pcVar12 != (char *)0x0) {
        pcVar13 = pcVar12;
      }
      iVar7 = jhl_check_wanup(iVar16);
      if (((iVar4 - 3U < 2) || (iVar4 == 7)) || ((iVar4 == 5 || ((iVar4 == 6 || (iVar4 == 10)))))) {
        if (iVar7 == 0) goto LAB_00418bf4;
        uVar2 = jhl_nvget("ppp_get_ip",iVar16);
        pcVar10 = (char *)nvram_get(uVar2);
        pcVar11 = "255.255.255.255";
        uVar2 = jhl_nvget("ppp_gw",iVar16);
        pcVar12 = (char *)nvram_get(uVar2);
        pcVar13 = pcVar10;
        if (pcVar12 != (char *)0x0) {
          pcVar13 = pcVar12;
        }
      }
      else if (iVar7 == 0) {
LAB_00418bf4:
        pcVar11 = "0.0.0.0";
        pcVar13 = pcVar11;
        pcVar10 = pcVar11;
      }
      asp_jhl_dns(auStack_3238,iVar16);
      jhl_link_uptime(auStack_b0,iVar16,iVar7);
      uVar2 = jhl_nvget("wan_hwaddr",iVar16);
      pcVar12 = (char *)nvram_get(uVar2);
      if (pcVar12 == (char *)0x0) {
        pcVar12 = "00:00:00:00:00:00";
      }
      uVar2 = jhl_get_wanstatus(iVar16);
      uVar8 = jhl_nvget("wan_run_mtu",iVar16);
      puVar9 = (undefined2 *)nvram_get(uVar8);
      if (puVar9 == (undefined2 *)0x0) {
        puVar9 = &DAT_00584bf0;
      }
      iVar16 = iVar16 + 1;
      uVar8 = J_atoi(puVar9);
      iVar4 = sprintf(puVar1 + iVar3 + iVar6,
                      "\"wan_mac\":\"%s\" ,\"wan_type\":\"%s\", \"wan_ip\":\"%s\" ,\"wan_mask\":\"%s\", \"wan_gw\":\"%s\", \"wan_up\":%d,\"wan_state\":\"%s\", \"wan_time\":\"%s\", \"dns\":%s,\"wan_mtu\":%d,"
                      ,pcVar12,local_30,pcVar10,pcVar11,pcVar13,iVar7,uVar2,auStack_b0,auStack_3238,
                      uVar8);
      iVar4 = iVar3 + iVar6 + iVar4;
      puVar15 = puVar1 + iVar4 + -1;
      *puVar15 = 0x7d;
      puVar15[2] = 0;
      puVar15[1] = 0x2c;
      iVar3 = iVar4 + 1;
    } while (iVar16 < local_2c);
  }
LAB_00418d44:
  (puVar1 + iVar3 + -1)[1] = 0;
  puVar1[iVar3 + -1] = 0x5d;
  pcVar13 = puVar1 + iVar3;
  pcVar13[0] = ',';
  pcVar13[1] = '\"';
  pcVar13[2] = 'l';
  pcVar13[3] = 'i';
  pcVar13[4] = 'n';
  pcVar13[5] = 'k';
  pcVar13[6] = '_';
  pcVar13[7] = 's';
  pcVar13[8] = 't';
  pcVar13[9] = 'a';
  pcVar13[10] = 't';
  pcVar13[0xb] = '\"';
  iVar3 = iVar3 + 0xd;
  pcVar13[0xd] = '\0';
  pcVar13[0xc] = ':';
  iVar16 = miitool_data_buf(puVar1 + iVar3,0x100000 - iVar3);
  (puVar1 + iVar3 + iVar16)[1] = 0;
  puVar1[iVar3 + iVar16] = 0x2c;
  iVar3 = iVar3 + iVar16 + 1;
  pcVar13 = (char *)nvram_get("lan_hwaddr");
  if (pcVar13 == (char *)0x0) {
    pcVar13 = "00:00:00:00:00:00";
  }
  pcVar10 = (char *)nvram_get("lan_ipaddr");
  if (pcVar10 == (char *)0x0) {
    pcVar10 = "";
  }
  pcVar11 = (char *)nvram_get("lan_netmask");
  if (pcVar11 == (char *)0x0) {
    pcVar11 = "";
  }
  pcVar12 = (char *)nvram_get("lan_gateway");
  if (pcVar12 == (char *)0x0) {
    pcVar12 = "";
  }
  iVar16 = sprintf(puVar1 + iVar3,
                   "\"lan_mac\":\"%s\" ,\"lan_ip\":\"%s\", \"lan_mask\":\"%s\" ,\"lan_gw\":\"%s\",",
                   pcVar13,pcVar10,pcVar11,pcVar12);
  iVar3 = iVar3 + iVar16;
  puVar5 = (undefined4 *)(puVar1 + iVar3);
  *puVar5 = 0x6e707622;
  puVar5[1] = 0x5b3a2273;
  *(undefined1 *)((int)puVar5 + 9) = 0;
  *(undefined1 *)(puVar5 + 2) = 0x20;
  iVar3 = iVar3 + 9;
  iVar16 = 0;
  do {
    uVar2 = jhl_vpnget("vpn_proto",iVar16);
    pcVar13 = (char *)nvram_get(uVar2);
    if ((pcVar13 == (char *)0x0) || (iVar4 = strcmp(pcVar13,"off"), iVar4 != 0)) {
      iVar4 = sprintf(puVar1 + iVar3,"{\"iface\":%d},",iVar16);
      iVar3 = iVar3 + iVar4;
    }
    iVar16 = iVar16 + 1;
  } while (iVar16 < 0x14);
  puVar15 = puVar1 + iVar3 + -1;
  *puVar15 = 0x5d;
  puVar15[1] = 0x2c;
  puVar15[2] = 0;
  (puVar1 + iVar3)[1] = 0;
  puVar1[iVar3] = 0x7d;
  httpd_cgi_ret(param_1,puVar1,iVar3 + 1,8);
  return;
}

