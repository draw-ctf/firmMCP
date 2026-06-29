/* 
 * Function: webcon_data 
 * Address: 0x44084c 
 * Callers:  
 * Callees: 0x40f5f4(httpd_cgi_ret), 0x413330(mem_malloc) 
 */

void webcon_data(undefined4 param_1)

{
  bool bVar1;
  char *pcVar2;
  int iVar3;
  undefined4 uVar4;
  undefined4 *puVar5;
  char *pcVar6;
  undefined4 **ppuVar7;
  int iVar8;
  char local_158 [4];
  char local_154 [4];
  char local_150 [4];
  char local_14c [4];
  char local_148 [4];
  char local_144 [2];
  char local_142;
  
  pcVar2 = (char *)mem_malloc(0x2800);
  bVar1 = false;
  if (pcVar2 == (char *)0x0) {
    local_158[0] = '{';
    local_158[1] = 'e';
    local_158[2] = 'r';
    local_158[3] = 'r';
    local_154[0] = ':';
    local_154[1] = '\'';
    local_154[2] = 'm';
    local_154[3] = 'e';
    local_14c[0] = 'l';
    local_14c[1] = 'l';
    local_14c[2] = 'o';
    local_14c[3] = 'c';
    local_142 = '\0';
    local_150[0] = 'm';
    local_150[1] = '_';
    local_150[2] = 'm';
    local_150[3] = 'a';
    local_148[0] = ' ';
    local_148[1] = 'e';
    local_148[2] = 'r';
    local_148[3] = 'r';
    local_144[0] = '\'';
    local_144[1] = '}';
    pcVar2 = local_158;
    iVar8 = 0x16;
    uVar4 = 4;
  }
  else {
    builtin_strncpy(pcVar2,"{data:[",8);
    iVar8 = 7;
    ppuVar7 = (undefined4 **)ll_httpd_conn_used;
    if ((undefined4 **)ll_httpd_conn_used != &ll_httpd_conn_used) {
      do {
        pcVar6 = "1";
        if ((int)ppuVar7[0x64b0] < 4) {
          pcVar6 = "0";
        }
        if ((undefined4 *)0x1 < ppuVar7[0x64b0]) {
          puVar5 = ppuVar7[0x6493];
          iVar3 = sprintf(pcVar2 + iVar8,"{ip:%u,port:%u,user:%s},",
                          (uint)puVar5 >> 0x18 | ((uint)puVar5 & 0xff0000) >> 8 |
                          ((uint)puVar5 & 0xff00) << 8 | (int)puVar5 << 0x18,
                          (uint)(*(ushort *)((int)ppuVar7 + 0x1924a) >> 8) |
                          (*(ushort *)((int)ppuVar7 + 0x1924a) & 0xff) << 8,pcVar6);
          iVar8 = iVar8 + iVar3;
          bVar1 = true;
        }
        ppuVar7 = (undefined4 **)*ppuVar7;
      } while (ppuVar7 != &ll_httpd_conn_used);
      if (bVar1) {
        iVar8 = iVar8 + -1;
      }
    }
    pcVar6 = pcVar2 + iVar8;
    uVar4 = 8;
    *pcVar6 = ']';
    pcVar6[1] = '}';
    pcVar6[2] = '\0';
    iVar8 = iVar8 + 2;
  }
  httpd_cgi_ret(param_1,pcVar2,iVar8,uVar4);
  return;
}

