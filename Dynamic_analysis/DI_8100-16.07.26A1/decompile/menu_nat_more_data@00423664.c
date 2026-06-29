/* 
 * Function: menu_nat_more_data 
 * Address: 0x423664 
 * Callers: 0x4241a4(menu_nat_more_asp) 
 * Callees: 0x40f5f4(httpd_cgi_ret), 0x413330(mem_malloc), 0x4322b4(get_wans_data) 
 */

void menu_nat_more_data(undefined4 param_1)

{
  undefined4 *puVar1;
  char *pcVar2;
  int iVar3;
  undefined4 *puVar4;
  undefined4 uVar5;
  char *__s1;
  int iVar6;
  undefined1 *puVar7;
  int iVar8;
  char local_30 [2];
  char local_2e;
  
  puVar1 = (undefined4 *)mem_malloc(0x19000);
  if (puVar1 != (undefined4 *)0x0) {
    pcVar2 = (char *)nvram_get("nat_list_more");
    iVar8 = 0;
    *puVar1 = 0x6177227b;
    puVar1[1] = 0x3a22736e;
    *(undefined1 *)(puVar1 + 2) = 0;
    iVar3 = get_wans_data(puVar1 + 2,0x18ff8);
    puVar4 = (undefined4 *)((int)puVar1 + iVar3 + 8);
    iVar3 = iVar3 + 0x12;
    *puVar4 = 0x7076222c;
    puVar4[1] = 0x3a22736e;
    *(undefined1 *)((int)puVar4 + 10) = 0;
    *(undefined1 *)(puVar4 + 2) = 0x5b;
    *(undefined1 *)((int)puVar4 + 9) = 0x20;
    do {
      uVar5 = jhl_vpnget("vpn_proto",iVar8);
      __s1 = (char *)nvram_get(uVar5);
      if ((__s1 == (char *)0x0) || (iVar6 = strcmp(__s1,"off"), iVar6 != 0)) {
        iVar6 = sprintf((char *)((int)puVar1 + iVar3),"{\"iface\":%d},",iVar8);
        iVar3 = iVar3 + iVar6;
      }
      iVar8 = iVar8 + 1;
    } while (iVar8 < 0x14);
    puVar7 = (undefined1 *)((int)puVar1 + iVar3 + -1);
    puVar7[1] = 0;
    *puVar7 = 0x5d;
    if ((pcVar2 == (char *)0x0) || (*pcVar2 == '\0')) {
      pcVar2 = "";
    }
    iVar8 = sprintf((char *)((int)puVar1 + iVar3),",\"nat_list_more\":\"%s\"",pcVar2);
    puVar7 = (undefined1 *)((int)puVar1 + iVar3 + iVar8);
    *puVar7 = 0x7d;
    puVar7[1] = 0;
    httpd_cgi_ret(param_1,puVar1,iVar3 + iVar8 + 1,8);
    return;
  }
  local_30[0] = '{';
  local_30[1] = '}';
  local_2e = '\0';
  httpd_cgi_ret(param_1,local_30,2,4);
  return;
}

