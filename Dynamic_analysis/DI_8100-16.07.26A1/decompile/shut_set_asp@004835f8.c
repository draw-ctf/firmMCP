/* 
 * Function: shut_set_asp 
 * Address: 0x4835f8 
 * Callers:  
 * Callees: 0x40cca0(httpd_get_parm), 0x40f5f4(httpd_cgi_ret), 0x41bb60(lan_webset), 0x41c430(wan_webset), 0x41eac4(base_time_webset), 0x42b6a4(jhl_gl_reset_timer), 0x42b73c(jhl_gl_reboot_timer), 0x42b92c(resmsg_get), 0x42b95c(save_variables) 
 */

void shut_set_asp(undefined4 param_1)

{
  undefined4 *puVar1;
  char *pcVar2;
  char *pcVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  undefined4 uVar7;
  undefined4 uVar8;
  undefined4 uVar9;
  undefined4 *puVar10;
  int iVar11;
  code *pcVar12;
  char local_418 [4];
  undefined4 local_414 [3];
  undefined4 uStack_408;
  char acStack_404 [1004];
  
  pcVar2 = (char *)httpd_get_parm(param_1,"vlan_name");
  iVar11 = 0;
  if (pcVar2 != (char *)0x0) {
    pcVar3 = (char *)nvram_get("vlan_name");
    if (pcVar3 == (char *)0x0) {
      pcVar3 = "";
    }
    iVar4 = strcmp(pcVar3,pcVar2);
    if (iVar4 != 0) {
      iVar11 = 2;
    }
    nvram_set("vlan_name",pcVar2);
  }
  iVar4 = save_variables(param_1,0);
  if (iVar4 == 0) {
    uVar7 = resmsg_get();
    iVar11 = sprintf(local_418,"{ret:1,msg:\'%s\'}",uVar7);
  }
  else {
    iVar4 = httpd_get_parm(param_1,"lan_ipaddr");
    if (iVar4 != 0) {
      iVar5 = httpd_get_parm(param_1,"lan_netmask");
      if (iVar5 == 0) {
        iVar5 = jhl_nv_get_def("lan_netmask");
      }
      iVar5 = check_ip_mask_valid(iVar4,iVar5);
      if (iVar5 != 0) {
        puVar1 = &DAT_0058dc34;
        pcVar2 = local_418;
        do {
          pcVar3 = pcVar2;
          puVar10 = puVar1;
          uVar7 = puVar10[1];
          uVar8 = puVar10[2];
          uVar9 = puVar10[3];
          *(undefined4 *)pcVar3 = *puVar10;
          *(undefined4 *)(pcVar3 + 4) = uVar7;
          *(undefined4 *)(pcVar3 + 8) = uVar8;
          *(undefined4 *)(pcVar3 + 0xc) = uVar9;
          pcVar2 = pcVar3 + 0x10;
          puVar1 = puVar10 + 4;
        } while (puVar10 + 4 != &DAT_0058dc54);
        pcVar3[0x14] = *(char *)(puVar10 + 5);
        pcVar2[0] = -0x49;
        pcVar2[1] = '!';
        pcVar2[2] = '\'';
        pcVar2[3] = '}';
        httpd_cgi_ret(param_1,local_418,0x24,4);
        return;
      }
      iVar4 = check_lanip_in_wans(iVar4);
      if (iVar4 != 0) {
        puVar1 = &DAT_0058cd68;
        pcVar2 = local_418;
        do {
          pcVar3 = pcVar2;
          puVar10 = puVar1;
          uVar7 = puVar10[1];
          uVar8 = puVar10[2];
          uVar9 = puVar10[3];
          *(undefined4 *)pcVar3 = *puVar10;
          *(undefined4 *)(pcVar3 + 4) = uVar7;
          *(undefined4 *)(pcVar3 + 8) = uVar8;
          *(undefined4 *)(pcVar3 + 0xc) = uVar9;
          pcVar2 = pcVar3 + 0x10;
          puVar1 = puVar10 + 4;
        } while (puVar10 + 4 != (undefined4 *)&UNK_0058cd98);
        pcVar3[0x12] = *(char *)((int)puVar10 + 0x12);
        pcVar2[0] = '\'';
        pcVar2[1] = '}';
        httpd_cgi_ret(param_1,local_418,0x32,4);
        return;
      }
      nvram_get("lan_ipaddr");
    }
    iVar4 = base_time_webset(param_1);
    iVar5 = lan_webset(param_1);
    iVar6 = wan_webset(param_1);
    if ((iVar4 + iVar5 + iVar6 != 0) || (iVar11 != 0)) {
      jhl_parm_commit();
      if (iVar11 == 2) {
        pcVar12 = jhl_gl_reboot_timer;
        uVar7 = 1000;
      }
      else {
        pcVar12 = jhl_gl_reset_timer;
        uVar7 = 100;
      }
      (*pcVar12)(uVar7);
    }
    uVar7 = nvram_get("lan_ipaddr");
    uVar8 = nvram_get("http_lanport");
    iVar11 = sprintf(local_418,"{ret:%d,msg:\'ok\',lan_ipaddr:\'%s:%s\'}",iVar11,uVar7,uVar8);
  }
  httpd_cgi_ret(param_1,local_418,iVar11,4);
  return;
}

