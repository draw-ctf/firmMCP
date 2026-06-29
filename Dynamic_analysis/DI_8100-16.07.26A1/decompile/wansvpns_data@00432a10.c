/* 
 * Function: wansvpns_data 
 * Address: 0x432a10 
 * Callers:  
 * Callees: 0x40f5f4(httpd_cgi_ret), 0x413330(mem_malloc), 0x4322b4(get_wans_data) 
 */

void wansvpns_data(undefined4 param_1)

{
  undefined4 *puVar1;
  int iVar2;
  undefined4 *puVar3;
  undefined4 uVar4;
  char *__s1;
  int iVar5;
  undefined1 *puVar6;
  int iVar7;
  char local_28 [2];
  char local_26;
  
  puVar1 = (undefined4 *)mem_malloc(0x100000);
  if (puVar1 == (undefined4 *)0x0) {
    local_28[0] = '{';
    local_28[1] = '}';
    local_26 = '\0';
    httpd_cgi_ret(param_1,local_28,2,4);
    return;
  }
  *puVar1 = 0x6177227b;
  puVar1[1] = 0x3a22736e;
  *(undefined1 *)(puVar1 + 2) = 0;
  iVar2 = get_wans_data(puVar1 + 2,0xffff8);
  puVar3 = (undefined4 *)((int)puVar1 + iVar2 + 8);
  *puVar3 = 0x7076222c;
  puVar3[1] = 0x3a22736e;
  *(undefined1 *)((int)puVar3 + 10) = 0;
  *(undefined1 *)(puVar3 + 2) = 0x5b;
  *(undefined1 *)((int)puVar3 + 9) = 0x20;
  iVar2 = iVar2 + 0x12;
  iVar7 = 0;
  do {
    uVar4 = jhl_vpnget("vpn_proto",iVar7);
    __s1 = (char *)nvram_get(uVar4);
    if (__s1 == (char *)0x0) {
LAB_00432b3c:
      iVar5 = sprintf((char *)((int)puVar1 + iVar2),"{\"iface\":%d},",iVar7);
      iVar2 = iVar2 + iVar5;
    }
    else {
      iVar5 = strcmp(__s1,"off");
      if (iVar5 != 0) goto LAB_00432b3c;
    }
    iVar7 = iVar7 + 1;
    if (0x13 < iVar7) {
      puVar6 = (undefined1 *)((int)puVar1 + iVar2 + -1);
      puVar6[2] = 0;
      *puVar6 = 0x5d;
      puVar6[1] = 0x7d;
      httpd_cgi_ret(param_1,puVar1,iVar2 + 1,8);
      return;
    }
  } while( true );
}

