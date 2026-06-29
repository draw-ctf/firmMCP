/* 
 * Function: dhcp_detect_list_data_send 
 * Address: 0x44fab4 
 * Callers:  
 * Callees: 0x40f5f4(httpd_cgi_ret), 0x413330(mem_malloc) 
 */

void dhcp_detect_list_data_send(undefined4 param_1)

{
  bool bVar1;
  char *pcVar2;
  int iVar3;
  undefined4 uVar4;
  int iVar5;
  char *__s;
  size_t sVar6;
  undefined4 *puVar7;
  int iVar8;
  char local_2848 [12];
  char local_283c [8];
  int local_2834;
  undefined4 local_2830 [2554];
  undefined1 auStack_48 [32];
  
  pcVar2 = (char *)mem_malloc(0x4f10);
  bVar1 = false;
  if (pcVar2 == (char *)0x0) {
    local_2848[0] = '{';
    local_2848[1] = 'e';
    local_2848[2] = 'r';
    local_2848[3] = 'r';
    local_2848[4] = ':';
    local_2848[5] = '\'';
    local_2848[6] = 'm';
    local_2848[7] = 'e';
    local_283c[0] = 'l';
    local_283c[1] = 'l';
    local_283c[2] = 'o';
    local_283c[3] = 'c';
    local_2848[8] = 'm';
    local_2848[9] = '_';
    local_2848[10] = 'm';
    local_2848[0xb] = 'a';
    local_283c[4] = ' ';
    local_283c[5] = 'e';
    local_283c[6] = 'r';
    local_283c[7] = 'r';
    local_2834 = CONCAT13(local_2834._3_1_,0x7d27);
    httpd_cgi_ret(param_1,local_2848,0x16,4);
    return;
  }
  memset(local_2848,0,0x2800);
  local_2848[0] = '\x05';
  local_2848[1] = '\0';
  local_2848[2] = '\0';
  local_2848[3] = '\0';
  local_283c[0] = '\v';
  local_283c[1] = '\0';
  local_283c[2] = '\0';
  local_283c[3] = '\0';
  local_2848[4] = '\0';
  local_2848[5] = '(';
  local_2848[6] = '\0';
  local_2848[7] = '\0';
  iVar3 = jianhl_order_opt_fun(local_2848,0x2800);
  puVar7 = local_2830;
  if (iVar3 == 0) {
    iVar3 = 1;
    pcVar2[1] = '\0';
    *pcVar2 = '[';
    iVar8 = 0;
    if (local_2834 < 1) {
LAB_0044fd10:
      __s = pcVar2 + iVar3;
    }
    else {
      do {
        sVar6 = -iVar3 + 0x4f10;
        iVar8 = iVar8 + 1;
        if ((int)sVar6 < 100) {
          if (!bVar1) goto LAB_0044fd10;
          break;
        }
        bVar1 = true;
        uVar4 = IpToStr(auStack_48,*puVar7);
        iVar5 = snprintf(pcVar2 + iVar3,sVar6,"{i:\'%s\',m:\'%02x:%02x:%02x:%02x:%02x:%02x\'},",
                         uVar4,(uint)*(byte *)(puVar7 + 1),(uint)*(byte *)((int)puVar7 + 5),
                         (uint)*(byte *)((int)puVar7 + 6),(uint)*(byte *)((int)puVar7 + 7),
                         (uint)*(byte *)(puVar7 + 2),(uint)*(byte *)((int)puVar7 + 9));
        if ((int)sVar6 <= iVar5) {
          iVar5 = -iVar3 + 0x4f0f;
        }
        iVar3 = iVar3 + iVar5;
        puVar7 = puVar7 + 3;
      } while (iVar8 < local_2834);
      iVar3 = iVar3 + -1;
      __s = pcVar2 + iVar3;
      *__s = '\0';
    }
    sVar6 = -iVar3 + 0x4f10;
    iVar8 = snprintf(__s,sVar6,"]");
    if ((int)sVar6 <= iVar8) {
      iVar8 = -iVar3 + 0x4f0f;
    }
    iVar3 = iVar3 + iVar8;
  }
  else {
    iVar3 = 0x15;
    builtin_strncpy(pcVar2,"{err:\'get_opt false\'}",0x16);
  }
  httpd_cgi_ret(param_1,pcVar2,iVar3,8);
  return;
}

