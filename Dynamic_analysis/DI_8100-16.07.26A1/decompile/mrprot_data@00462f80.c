/* 
 * Function: mrprot_data 
 * Address: 0x462f80 
 * Callers: 0x4632d4(mrprot_asp) 
 * Callees: 0x40f5f4(httpd_cgi_ret), 0x413330(mem_malloc), 0x41a100(get_nvarms), 0x428940(get_mrcl_type_data), 0x4322b4(get_wans_data) 
 */

void mrprot_data(undefined4 param_1)

{
  undefined *puVar1;
  char *__s;
  char *pcVar2;
  int iVar3;
  int iVar4;
  undefined4 uVar5;
  undefined *puVar6;
  undefined *puVar7;
  undefined *puVar8;
  undefined **ppuVar9;
  undefined4 *puVar10;
  int iVar11;
  undefined4 local_b8 [10];
  char local_90 [4];
  char local_8c [4];
  char local_88 [4];
  char local_84 [4];
  char local_80 [4];
  char local_7c [4];
  char local_78;
  
  ppuVar9 = &PTR_s_mrcl_1_en_005d4a88;
  puVar10 = local_b8;
  do {
    puVar1 = *ppuVar9;
    puVar6 = ppuVar9[1];
    puVar7 = ppuVar9[2];
    puVar8 = ppuVar9[3];
    ppuVar9 = ppuVar9 + 4;
    *puVar10 = puVar1;
    puVar10[1] = puVar6;
    puVar10[2] = puVar7;
    puVar10[3] = puVar8;
    puVar10 = puVar10 + 4;
  } while (ppuVar9 != &PTR_s__005d4aa8);
  *puVar10 = PTR_s__005d4aa8;
  __s = (char *)mem_malloc(0x100000);
  if (__s == (char *)0x0) {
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
  pcVar2 = (char *)nvram_get("mrprot");
  if (pcVar2 == (char *)0x0) {
    pcVar2 = " ";
  }
  iVar3 = sprintf(__s,"{\"all\":\"%s\",\"wans\":",pcVar2);
  iVar11 = 0;
  iVar4 = get_wans_data(__s + iVar3,0x100000 - iVar3);
  builtin_strncpy(__s + iVar3 + iVar4,",\"vpns\":[ ",0xb);
  iVar3 = iVar3 + iVar4 + 10;
  do {
    uVar5 = jhl_vpnget("vpn_proto",iVar11);
    pcVar2 = (char *)nvram_get(uVar5);
    if (pcVar2 == (char *)0x0) {
LAB_00463104:
      iVar4 = sprintf(__s + iVar3,"{\"iface\":%d},",iVar11);
      iVar3 = iVar3 + iVar4;
    }
    else {
      iVar4 = strcmp(pcVar2,"off");
      if (iVar4 != 0) goto LAB_00463104;
    }
    iVar11 = iVar11 + 1;
    if (0x13 < iVar11) {
      builtin_strncpy(__s + iVar3 + -1,"],\"type\":",10);
      iVar3 = iVar3 + 8;
      iVar4 = get_mrcl_type_data(__s + iVar3,0x100000 - iVar3);
      iVar11 = iVar3 + iVar4 + 1;
      (__s + iVar3 + iVar4)[1] = '\0';
      __s[iVar3 + iVar4] = ',';
      iVar3 = get_nvarms(local_b8,__s + iVar11,0x100000 - iVar11);
      (__s + iVar11 + iVar3 + -1)[1] = '\0';
      __s[iVar11 + iVar3 + -1] = '}';
      httpd_cgi_ret(param_1,__s,iVar11 + iVar3,8);
      return;
    }
  } while( true );
}

