/* 
 * Function: ipsec_state_data 
 * Address: 0x46cf88 
 * Callers:  
 * Callees: 0x40f5f4(httpd_cgi_ret), 0x413330(mem_malloc), 0x46c934(show_ipsec_status) 
 */

void ipsec_state_data(undefined4 param_1)

{
  undefined4 *puVar1;
  int iVar2;
  int iVar3;
  undefined1 *puVar4;
  char *pcVar5;
  int iVar6;
  int iVar7;
  char local_90 [4];
  char local_8c [4];
  char local_88 [4];
  char local_84 [4];
  char local_80 [4];
  char local_7c [4];
  char local_78;
  
  puVar1 = (undefined4 *)mem_malloc(0x2800);
  if (puVar1 == (undefined4 *)0x0) {
    local_90[0] = '{';
    local_90[1] = '\"';
    local_90[2] = 'e';
    local_90[3] = 'r';
    local_8c[0] = 'r';
    local_8c[1] = '\"';
    local_8c[2] = ':';
    local_8c[3] = '\"';
    local_84[0] = 'm';
    local_84[1] = 'a';
    local_84[2] = 'l';
    local_84[3] = 'l';
    local_78 = '\0';
    local_88[0] = 'm';
    local_88[1] = 'e';
    local_88[2] = 'm';
    local_88[3] = '_';
    local_80[0] = 'o';
    local_80[1] = 'c';
    local_80[2] = ' ';
    local_80[3] = 'e';
    local_7c[0] = 'r';
    local_7c[1] = 'r';
    local_7c[2] = '\"';
    local_7c[3] = '}';
    httpd_cgi_ret(param_1,local_90,0x18,4);
    return;
  }
  iVar7 = 8;
  *puVar1 = 0x6c61227b;
  puVar1[1] = 0x223a226c;
  *(undefined1 *)(puVar1 + 2) = 0;
  iVar2 = show_ipsec_status();
  if (iVar2 == 0) {
    iVar6 = 0;
    iVar2 = 0;
    do {
      iVar6 = iVar6 + 1;
      if ((&ipsec_info)[iVar2] == '\0') break;
      pcVar5 = "conn";
      if ((&DAT_005f8164)[iVar2] == '\0') {
        pcVar5 = "disconn";
      }
      iVar3 = sprintf((char *)((int)puVar1 + iVar7),"%s|%s|%s<",&ipsec_info + iVar2,
                      &DAT_005f8144 + iVar2,pcVar5);
      iVar7 = iVar7 + iVar3;
      iVar2 = iVar2 + 0x41;
    } while (iVar6 < 0x20);
  }
  puVar4 = (undefined1 *)((int)puVar1 + iVar7);
  *puVar4 = 0x22;
  puVar4[2] = 0;
  puVar4[1] = 0x7d;
  httpd_cgi_ret(param_1,puVar1,iVar7 + 2,8);
  return;
}

