/* 
 * Function: qos_data 
 * Address: 0x42f880 
 * Callers:  
 * Callees: 0x40f5f4(httpd_cgi_ret), 0x413330(mem_malloc) 
 */

void qos_data(undefined4 param_1)

{
  undefined4 *puVar1;
  int iVar2;
  undefined4 uVar3;
  char *pcVar4;
  char *__s1;
  int iVar5;
  undefined1 *puVar6;
  undefined1 *puVar7;
  undefined1 *puVar8;
  undefined4 uVar9;
  int iVar10;
  int iVar11;
  char local_30 [2];
  char local_2e;
  
  puVar1 = (undefined4 *)mem_malloc(0x100000);
  if (puVar1 == (undefined4 *)0x0) {
    local_30[0] = '{';
    local_30[1] = '}';
    local_2e = '\0';
    httpd_cgi_ret(param_1,local_30,2,4);
    return;
  }
  iVar11 = 9;
  iVar10 = 0;
  iVar2 = sq_file_get_max_wan();
  *puVar1 = 0x6177227b;
  puVar1[1] = 0x3a22736e;
  *(undefined1 *)(puVar1 + 2) = 0x22;
  *(undefined1 *)((int)puVar1 + 9) = 0;
  if (0 < iVar2) {
    do {
      while( true ) {
        uVar3 = jhl_nvget("wan_ifname",iVar10);
        pcVar4 = (char *)nvram_get(uVar3);
        if (pcVar4 == (char *)0x0) {
          pcVar4 = "";
        }
        if (*pcVar4 == '\0') goto LAB_0042fa50;
        uVar3 = jhl_nvget("wan_down",iVar10);
        __s1 = (char *)nvram_get(uVar3);
        if (((__s1 == (char *)0x0) || (iVar5 = strcmp(__s1,"1"), iVar5 != 0)) &&
           (iVar5 = jhl_iface_link_up_check(pcVar4,iVar10), iVar5 == 0)) break;
        iVar10 = iVar10 + 1;
        if (iVar2 <= iVar10) goto LAB_0042fa50;
      }
      uVar3 = jhl_nvget("qos_dk",iVar10);
      pcVar4 = (char *)nvram_get(uVar3);
      if ((pcVar4 == (char *)0x0) || (*pcVar4 == '\0')) {
        pcVar4 = "on|hi|0|0|75|85|1000|2000|5|10|4|1500|8|16";
      }
      iVar5 = sprintf((char *)((int)puVar1 + iVar11),"%d|%s<",iVar10,pcVar4);
      iVar10 = iVar10 + 1;
      iVar11 = iVar11 + iVar5;
    } while (iVar10 < iVar2);
  }
LAB_0042fa50:
  iVar2 = 0;
  do {
    uVar3 = jhl_vpnget("vpn_proto",iVar2);
    pcVar4 = (char *)nvram_get(uVar3);
    if ((pcVar4 == (char *)0x0) || (iVar10 = strcmp(pcVar4,"off"), iVar10 != 0)) {
      uVar3 = jhl_vpnget("vpnqos_dk",iVar2);
      pcVar4 = (char *)nvram_get(uVar3);
      if ((pcVar4 == (char *)0x0) || (*pcVar4 == '\0')) {
        pcVar4 = "on|hi|0|0|75|85|1000|2000|5|10|4|1500|8|16";
      }
      iVar10 = sprintf((char *)((int)puVar1 + iVar11),"%d|%s<",iVar2 + 100,pcVar4);
      iVar11 = iVar11 + iVar10;
    }
    iVar2 = iVar2 + 1;
  } while (iVar2 < 0x14);
  puVar6 = (undefined1 *)nvram_get(&DAT_0058287c);
  if (puVar6 == (undefined1 *)0x0) {
    puVar6 = &DAT_00580d1c;
  }
  uVar3 = jhl_nv_get_def("qosDns");
  puVar7 = (undefined1 *)nvram_get("qosProt");
  if (puVar7 == (undefined1 *)0x0) {
    puVar7 = &DAT_00580d1c;
  }
  puVar8 = (undefined1 *)nvram_get("qosInip");
  if (puVar8 == (undefined1 *)0x0) {
    puVar8 = &DAT_00580d1c;
  }
  uVar9 = jhl_nv_get_def("qos_tmctl_en");
  iVar2 = sprintf((char *)((int)puVar1 + iVar11),
                  "\",\"fip\":\"%s\",\"dns\":\"%s\",\"prot\":\"%s\",\"inip\":\"%s\",\"qos_tm_ctl\":\"%s\"}"
                  ,puVar6,uVar3,puVar7,puVar8,uVar9);
  httpd_cgi_ret(param_1,puVar1,iVar11 + iVar2,8);
  return;
}

