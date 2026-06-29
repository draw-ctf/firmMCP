/* 
 * Function: shut_set_data 
 * Address: 0x48323c 
 * Callers:  
 * Callees: 0x40f5f4(httpd_cgi_ret), 0x413330(mem_malloc), 0x418128(asp_time), 0x41a100(get_nvarms), 0x41a8a4(get_wan_nvarms) 
 */

void shut_set_data(undefined4 param_1)

{
  char *pcVar1;
  char *__s;
  int iVar2;
  char *pcVar3;
  int iVar4;
  int iVar5;
  undefined4 uVar6;
  undefined4 uVar7;
  char *pcVar8;
  char *pcVar9;
  int iVar10;
  char local_28 [2];
  char local_26;
  
  __s = (char *)mem_malloc(0x100000);
  if (__s != (char *)0x0) {
    iVar2 = sq_file_get_jb();
    if (iVar2 == 0) {
      pcVar3 = __s;
      pcVar1 = "{vlan_name:\'L1234\',vlan_wans:[{lab:\'1\',v:\'L1234\'}";
      do {
        pcVar9 = pcVar1;
        pcVar8 = pcVar3;
        uVar6 = *(undefined4 *)(pcVar9 + 4);
        uVar7 = *(undefined4 *)(pcVar9 + 8);
        *(undefined4 *)pcVar8 = *(undefined4 *)pcVar9;
        *(undefined4 *)(pcVar8 + 4) = uVar6;
        uVar6 = *(undefined4 *)(pcVar9 + 0xc);
        *(undefined4 *)(pcVar8 + 8) = uVar7;
        *(undefined4 *)(pcVar8 + 0xc) = uVar6;
        pcVar3 = pcVar8 + 0x10;
        pcVar1 = pcVar9 + 0x10;
      } while (pcVar9 + 0x10 != "}");
      iVar2 = 0x31;
      pcVar8[0x11] = pcVar9[0x11];
      pcVar8[0x10] = '}';
    }
    else {
      uVar6 = nvram_get("vlan_name");
      iVar2 = sprintf(__s,"{vlan_name:\'%s\',vlan_wans:[",uVar6);
      builtin_strncpy(__s + iVar2,
                      "{lab:\'1\',v:\'L1234\'},{lab:\'2\',v:\'L123\'},{lab:\'3\',v:\'L12\'},{lab:\'4\',v:\'L1\'}"
                      ,0x4a);
      iVar2 = iVar2 + 0x49;
    }
    pcVar3 = __s + iVar2;
    iVar10 = iVar2 + 2;
    pcVar3[1] = ',';
    pcVar3[2] = '\0';
    *pcVar3 = ']';
    iVar4 = get_nvarms(base_network_nvarms,__s + iVar10,0x100000 - iVar10);
    iVar10 = iVar10 + iVar4;
    iVar5 = get_wan_nvarms(wan_parms,__s + iVar10,0x100000 - iVar10);
    iVar10 = iVar10 + iVar5 + 7;
    builtin_strncpy(__s + iVar2 + iVar4 + iVar5 + 2,"rtime:\'",8);
    iVar2 = asp_time(__s + iVar10);
    iVar10 = iVar10 + iVar2;
    pcVar3 = __s + iVar10;
    iVar10 = iVar10 + 2;
    pcVar3[2] = '\0';
    *pcVar3 = '\'';
    pcVar3[1] = ',';
    iVar2 = get_nvarms(base_time_nvarms,__s + iVar10,0x100000 - iVar10);
    (__s + iVar10 + iVar2 + -1)[1] = '\0';
    __s[iVar10 + iVar2 + -1] = '}';
    httpd_cgi_ret(param_1,__s,iVar10 + iVar2,8);
    return;
  }
  local_28[0] = '{';
  local_28[1] = '}';
  local_26 = '\0';
  httpd_cgi_ret(param_1,local_28,2,4);
  return;
}

