/* 
 * Function: wl_wds_apscan_data 
 * Address: 0x47d338 
 * Callers: 0x47d460(FUN_0047d460) 
 * Callees: 0x40f5f4(httpd_cgi_ret), 0x413330(mem_malloc), 0x47cee8(get_site_survey_info) 
 */

void wl_wds_apscan_data(int param_1)

{
  undefined4 *puVar1;
  int iVar2;
  char *pcVar3;
  char local_18 [2];
  char local_16;
  
  puVar1 = (undefined4 *)mem_malloc(0x100000);
  if (puVar1 != (undefined4 *)0x0) {
    *puVar1 = 0x73696c7b;
    puVar1[1] = 0x273a74;
    iVar2 = get_site_survey_info((int)puVar1 + 7,0xffff9);
    pcVar3 = (char *)((int)puVar1 + iVar2 + 7);
    pcVar3[2] = '\0';
    pcVar3[1] = '}';
    *pcVar3 = '\'';
    *(uint *)(param_1 + 0x14) = *(uint *)(param_1 + 0x14) | 0x8000;
    httpd_cgi_ret(param_1,puVar1,iVar2 + 9,8);
    return;
  }
  local_16 = '\0';
  local_18[0] = '{';
  local_18[1] = '}';
  httpd_cgi_ret(param_1,local_18,2,4);
  return;
}

