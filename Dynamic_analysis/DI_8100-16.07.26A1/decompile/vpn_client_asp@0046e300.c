/* 
 * Function: vpn_client_asp 
 * Address: 0x46e300 
 * Callers:  
 * Callees: 0x40cca0(httpd_get_parm), 0x4318f0(qos_parm_apply), 0x46e188(vpn_client_data) 
 */

void vpn_client_asp(undefined4 param_1)

{
  char cVar1;
  char *pcVar2;
  char *pcVar3;
  int iVar4;
  int iVar5;
  undefined4 uVar6;
  int iVar7;
  char *pcVar8;
  char *__s1;
  undefined4 *puVar9;
  int iVar10;
  char *__s2;
  char *pcVar11;
  char local_c8e8 [51200];
  undefined4 local_e8;
  undefined4 local_e4;
  undefined4 local_e0;
  undefined4 local_dc;
  undefined4 local_d8;
  undefined4 local_d0 [40];
  int local_30;
  char *local_2c;
  
  pcVar11 = local_c8e8;
  local_d8 = 0;
  local_e8 = 0;
  local_e4 = 0;
  local_e0 = 0;
  local_dc = 0;
  pcVar3 = (char *)httpd_get_parm(param_1,"wans_str");
  if (pcVar3 != (char *)0x0) {
    strncpy(pcVar11,pcVar3,0xc800);
    pcVar8 = (char *)0x0;
    pcVar3 = pcVar11;
    while (local_c8e8[0] != '\0') {
      if (local_c8e8[0] == '{') {
        *pcVar3 = '\0';
        pcVar8 = pcVar3 + 1;
        local_c8e8[0] = *pcVar8;
      }
      else if (local_c8e8[0] == '}') {
        *pcVar3 = '\0';
        if (pcVar8 != (char *)0x0) {
          local_30 = 0;
          iVar4 = J_atoi(pcVar11);
          iVar5 = split_string(pcVar8,0x2c,local_d0,0x28);
          local_2c = (char *)0x0;
          pcVar11 = (char *)0x0;
          iVar10 = 0;
          if (0 < iVar5) {
            puVar9 = local_d0;
            do {
              __s1 = (char *)*puVar9;
              cVar1 = *__s1;
              pcVar8 = __s1;
              while (pcVar2 = pcVar11, cVar1 != '\0') {
                __s2 = pcVar8 + 1;
                if (cVar1 == ';') {
                  *pcVar8 = '\0';
                  if ((__s2 != (char *)0x0) &&
                     (iVar7 = strcmp(__s1,"vpnqos_dk"), pcVar2 = __s2, iVar7 != 0)) {
                    uVar6 = jhl_vpnget(__s1,iVar4);
                    pcVar8 = (char *)nvram_get(uVar6);
                    if ((pcVar8 == (char *)0x0) ||
                       (iVar7 = strcmp(pcVar8,__s2), pcVar2 = pcVar11, iVar7 != 0)) {
                      local_30 = 1;
                      iVar7 = strcmp(__s1,"vpn_proto");
                      if (iVar7 == 0) {
                        local_2c = __s2;
                        pcVar2 = pcVar11;
                      }
                      else {
                        uVar6 = jhl_vpnget(__s1,iVar4);
                        nvram_set(uVar6,__s2);
                        pcVar2 = pcVar11;
                      }
                    }
                  }
                  break;
                }
                pcVar8 = pcVar8 + 1;
                cVar1 = *pcVar8;
              }
              pcVar11 = pcVar2;
              puVar9 = puVar9 + 1;
              iVar10 = iVar10 + 1;
            } while (iVar10 < iVar5);
            if (pcVar11 != (char *)0x0) {
              qos_parm_apply(iVar4 + 100,pcVar11,1);
            }
            if (local_30 != 0) {
              if (local_2c == (char *)0x0) {
                jhl_vpnclient_stop(iVar4);
              }
              else {
                jhl_vpnclient_stop(iVar4);
                uVar6 = jhl_vpnget("vpn_proto",iVar4);
                nvram_set(uVar6,local_2c);
              }
              jhl_vpnclient_start_self(iVar4);
            }
          }
        }
        local_c8e8[0] = pcVar3[1];
        pcVar8 = (char *)0x0;
        pcVar11 = pcVar3 + 1;
      }
      else {
        local_c8e8[0] = pcVar3[1];
      }
      pcVar3 = pcVar3 + 1;
    }
  }
  jhl_parm_commit();
  vpn_client_data(param_1);
  return;
}

