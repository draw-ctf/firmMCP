/* 
 * Function: ping_asp 
 * Address: 0x42ed4c 
 * Callers:  
 * Callees: 0x40cca0(httpd_get_parm), 0x40f5f4(httpd_cgi_ret), 0x42eb1c(ping_data) 
 */

undefined4 ping_asp(undefined4 param_1)

{
  char *pcVar1;
  undefined4 uVar2;
  undefined4 uVar3;
  char *pcVar4;
  char *pcVar5;
  int iVar6;
  char **ppcVar7;
  char *local_b0 [4];
  undefined4 local_a0;
  undefined *local_9c;
  char *local_98;
  char acStack_88 [104];
  undefined4 local_20 [2];
  
  pcVar1 = (char *)httpd_get_parm(param_1,"addr");
  uVar2 = httpd_get_parm(param_1,"count");
  uVar3 = httpd_get_parm(param_1,&DAT_0058274c);
  pcVar4 = (char *)httpd_get_parm(param_1,&DAT_00580534);
  pcVar5 = (char *)httpd_get_parm(param_1,&DAT_0057e6f4);
  if ((((pcVar5 != (char *)0x0) && (iVar6 = strcmp(pcVar5,"stop"), iVar6 == 0)) &&
      (iVar6 = httpd_get_parm(param_1,&DAT_005826f0), iVar6 != 0)) &&
     (iVar6 = J_atoi(iVar6), 0 < iVar6)) {
    kill(iVar6,0xf);
    uVar2 = ping_data(param_1);
    return uVar2;
  }
  pcVar5 = (char *)0x0;
  if ((pcVar4 != (char *)0x0) && (*pcVar4 != '\0')) {
    iVar6 = memcmp(pcVar4,&PTR_DAT_00582754,3);
    if (iVar6 == 0) {
      iVar6 = atoi(pcVar4 + 3);
      pcVar4 = (char *)jhl_nvget("wan_name",iVar6 + -1);
    }
    else {
      iVar6 = strcmp(pcVar4,(char *)&PTR_DAT_00582758);
      if (iVar6 == 0) {
        pcVar4 = "lan_ifname";
      }
      else {
        iVar6 = memcmp(pcVar4,&DAT_00580998,3);
        if (iVar6 != 0) {
          iVar6 = strcmp(pcVar4,"3G");
          pcVar5 = (char *)0x0;
          if (iVar6 != 0) {
            pcVar5 = pcVar4;
          }
          goto LAB_0042eeb4;
        }
        iVar6 = atoi(pcVar4 + 3);
        pcVar4 = (char *)jhl_vpnget("vpn_link",iVar6 + -1);
      }
    }
    pcVar5 = (char *)nvram_get(pcVar4);
    if (pcVar5 == (char *)0x0) {
      pcVar5 = "";
    }
  }
LAB_0042eeb4:
  iVar6 = 9;
  ppcVar7 = local_b0;
  do {
    iVar6 = iVar6 + -1;
    *ppcVar7 = (char *)0x0;
    ppcVar7 = ppcVar7 + 1;
  } while (-1 < iVar6);
  local_b0[0] = "ping";
  local_b0[1] = &DAT_00582760;
  local_b0[3] = &DAT_00582764;
  iVar6 = 5;
  if (pcVar5 != (char *)0x0) {
    iVar6 = 7;
    local_9c = &DAT_00582768;
    local_98 = pcVar5;
  }
  local_b0[iVar6] = pcVar1;
  local_20[0] = 0;
  local_b0[2] = (char *)uVar2;
  local_a0 = uVar3;
  _eval_nowait_file(local_b0,">>/tmp/ping",0,local_20);
  iVar6 = sprintf(acStack_88,"{\"ret\":\"0\",\"msg\":\"ping...\",\"pid\":\"%d\"}",local_20[0]);
  httpd_cgi_ret(param_1,acStack_88,iVar6,4);
  return 0;
}

