/* 
 * Function: FUN_0047ca14 
 * Address: 0x47ca14 
 * Callers:  
 * Callees: 0x40f5f4(httpd_cgi_ret), 0x413330(mem_malloc), 0x41a100(get_nvarms), 0x47bc20(getWlanWdsInfo) 
 */

void FUN_0047ca14(undefined4 param_1)

{
  undefined **ppuVar1;
  undefined1 *puVar2;
  int iVar3;
  undefined4 *puVar4;
  int iVar5;
  undefined1 *puVar6;
  undefined *puVar7;
  undefined *puVar8;
  undefined *puVar9;
  undefined **ppuVar10;
  undefined4 *puVar11;
  char local_40 [2];
  char local_3e;
  undefined4 local_38 [10];
  
  ppuVar1 = &PTR_s_WdsEnable_005d4ccc;
  puVar4 = local_38;
  do {
    puVar11 = puVar4;
    ppuVar10 = ppuVar1;
    puVar7 = ppuVar10[1];
    puVar8 = ppuVar10[2];
    puVar9 = ppuVar10[3];
    *puVar11 = *ppuVar10;
    puVar11[1] = puVar7;
    puVar11[2] = puVar8;
    puVar11[3] = puVar9;
    ppuVar1 = ppuVar10 + 4;
    puVar4 = puVar11 + 4;
  } while (ppuVar10 + 4 != &PTR_s__005d4cec);
  puVar11[5] = ppuVar10[5];
  puVar11[4] = PTR_s__005d4cec;
  puVar2 = (undefined1 *)mem_malloc(5000);
  if (puVar2 != (undefined1 *)0x0) {
    *puVar2 = 0x7b;
    puVar2[1] = 0;
    iVar3 = get_nvarms(local_38,puVar2 + 1,4999);
    puVar4 = (undefined4 *)(puVar2 + iVar3 + 1);
    iVar3 = iVar3 + 9;
    *puVar4 = 0x73696c22;
    puVar4[1] = 0x5b3a2274;
    *(undefined1 *)(puVar4 + 2) = 0;
    iVar5 = getWlanWdsInfo(&DAT_00589d68,puVar2 + iVar3,5000 - iVar3);
    puVar6 = puVar2 + iVar3 + iVar5;
    *puVar6 = 0x5d;
    puVar6[2] = 0;
    puVar6[1] = 0x7d;
    httpd_cgi_ret(param_1,puVar2,iVar3 + iVar5 + 2,8);
    return;
  }
  local_40[0] = '{';
  local_40[1] = '}';
  local_3e = '\0';
  httpd_cgi_ret(param_1,local_40,2,4);
  return;
}

