/* 
 * Function: dns_tebie_data 
 * Address: 0x45cd80 
 * Callers: 0x45de08(dns_tebie_asp) 
 * Callees: 0x40f5f4(httpd_cgi_ret), 0x4322b4(get_wans_data) 
 */

/* WARNING: Type propagation algorithm not settling */

void dns_tebie_data(undefined4 param_1)

{
  char *pcVar1;
  int iVar2;
  int iVar3;
  undefined4 uVar4;
  int iVar5;
  char cStack_19021;
  undefined4 uStack_19020;
  undefined4 uStack_1901c;
  undefined1 auStack_19018 [102392];
  
  pcVar1 = (char *)nvram_get("dnsTb");
  if (pcVar1 == (char *)0x0) {
    pcVar1 = " ";
  }
  iVar2 = sprintf((char *)&uStack_19020,"{\"all\":\"%s\",\"wans\":",pcVar1);
  iVar3 = get_wans_data((int)&uStack_19020 + iVar2,0x19000 - iVar2);
  iVar2 = iVar2 + iVar3;
  *(undefined4 *)((int)&uStack_19020 + iVar2) = 0x7076222c;
  *(undefined4 *)(auStack_19018 + iVar2 + -4) = 0x3a22736e;
  auStack_19018[iVar2 + 2] = 0;
  auStack_19018[iVar2] = 0x5b;
  auStack_19018[iVar2 + 1] = 0x20;
  iVar2 = iVar2 + 10;
  iVar3 = 0;
  do {
    uVar4 = jhl_vpnget("vpn_proto",iVar3);
    pcVar1 = (char *)nvram_get(uVar4);
    if (pcVar1 == (char *)0x0) {
LAB_0045cec0:
      iVar5 = sprintf((char *)((int)&uStack_19020 + iVar2),"{\"iface\":%d},",iVar3);
      iVar2 = iVar2 + iVar5;
    }
    else {
      iVar5 = strcmp(pcVar1,"off");
      if (iVar5 != 0) goto LAB_0045cec0;
    }
    iVar3 = iVar3 + 1;
    if (0x13 < iVar3) {
      *(undefined1 *)((int)&uStack_19020 + iVar2) = 0;
      *(undefined1 *)((int)&uStack_19020 + iVar2 + -1) = 0x5d;
      *(undefined1 *)((int)&uStack_19020 + iVar2) = 0x7d;
      *(undefined1 *)((int)&uStack_19020 + iVar2 + 1U) = 0;
      httpd_cgi_ret(param_1,&uStack_19020,iVar2 + 1,4);
      return;
    }
  } while( true );
}

