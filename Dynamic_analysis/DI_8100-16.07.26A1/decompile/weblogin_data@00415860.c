/* 
 * Function: weblogin_data 
 * Address: 0x415860 
 * Callers:  
 * Callees: 0x40f5f4(httpd_cgi_ret), 0x413330(mem_malloc) 
 */

void weblogin_data(undefined4 param_1)

{
  char *pcVar1;
  int iVar2;
  undefined4 uVar3;
  char *pcVar4;
  undefined **ppuVar5;
  undefined **ppuVar6;
  int iVar7;
  char local_150 [4];
  char local_14c [4];
  char local_148 [4];
  char local_144 [4];
  char local_140 [4];
  char local_13c [4];
  char local_138;
  
  pcVar1 = (char *)mem_malloc(0x19000);
  if (pcVar1 == (char *)0x0) {
    local_150[0] = '{';
    local_150[1] = '\"';
    local_150[2] = 'e';
    local_150[3] = 'r';
    local_14c[0] = 'r';
    local_14c[1] = '\"';
    local_14c[2] = ':';
    local_14c[3] = '\"';
    local_144[0] = 'm';
    local_144[1] = 'a';
    local_144[2] = 'l';
    local_144[3] = 'l';
    local_138 = '\0';
    local_148[0] = 'm';
    local_148[1] = 'e';
    local_148[2] = 'm';
    local_148[3] = '_';
    local_140[0] = 'o';
    local_140[1] = 'c';
    local_140[2] = ' ';
    local_140[3] = 'e';
    local_13c[0] = 'r';
    local_13c[1] = 'r';
    local_13c[2] = '\"';
    local_13c[3] = '}';
    pcVar1 = local_150;
    iVar7 = 0x18;
    uVar3 = 4;
  }
  else {
    iVar7 = 9;
    builtin_strncpy(pcVar1,"{\"data\":[",10);
    pcVar4 = pcVar1 + 9;
    ppuVar5 = (undefined **)user_login_list;
    if ((undefined **)user_login_list != &user_login_list) {
      do {
        ppuVar6 = (undefined **)*ppuVar5;
        iVar2 = sprintf(pcVar1 + iVar7,"{\"ip\":%u,\"tm\":%u,\"user\":%u},",ppuVar5[2],ppuVar5[3],
                        ppuVar5[4]);
        iVar7 = iVar7 + iVar2;
        if (0x18fc0 < iVar7) break;
        ppuVar5 = ppuVar6;
      } while (ppuVar6 != &user_login_list);
      iVar7 = iVar7 + -1;
      pcVar4 = pcVar1 + iVar7;
    }
    *pcVar4 = ']';
    pcVar4[1] = '}';
    pcVar4[2] = '\0';
    iVar7 = iVar7 + 2;
    uVar3 = 8;
  }
  httpd_cgi_ret(param_1,pcVar1,iVar7,uVar3);
  return;
}

