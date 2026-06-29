/* 
 * Function: wakeup_asp 
 * Address: 0x42f61c 
 * Callers:  
 * Callees: 0x40cca0(httpd_get_parm), 0x40f5f4(httpd_cgi_ret) 
 */

undefined4 wakeup_asp(undefined4 param_1)

{
  char cVar1;
  char *pcVar2;
  size_t sVar3;
  char *pcVar4;
  char *pcVar5;
  undefined4 local_c0;
  undefined4 local_bc;
  undefined4 local_b8;
  undefined4 local_b4;
  undefined4 local_b0;
  undefined1 local_ac;
  char *local_58;
  undefined *local_54;
  char *local_50;
  char *local_4c;
  undefined4 local_48;
  char *local_40;
  undefined *local_3c;
  char *local_38;
  char *local_34;
  undefined4 local_30;
  
  pcVar2 = (char *)httpd_get_parm(param_1,"mac");
  if (pcVar2 != (char *)0x0) {
    sVar3 = strlen(pcVar2);
    pcVar5 = pcVar2 + sVar3;
    if (pcVar2 < pcVar5) {
      do {
        cVar1 = *pcVar2;
        pcVar4 = pcVar2;
        while ((((cVar1 == ' ' || (cVar1 == '\t')) || (cVar1 == '\r')) || (cVar1 == '\n'))) {
          pcVar4 = pcVar4 + 1;
          cVar1 = *pcVar4;
        }
        if (cVar1 == '\0') break;
        pcVar2 = pcVar4;
        if ((cVar1 != ' ') && (cVar1 != '\r')) {
          while (cVar1 != '\n') {
            pcVar2 = pcVar2 + 1;
            cVar1 = *pcVar2;
            if (((cVar1 == '\0') || (cVar1 == ' ')) || (cVar1 == '\r')) break;
          }
        }
        *pcVar2 = '\0';
        local_40 = "ether-wake";
        local_3c = &DAT_005808e8;
        local_50 = (char *)nvram_get("lan_ifname");
        if (local_50 == (char *)0x0) {
          local_50 = "";
        }
        local_54 = local_3c;
        local_58 = local_40;
        local_30 = 0;
        local_48 = 0;
        pcVar2 = pcVar2 + 1;
        local_4c = pcVar4;
        local_38 = local_50;
        local_34 = pcVar4;
        _eval(&local_58,0,0,0);
      } while (pcVar2 < pcVar5);
    }
  }
  local_c0 = 0x6572227b;
  local_bc = 0x303a2274;
  local_b4 = 0x223a2267;
  local_ac = 0;
  local_b8 = 0x736d222c;
  local_b0 = 0x7d226b6f;
  httpd_cgi_ret(param_1,&local_c0,0x14,4);
  return 0;
}

