/* 
 * Function: FUN_0047d4fc 
 * Address: 0x47d4fc 
 * Callers:  
 * Callees: 0x40f5f4(httpd_cgi_ret), 0x413330(mem_malloc), 0x41a100(get_nvarms), 0x47c758(getWlanClientStatus) 
 */

void FUN_0047d4fc(undefined4 param_1)

{
  undefined **ppuVar1;
  undefined4 *puVar2;
  char *__s;
  undefined4 uVar3;
  int iVar4;
  int iVar5;
  undefined *puVar6;
  undefined *puVar7;
  undefined *puVar8;
  undefined **ppuVar9;
  undefined4 *puVar10;
  char local_68 [2];
  char local_66;
  undefined4 local_60 [18];
  
  ppuVar1 = &PTR_s_ApCliEnable_005d4cf4;
  puVar2 = local_60;
  do {
    puVar10 = puVar2;
    ppuVar9 = ppuVar1;
    puVar6 = ppuVar9[1];
    puVar7 = ppuVar9[2];
    puVar8 = ppuVar9[3];
    *puVar10 = *ppuVar9;
    puVar10[1] = puVar6;
    puVar10[2] = puVar7;
    puVar10[3] = puVar8;
    ppuVar1 = ppuVar9 + 4;
    puVar2 = puVar10 + 4;
  } while (ppuVar9 + 4 != &PTR_s__005d4d34);
  puVar10[5] = ppuVar9[5];
  puVar10[4] = PTR_s__005d4d34;
  __s = (char *)mem_malloc(5000);
  if (__s != (char *)0x0) {
    uVar3 = getWlanClientStatus();
    iVar4 = sprintf(__s,"{ApCliStatus:\'%d\',",uVar3);
    iVar5 = get_nvarms(local_60,__s + iVar4,5000 - iVar4);
    (__s + iVar4 + iVar5 + -1)[1] = '\0';
    __s[iVar4 + iVar5 + -1] = '}';
    httpd_cgi_ret(param_1,__s,iVar4 + iVar5,8);
    return;
  }
  local_68[0] = '{';
  local_68[1] = '}';
  local_66 = '\0';
  httpd_cgi_ret(param_1,local_68,2,4);
  return;
}

