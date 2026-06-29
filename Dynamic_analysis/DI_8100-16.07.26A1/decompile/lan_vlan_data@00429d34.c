/* 
 * Function: lan_vlan_data 
 * Address: 0x429d34 
 * Callers:  
 * Callees: 0x40f5f4(httpd_cgi_ret) 
 */

void lan_vlan_data(undefined4 param_1)

{
  int iVar1;
  int iVar2;
  char acStack_250 [504];
  char acStack_58 [64];
  
  memset(acStack_250,0,500);
  memset(acStack_58,0,0x40);
  iVar1 = get_lans_num();
  iVar2 = nvram_get("lan_vlan");
  if (iVar2 == 0) {
    iVar2 = iVar1;
    if (0 < iVar1) {
      do {
        iVar2 = iVar2 + -1;
        strcat(acStack_58,"1|");
      } while (iVar2 != 0);
    }
    iVar1 = sprintf(acStack_250,"{\"lan_num\":\"%d\",\"lan_vlan\":\"%s\"}",iVar1,acStack_58);
    httpd_cgi_ret(param_1,acStack_250,iVar1,4);
    return;
  }
  iVar1 = sprintf(acStack_250,"{\"lan_num\":\"%d\",\"lan_vlan\":\"%s\"}",iVar1,iVar2);
  httpd_cgi_ret(param_1,acStack_250,iVar1,4);
  return;
}

