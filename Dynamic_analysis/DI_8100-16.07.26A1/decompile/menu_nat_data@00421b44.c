/* 
 * Function: menu_nat_data 
 * Address: 0x421b44 
 * Callers: 0x4221bc(menu_nat_asp) 
 * Callees: 0x40f5f4(httpd_cgi_ret), 0x413330(mem_malloc), 0x4322b4(get_wans_data) 
 */

void menu_nat_data(undefined4 param_1)

{
  undefined4 *puVar1;
  char *pcVar2;
  int iVar3;
  int iVar4;
  undefined1 *puVar5;
  char local_20 [2];
  char local_1e;
  
  puVar1 = (undefined4 *)mem_malloc(0x19000);
  if (puVar1 != (undefined4 *)0x0) {
    pcVar2 = (char *)nvram_get("nat_list_onebyone");
    *puVar1 = 0x6177227b;
    puVar1[1] = 0x3a22736e;
    *(undefined1 *)(puVar1 + 2) = 0;
    iVar3 = get_wans_data(puVar1 + 2,0x18ff8);
    if ((pcVar2 == (char *)0x0) || (*pcVar2 == '\0')) {
      pcVar2 = "";
    }
    iVar4 = sprintf((char *)((int)puVar1 + iVar3 + 8),",\"nat_list_onebyone\":\"%s\"",pcVar2);
    iVar4 = iVar3 + 8 + iVar4;
    puVar5 = (undefined1 *)((int)puVar1 + iVar4);
    *puVar5 = 0x7d;
    puVar5[1] = 0;
    httpd_cgi_ret(param_1,puVar1,iVar4 + 1,8);
    return;
  }
  local_1e = '\0';
  local_20[0] = '{';
  local_20[1] = '}';
  httpd_cgi_ret(param_1,local_20,2,4);
  return;
}

