/* 
 * Function: port_mode_data 
 * Address: 0x42987c 
 * Callers: 0x429a98(port_mode_asp) 
 * Callees: 0x40f5f4(httpd_cgi_ret) 
 */

void port_mode_data(undefined4 param_1)

{
  char *pcVar1;
  int iVar2;
  char *pcVar3;
  int iVar4;
  char acStack_378 [504];
  char *local_180;
  undefined4 local_17c;
  undefined1 auStack_170 [64];
  char local_130 [256];
  undefined4 local_30 [2];
  
  memset(acStack_378,0,500);
  pcVar1 = (char *)nvram_get("port_mode");
  if (pcVar1 == (char *)0x0) {
    pcVar1 = "0|0>1|0>2|0>3|0>4|0>";
  }
  strcpy(local_130,pcVar1);
  iVar2 = sprintf(acStack_378,"{\"giga_enable\":\"%d\",\"all\":\"",0);
  if (local_130[0] != '\0') {
    pcVar1 = local_130;
    do {
      pcVar3 = strchr(pcVar1,0x3e);
      if (pcVar3 != (char *)0x0) {
        *pcVar3 = '\0';
        pcVar3 = pcVar3 + 1;
      }
      iVar4 = split_string(pcVar1,0x7c,&local_180,2);
      if (iVar4 == 2) {
        iVar4 = atoi(local_180);
        get_ifname_by_id(iVar4,auStack_170);
        iVar4 = atoi(local_180);
        get_link_status_by_id(iVar4,local_30);
        iVar4 = sprintf(acStack_378 + iVar2,"%s|%s|%d>",auStack_170,local_17c,local_30[0]);
        iVar2 = iVar2 + iVar4;
      }
    } while ((pcVar3 != (char *)0x0) && (pcVar1 = pcVar3, *pcVar3 != '\0'));
  }
  acStack_378[iVar2] = '\"';
  acStack_378[iVar2 + 2] = '\0';
  acStack_378[iVar2 + 1] = '}';
  httpd_cgi_ret(param_1,acStack_378,iVar2 + 2,4);
  return;
}

