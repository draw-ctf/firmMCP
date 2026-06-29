/* 
 * Function: arp_st_data 
 * Address: 0x43f49c 
 * Callers: 0x43f658(arp_st_asp) 
 * Callees: 0x40f5f4(httpd_cgi_ret), 0x413330(mem_malloc), 0x4322b4(get_wans_data), 0x433d44(jhl_data_giz) 
 */

void arp_st_data(undefined4 param_1)

{
  char *__s;
  char *pcVar1;
  undefined2 *puVar2;
  int iVar3;
  int iVar4;
  char local_78 [4];
  char local_74 [4];
  char local_70 [4];
  char local_6c [4];
  char local_68 [4];
  char local_64 [4];
  char local_60;
  
  __s = (char *)mem_malloc(0x100000);
  if (__s != (char *)0x0) {
    pcVar1 = (char *)nvram_get("arp_st");
    if (pcVar1 == (char *)0x0) {
      pcVar1 = " ";
      puVar2 = (undefined2 *)nvram_get("arp_st_disonline");
    }
    else {
      puVar2 = (undefined2 *)nvram_get("arp_st_disonline");
    }
    if (puVar2 == (undefined2 *)0x0) {
      puVar2 = &DAT_00584bf0;
    }
    iVar3 = sprintf(__s,"{\"disonline\":\"%s\",\"all\":\"%s\",\"wans\":",puVar2,pcVar1);
    iVar4 = get_wans_data(__s + iVar3,0x100000 - iVar3);
    __s[iVar3 + iVar4] = '}';
    (__s + iVar3 + iVar4)[1] = '\0';
    jhl_data_giz(param_1,__s,iVar3 + iVar4 + 1,0x100000);
    return;
  }
  local_70[0] = 'm';
  local_70[1] = 'e';
  local_70[2] = 'm';
  local_70[3] = '_';
  local_60 = '\0';
  local_74[0] = 'r';
  local_74[1] = '\"';
  local_74[2] = ':';
  local_74[3] = '\"';
  local_6c[0] = 'm';
  local_6c[1] = 'a';
  local_6c[2] = 'l';
  local_6c[3] = 'l';
  local_68[0] = 'o';
  local_68[1] = 'c';
  local_68[2] = ' ';
  local_68[3] = 'e';
  local_78[0] = '{';
  local_78[1] = '\"';
  local_78[2] = 'e';
  local_78[3] = 'r';
  local_64[0] = 'r';
  local_64[1] = 'r';
  local_64[2] = '\"';
  local_64[3] = '}';
  httpd_cgi_ret(param_1,local_78,0x18,4);
  return;
}

