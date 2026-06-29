/* 
 * Function: lan_vlan_asp 
 * Address: 0x429ea8 
 * Callers:  
 * Callees: 0x40cca0(httpd_get_parm), 0x40f5f4(httpd_cgi_ret) 
 */

void lan_vlan_asp(undefined4 param_1)

{
  int iVar1;
  char *__s;
  int iVar2;
  int iVar3;
  undefined4 *puVar4;
  int iVar5;
  char acStack_478 [504];
  char local_280 [504];
  undefined4 local_88 [8];
  char acStack_68 [64];
  
  iVar1 = get_lans_num();
  memset(local_280,0,500);
  iVar5 = 0;
  __s = (char *)httpd_get_parm(param_1,"lan_vlan");
  puts(__s);
  if ((__s == (char *)0x0) && (__s = acStack_68, 0 < iVar1)) {
    iVar2 = 0;
    do {
      iVar2 = iVar2 + 1;
      strcat(__s,"1|");
    } while (iVar2 < iVar1);
  }
  iVar2 = split_string(__s,0x7c,local_88,5);
  if ((iVar1 <= iVar2) && (0 < iVar1)) {
    puVar4 = local_88;
    iVar2 = iVar1;
    do {
      iVar3 = sprintf(local_280 + iVar5,"%s|",*puVar4);
      iVar2 = iVar2 + -1;
      iVar5 = iVar5 + iVar3;
      puVar4 = puVar4 + 1;
    } while (iVar2 != 0);
  }
  if ((local_280[0] == '\0') && (iVar5 = iVar1, 0 < iVar1)) {
    do {
      iVar5 = iVar5 + -1;
      strcat(local_280,"1|");
    } while (iVar5 != 0);
  }
  nvram_set("lan_vlan",local_280);
  jhl_parm_commit();
  iVar1 = sprintf(acStack_478,"{\"lan_num\":\"%d\",\"lan_vlan\":\"%s\",\"reboot\":\"1\"}",iVar1,
                  local_280);
  httpd_cgi_ret(param_1,acStack_478,iVar1,4);
  return;
}

