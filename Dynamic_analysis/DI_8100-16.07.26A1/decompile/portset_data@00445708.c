/* 
 * Function: portset_data 
 * Address: 0x445708 
 * Callers:  
 * Callees: 0x40f5f4(httpd_cgi_ret), 0x413330(mem_malloc) 
 */

void portset_data(undefined4 param_1)

{
  char cVar1;
  char *pcVar2;
  char *__s;
  int iVar3;
  int iVar4;
  undefined4 uVar5;
  undefined4 uVar6;
  char *pcVar7;
  char *pcVar8;
  char *pcVar9;
  char local_410 [4];
  char local_40c [4];
  char local_408 [4];
  char local_404 [4];
  char local_400 [4];
  char local_3fc [4];
  char local_3f8;
  
  __s = (char *)mem_malloc(0x800);
  if (__s != (char *)0x0) {
    iVar3 = sq_file_get_jb();
    if (iVar3 == 0) {
      pcVar8 = __s;
      pcVar2 = "{\"vlan_name\":\"L1234\",\"wans\":[{\"lab\":\"1\",\"v\":\"L1234\"}";
      do {
        pcVar9 = pcVar2;
        pcVar7 = pcVar8;
        uVar5 = *(undefined4 *)(pcVar9 + 4);
        uVar6 = *(undefined4 *)(pcVar9 + 8);
        *(undefined4 *)pcVar7 = *(undefined4 *)pcVar9;
        *(undefined4 *)(pcVar7 + 4) = uVar5;
        uVar5 = *(undefined4 *)(pcVar9 + 0xc);
        *(undefined4 *)(pcVar7 + 8) = uVar6;
        *(undefined4 *)(pcVar7 + 0xc) = uVar5;
        pcVar8 = pcVar7 + 0x10;
        pcVar2 = pcVar9 + 0x10;
      } while (pcVar9 + 0x10 != "34\"}");
      cVar1 = pcVar9[0x14];
      iVar3 = 0x34;
      pcVar8[0] = '3';
      pcVar8[1] = '4';
      pcVar8[2] = '\"';
      pcVar8[3] = '}';
      pcVar7[0x14] = cVar1;
    }
    else {
      uVar5 = nvram_get("vlan_name");
      iVar3 = sprintf(__s,"{\"vlan_name\":\"%s\",\"wans\":[",uVar5);
      builtin_strncpy(__s + iVar3,
                      "{\"lab\":\"1\",\"v\":\"L1234\"},{\"lab\":\"2\",\"v\":\"L123\"},{\"lab\":\"3\",\"v\":\"L12\"},{\"lab\":\"4\",\"v\":\"L1\"}"
                      ,0x5a);
      iVar3 = iVar3 + 0x59;
    }
    iVar4 = sprintf(__s + iVar3,"],\"sys_type\":\"%d\"",0);
    __s[iVar3 + iVar4] = '}';
    (__s + iVar3 + iVar4)[1] = '\0';
    httpd_cgi_ret(param_1,__s,iVar3 + iVar4 + 1,8);
    return;
  }
  local_410[0] = '{';
  local_410[1] = '\"';
  local_410[2] = 'e';
  local_410[3] = 'r';
  local_40c[0] = 'r';
  local_40c[1] = '\"';
  local_40c[2] = ':';
  local_40c[3] = '\"';
  local_404[0] = 'm';
  local_404[1] = 'a';
  local_404[2] = 'l';
  local_404[3] = 'l';
  local_3f8 = '\0';
  local_408[0] = 'm';
  local_408[1] = 'e';
  local_408[2] = 'm';
  local_408[3] = '_';
  local_400[0] = 'o';
  local_400[1] = 'c';
  local_400[2] = ' ';
  local_400[3] = 'e';
  local_3fc[0] = 'r';
  local_3fc[1] = 'r';
  local_3fc[2] = '\"';
  local_3fc[3] = '}';
  httpd_cgi_ret(param_1,local_410,0x18,4);
  return;
}

