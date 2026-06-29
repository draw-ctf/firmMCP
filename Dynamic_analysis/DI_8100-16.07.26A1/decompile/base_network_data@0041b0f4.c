/* 
 * Function: base_network_data 
 * Address: 0x41b0f4 
 * Callers:  
 * Callees: 0x40cca0(httpd_get_parm), 0x40f5f4(httpd_cgi_ret), 0x413330(mem_malloc), 0x417d2c(get_client_info), 0x41a100(get_nvarms), 0x41a8a4(get_wan_nvarms) 
 */

void base_network_data(int param_1)

{
  char cVar1;
  char cVar2;
  char cVar3;
  bool bVar4;
  bool bVar5;
  bool bVar6;
  bool bVar7;
  char *pcVar8;
  char *__s1;
  int iVar9;
  char *pcVar10;
  int iVar11;
  undefined4 uVar12;
  undefined4 uVar13;
  undefined4 uVar14;
  char *pcVar15;
  undefined4 uVar16;
  char *pcVar17;
  char *pcVar18;
  int iVar19;
  int iVar20;
  bool bVar21;
  char local_70 [2];
  char local_6e;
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
  undefined4 local_2c;
  
  local_68 = 0;
  local_64 = 0;
  local_60 = 0;
  local_5c = 0;
  local_58 = 0;
  local_54 = 0;
  local_50 = 0;
  local_4c = 0;
  local_48 = 0;
  local_44 = 0;
  local_40 = 0;
  local_3c = 0;
  local_38 = 0;
  local_34 = 0;
  local_30 = 0;
  local_2c = 0;
  __s1 = (char *)httpd_get_parm(param_1,"id");
  bVar21 = true;
  bVar4 = true;
  bVar5 = true;
  bVar6 = true;
  bVar7 = true;
  if (__s1 != (char *)0x0) {
    iVar9 = strcmp(__s1,"lan");
    if (iVar9 == 0) {
      bVar21 = false;
      bVar5 = false;
      bVar7 = true;
      bVar6 = false;
      bVar4 = false;
    }
    else {
      iVar9 = strcmp(__s1,"wan");
      if (iVar9 == 0) {
        bVar21 = false;
        bVar4 = false;
        bVar5 = true;
        bVar6 = false;
        bVar7 = false;
      }
      else {
        iVar9 = strcmp(__s1,"dhcp");
        if (iVar9 == 0) {
          bVar21 = false;
          bVar5 = false;
          bVar7 = false;
          bVar6 = true;
          bVar4 = false;
        }
        else {
          iVar9 = strcmp(__s1,"dns");
          if (iVar9 == 0) {
            bVar21 = false;
            bVar4 = true;
            bVar5 = false;
            bVar6 = false;
            bVar7 = false;
          }
          else {
            iVar9 = strcmp(__s1,"vlan");
            bVar4 = iVar9 != 0;
            bVar21 = true;
            bVar5 = bVar4;
            bVar6 = bVar4;
            bVar7 = bVar4;
          }
        }
      }
    }
  }
  pcVar10 = (char *)mem_malloc(0x100000);
  if (pcVar10 == (char *)0x0) {
    local_70[0] = '{';
    local_70[1] = '}';
    local_6e = '\0';
    pcVar10 = local_70;
    iVar9 = 2;
    uVar16 = 4;
  }
  else {
    iVar9 = 2;
    pcVar10[2] = '\0';
    *pcVar10 = '{';
    pcVar10[1] = ' ';
    if ((bVar21) && (iVar19 = sq_file_get_jb(), iVar19 == 0)) {
      pcVar8 = "\"vlan_name\":\"L1234\",\"vlan_wans\":[{\"lab\":\"1\",\"v\":\"L1234\"}],";
      pcVar18 = pcVar10 + 2;
      do {
        pcVar17 = pcVar18;
        pcVar15 = pcVar8;
        uVar16 = *(undefined4 *)(pcVar15 + 4);
        uVar12 = *(undefined4 *)(pcVar15 + 8);
        *(undefined4 *)pcVar17 = *(undefined4 *)pcVar15;
        *(undefined4 *)(pcVar17 + 4) = uVar16;
        uVar16 = *(undefined4 *)(pcVar15 + 0xc);
        *(undefined4 *)(pcVar17 + 8) = uVar12;
        *(undefined4 *)(pcVar17 + 0xc) = uVar16;
        pcVar18 = pcVar17 + 0x10;
        pcVar8 = pcVar15 + 0x10;
      } while (pcVar15 + 0x10 != "\"L1234\"}],");
      uVar16 = *(undefined4 *)(pcVar15 + 0x14);
      cVar1 = pcVar15[0x1a];
      cVar2 = pcVar15[0x18];
      cVar3 = pcVar15[0x19];
      pcVar18[0] = '\"';
      pcVar18[1] = 'L';
      pcVar18[2] = '1';
      pcVar18[3] = '2';
      iVar9 = 0x3c;
      *(undefined4 *)(pcVar17 + 0x14) = uVar16;
      pcVar17[0x1a] = cVar1;
      pcVar17[0x18] = cVar2;
      pcVar17[0x19] = cVar3;
    }
    if (bVar4) {
      iVar19 = get_nvarms(base_network_nvarms_dns,pcVar10 + iVar9,0x100000 - iVar9);
      iVar9 = iVar9 + iVar19;
    }
    if (bVar6) {
      iVar19 = get_nvarms(base_network_nvarms_dhcp,pcVar10 + iVar9,0x100000 - iVar9);
      iVar9 = iVar9 + iVar19;
      if (!bVar7) {
        uVar16 = jhl_nv_get_def("lan_ipaddr");
        iVar19 = sprintf(pcVar10 + iVar9,"\"lan_ipaddr\":\"%s\",",uVar16);
        iVar9 = iVar9 + iVar19;
      }
    }
    if (bVar7) {
      iVar19 = get_nvarms(base_network_nvarms_lan,pcVar10 + iVar9,0x100000 - iVar9);
      iVar11 = sprintf(pcVar10 + iVar9 + iVar19,"\"vlanid\":\"%d\",",0);
      iVar11 = iVar9 + iVar19 + iVar11;
      iVar9 = sprintf(pcVar10 + iVar11,"\"vlanid2\":\"%d\",",0);
      iVar9 = iVar11 + iVar9;
      if (!bVar6) {
        uVar16 = jhl_nv_get_def("dhcp_start");
        uVar12 = jhl_nv_get_def("dhcp_end");
        uVar13 = jhl_nv_get_def("dhcp_gw");
        uVar14 = jhl_nv_get_def("dhcp_dns0");
        iVar19 = sprintf(pcVar10 + iVar9,
                         "\"dhcp_start\":\"%s\",\"dhcp_end\":\"%s\",\"dhcp_gw\":\"%s\",\"dhcp_dns0\":\"%s\","
                         ,uVar16,uVar12,uVar13,uVar14);
        iVar9 = iVar9 + iVar19;
      }
    }
    if (bVar5) {
      if (*(int *)(param_1 + 0x192c0) < 2) {
        iVar19 = iVar9 + 10;
        builtin_strncpy(pcVar10 + iVar9,"\"wans\":[],",0xb);
      }
      else {
        iVar19 = get_wan_nvarms(wan_parms,pcVar10 + iVar9,0x100000 - iVar9);
        iVar19 = iVar9 + iVar19;
      }
      if ((__s1 == (char *)0x0) || (iVar9 = strcmp(__s1,"wan"), iVar9 != 0)) {
        iVar9 = sprintf(pcVar10 + iVar19,"\"x86\":\"%d\",",0);
        iVar19 = iVar19 + iVar9;
      }
      iVar9 = sprintf(pcVar10 + iVar19,"\"qos\":\"%d\",\"enable_3g\":\"%d\",\"sys_type\":\"%d\",",1,
                      0,0);
      iVar20 = iVar19 + iVar9;
      iVar11 = get_client_info(&local_68,&local_48,param_1 + 0x19248);
      if (iVar11 == 0) {
        iVar20 = iVar20 + 0xd;
        builtin_strncpy(pcVar10 + iVar19 + iVar9,"\"compmac\":\"\",",0xe);
      }
      else {
        iVar9 = sprintf(pcVar10 + iVar20,"\"compmac\":\"%s\",",&local_68);
        iVar20 = iVar20 + iVar9;
      }
      iVar9 = iVar20 + 0x16;
      builtin_strncpy(pcVar10 + iVar20,"\"show_ifname_mem\":\"0\",",0x17);
    }
    builtin_strncpy(pcVar10 + iVar9 + -1,",\"fangyu_show\":1}",0x12);
    iVar9 = iVar9 + 0x10;
    uVar16 = 8;
  }
  httpd_cgi_ret(param_1,pcVar10,iVar9,uVar16);
  return;
}

