/* 
 * Function: url_member_data 
 * Address: 0x4807f0 
 * Callers: 0x480a04(url_member_asp) 
 * Callees: 0x40f5f4(httpd_cgi_ret), 0x413330(mem_malloc), 0x433d44(jhl_data_giz) 
 */

void url_member_data(undefined4 param_1)

{
  char *__s;
  char *pcVar1;
  undefined4 uVar2;
  int iVar3;
  char cVar4;
  char *pcVar5;
  char local_78 [4];
  char local_74 [4];
  char local_70 [4];
  char local_6c [4];
  char local_68 [4];
  char local_64 [4];
  char local_60;
  
  __s = (char *)mem_malloc(0x100000);
  if (__s == (char *)0x0) {
    local_78[0] = '{';
    local_78[1] = '\"';
    local_78[2] = 'e';
    local_78[3] = 'r';
    local_74[0] = 'r';
    local_74[1] = '\"';
    local_74[2] = ':';
    local_74[3] = '\"';
    local_6c[0] = 'm';
    local_6c[1] = 'a';
    local_6c[2] = 'l';
    local_6c[3] = 'l';
    local_60 = '\0';
    local_70[0] = 'm';
    local_70[1] = 'e';
    local_70[2] = 'm';
    local_70[3] = '_';
    local_68[0] = 'o';
    local_68[1] = 'c';
    local_68[2] = ' ';
    local_68[3] = 'e';
    local_64[0] = 'r';
    local_64[1] = 'r';
    local_64[2] = '\"';
    local_64[3] = '}';
    httpd_cgi_ret(param_1,local_78,0x18,4);
    return;
  }
  pcVar1 = (char *)nvram_get("url_group");
  if (pcVar1 == (char *)0x0) {
    pcVar1 = " ";
  }
  uVar2 = get_json_data(pcVar1);
  iVar3 = sprintf(__s,"{\"gid\":\"%s\",\"all\":\"",uVar2);
  pcVar1 = (char *)nvram_get("url_member");
  if (pcVar1 == (char *)0x0) {
    pcVar1 = " ";
  }
  pcVar5 = __s + iVar3;
  cVar4 = *pcVar1;
  while (cVar4 != '\0') {
    while (cVar4 != '\\') {
      if (cVar4 == '\'') {
        *pcVar5 = '\\';
        cVar4 = *pcVar1;
        goto LAB_004808fc;
      }
      if (cVar4 == '\"') {
        *pcVar5 = '\\';
        cVar4 = *pcVar1;
        pcVar5 = pcVar5 + 1;
      }
      *pcVar5 = cVar4;
      pcVar1 = pcVar1 + 1;
      cVar4 = *pcVar1;
      pcVar5 = pcVar5 + 1;
      if (cVar4 == '\0') goto LAB_00480914;
    }
    *pcVar5 = '\\';
    cVar4 = *pcVar1;
LAB_004808fc:
    pcVar5[1] = cVar4;
    pcVar1 = pcVar1 + 1;
    pcVar5 = pcVar5 + 2;
    cVar4 = *pcVar1;
  }
LAB_00480914:
  *pcVar5 = '\"';
  pcVar5[1] = '}';
  pcVar5[2] = '\0';
  jhl_data_giz(param_1,__s,(int)(pcVar5 + 2) - (int)__s,0x100000);
  return;
}

