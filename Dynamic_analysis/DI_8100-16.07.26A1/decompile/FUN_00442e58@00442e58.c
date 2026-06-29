/* 
 * Function: FUN_00442e58 
 * Address: 0x442e58 
 * Callers:  
 * Callees: 0x40cca0(httpd_get_parm), 0x40f5f4(httpd_cgi_ret), 0x42b73c(jhl_gl_reboot_timer) 
 */

void FUN_00442e58(undefined4 param_1)

{
  bool bVar1;
  int iVar2;
  char *pcVar3;
  char *pcVar4;
  int iVar5;
  int iVar6;
  undefined4 uVar7;
  int *piVar8;
  int iVar9;
  int iVar10;
  char local_558 [4];
  char local_554 [4];
  char local_550 [4];
  uint local_54c;
  char local_548 [496];
  char acStack_358 [128];
  char acStack_2d8 [128];
  char acStack_258 [256];
  char acStack_158 [256];
  int local_58 [12];
  
  iVar2 = httpd_get_parm(param_1,"wan_num");
  pcVar3 = (char *)nvram_get("wan_ifname");
  local_58[10] = nvram_get("vlan1hwname");
  local_558[0] = '/';
  local_558[1] = 'u';
  local_558[2] = 'p';
  local_558[3] = 'g';
  local_548[0] = 'm';
  local_548[1] = '\0';
  local_554[0] = 'r';
  local_554[1] = 'a';
  local_554[2] = 'd';
  local_554[3] = 'e';
  local_550[0] = '_';
  local_550[1] = 'i';
  local_550[2] = 'n';
  local_550[3] = 'f';
  local_54c._0_1_ = 'o';
  local_54c._1_1_ = '.';
  local_54c._2_1_ = 'h';
  local_54c._3_1_ = 't';
  pcVar4 = (char *)nvram_get("vlan1ports");
  iVar5 = strcmp(pcVar3,"vlan1");
  if ((((iVar5 != 0) || (pcVar4 == (char *)0x0)) || (*pcVar4 == '\0')) || (iVar2 == 0)) {
    local_558[0] = '/';
    local_558[1] = 'w';
    local_558[2] = 'a';
    local_558[3] = 'n';
    local_554[0] = 's';
    local_554[1] = 's';
    local_554[2] = 'e';
    local_554[3] = 't';
    local_550[0] = '.';
    local_550[1] = 'h';
    local_550[2] = 't';
    local_550[3] = 'm';
    local_54c = local_54c & 0xffffff00;
    httpd_cgi_ret(param_1,local_558,0,2);
    return;
  }
  iVar5 = 0;
  iVar2 = J_atoi(iVar2);
  local_58[0] = 0;
  local_58[1] = 0;
  local_58[2] = 0;
  local_58[3] = 0;
  local_58[4] = 0;
  local_58[5] = 0;
  local_58[6] = 0;
  local_58[7] = 0;
  local_58[8] = 0;
  local_58[9] = 0;
  local_58[0] = J_atoi(pcVar4);
  if (4 < iVar2) {
    iVar2 = 4;
  }
  if ((local_58[0] != 0) && (local_58[0] != 4)) {
    nvram_set("vlan1ports",&DAT_005846b8);
    local_58[0] = 0;
  }
  iVar10 = 1;
  if (local_58[0] == 0) {
    if (1 < iVar2) {
      piVar8 = local_58;
      do {
        piVar8 = piVar8 + 1;
        *piVar8 = iVar10;
        iVar10 = iVar10 + 1;
      } while (iVar10 < iVar2);
    }
  }
  else {
    piVar8 = local_58;
    if (1 < iVar2) {
      do {
        piVar8 = piVar8 + 1;
        iVar9 = 4 - iVar10;
        iVar10 = iVar10 + 1;
        *piVar8 = iVar9;
      } while (iVar10 < iVar2);
    }
  }
  iVar10 = 0;
  do {
    iVar9 = 0;
    if (iVar2 < 1) {
      bVar1 = 0 < iVar2;
LAB_004433f0:
      if (!bVar1) goto LAB_004430c8;
    }
    else {
      piVar8 = local_58;
      do {
        iVar6 = *piVar8;
        piVar8 = piVar8 + 1;
        if (iVar6 == iVar10) {
          bVar1 = iVar9 < iVar2;
          goto LAB_004433f0;
        }
        iVar9 = iVar9 + 1;
      } while (iVar9 < iVar2);
LAB_004430c8:
      iVar9 = sprintf(acStack_258 + iVar5,"%d ",iVar10);
      iVar5 = iVar5 + iVar9;
    }
    iVar10 = iVar10 + 1;
    if (4 < iVar10) {
      acStack_258[iVar5 + 2] = '\0';
      acStack_258[iVar5] = '5';
      acStack_258[iVar5 + 1] = '*';
      nvram_set("vlan0ports",acStack_258);
      puts(" 2");
      if (iVar2 >= 1) {
        iVar5 = 0;
        do {
          iVar10 = iVar5 + 1;
          sprintf(acStack_158,"vlan%dports",iVar10);
          sprintf(acStack_258,"%d 5",local_58[iVar5]);
          nvram_set(acStack_158,acStack_258);
          sprintf(acStack_158,"vlan%dhwname",iVar10);
          nvram_set(acStack_158,local_58[10]);
          sprintf(acStack_358,"vlan%d",iVar10);
          sprintf(acStack_2d8,"wan%d_ifname",iVar5);
          nvram_set(acStack_2d8,acStack_358);
          uVar7 = jhl_nvget("mac_wan",iVar5);
          pcVar3 = (char *)nvram_get(uVar7);
          if ((pcVar3 == (char *)0x0) || (*pcVar3 == '\0')) {
            uVar7 = jhl_nvget("mac_wan",iVar5);
            nvram_set(uVar7,(&wan_macs)[iVar5]);
          }
          iVar5 = iVar10;
        } while (iVar10 < iVar2);
      }
      if (iVar2 < 4) {
        do {
          iVar5 = iVar2 + 1;
          sprintf(acStack_158,"vlan%dports",iVar5);
          nvram_unset(acStack_158);
          sprintf(acStack_158,"vlan%dhwname",iVar5);
          nvram_unset(acStack_158);
          sprintf(acStack_2d8,"wan%d_ifname",iVar2);
          nvram_unset(acStack_2d8);
          iVar2 = iVar5;
        } while (iVar5 < 4);
      }
      jhl_parm_commit_real();
      jhl_gl_reboot_timer(2000);
      httpd_cgi_ret(param_1,local_558,0,2);
      return;
    }
  } while( true );
}

