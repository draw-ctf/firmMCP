/* 
 * Function: rtwl_base_data_buf 
 * Address: 0x477594 
 * Callers:  
 * Callees: 0x41a100(get_nvarms), 0x477460(getIfMac) 
 */

int rtwl_base_data_buf(undefined1 *param_1,int param_2)

{
  undefined *puVar1;
  int iVar2;
  int iVar3;
  undefined4 *puVar4;
  undefined4 uVar5;
  undefined *puVar6;
  undefined *puVar7;
  undefined *puVar8;
  undefined **ppuVar9;
  int iVar10;
  int iVar11;
  undefined4 local_100;
  undefined4 local_fc;
  undefined4 local_f8;
  undefined4 local_f4;
  undefined4 local_f0;
  undefined4 local_ec;
  undefined4 local_e8;
  undefined4 local_e4;
  undefined4 local_e0;
  undefined4 local_d8 [50];
  
  ppuVar9 = &PTR_s_SSID1_005d4be0;
  local_100 = 0;
  local_fc = 0;
  local_f8 = 0;
  local_f4 = 0;
  local_f0 = 0;
  local_ec = 0;
  local_e8 = 0;
  local_e4 = 0;
  local_e0 = 0;
  puVar4 = local_d8;
  do {
    puVar1 = *ppuVar9;
    puVar6 = ppuVar9[1];
    puVar7 = ppuVar9[2];
    puVar8 = ppuVar9[3];
    ppuVar9 = ppuVar9 + 4;
    *puVar4 = puVar1;
    puVar4[1] = puVar6;
    puVar4[2] = puVar7;
    puVar4[3] = puVar8;
    puVar4 = puVar4 + 4;
  } while (ppuVar9 != &PTR_s__005d4ca0);
  *puVar4 = PTR_s__005d4ca0;
  param_1[1] = 0;
  *param_1 = 0x7b;
  iVar2 = get_nvarms(local_d8,param_1 + 1,param_2 + -1);
  iVar10 = iVar2 + 1;
  iVar3 = getIfMac(&DAT_00589d68,&local_100);
  if (iVar3 == -1) {
    puVar4 = (undefined4 *)(param_1 + iVar10);
    iVar2 = iVar2 + 0xc;
    *puVar4 = 0x53534222;
    puVar4[1] = 0x3a224449;
    puVar4[2] = 0x222022;
  }
  else {
    iVar2 = sprintf(param_1 + iVar10,"\"BSSID\":\"%s\"",&local_100);
    iVar2 = iVar10 + iVar2;
  }
  iVar3 = sprintf(param_1 + iVar2,",\"vlanid\":\"%d\"",0);
  iVar11 = iVar2 + iVar3 + 0x14;
  builtin_strncpy(param_1 + iVar2 + iVar3,",\"ssid0_disable\":\"0\"",0x15);
  uVar5 = jhl_nv_get_def("ap_client_maxnum");
  iVar10 = sprintf(param_1 + iVar11,",\"user_max\":\"%s\"",uVar5);
  builtin_strncpy(param_1 + iVar2 + iVar3 + iVar10 + 0x14,",\"auto_show\":\"0\"",0x11);
  builtin_strncpy(param_1 + iVar2 + iVar3 + iVar10 + 0x24,",\"extend_chanel\":\"1\"}",0x16);
  return iVar11 + iVar10 + 0x25;
}

