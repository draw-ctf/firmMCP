/* 
 * Function: get_nvarms 
 * Address: 0x41a100 
 * Callers: 0x419354(webgl_data), 0x41b0f4(base_network_data), 0x41e6ec(base_ident_data), 0x41eb00(base_time_data), 0x4201f4(tcgl_data), 0x420410(macset_data), 0x42073c(FUN_0042073c), 0x420e0c(router_data), 0x421938(dmz_data), 0x424b04(upnp_data_send), 0x425714(ovpn_data), 0x428658(mr_clips_data), 0x462f80(mrprot_data), 0x46aa40(vpn_data), 0x477594(rtwl_base_data_buf), 0x47ca14(FUN_0047ca14), 0x47d4fc(FUN_0047d4fc), 0x48323c(shut_set_data) 
 * Callees:  
 */

int get_nvarms(undefined4 *param_1,int param_2,int param_3)

{
  undefined4 uVar1;
  int iVar2;
  undefined4 *puVar3;
  int iVar4;
  int iVar5;
  
  iVar5 = 0;
  iVar4 = 0;
  if (((char *)*param_1 != (char *)0x0) && (*(char *)*param_1 != '\0')) {
    iVar2 = 0;
    while( true ) {
      puVar3 = (undefined4 *)(iVar2 + (int)param_1);
      iVar2 = jhl_nv_get_def(*puVar3);
      if (iVar2 == 0) {
        iVar2 = sprintf((char *)(param_2 + iVar4)," \"%s\":\"\",",*puVar3);
      }
      else {
        uVar1 = get_json_data(iVar2," \"%s\":\"\",",get_json_data);
        iVar2 = sprintf((char *)(param_2 + iVar4)," \"%s\":\"%s\",",*puVar3,uVar1);
      }
      iVar4 = iVar4 + iVar2;
      iVar5 = iVar5 + 1;
      if (param_3 < iVar4 + 200) break;
      iVar2 = iVar5 * 4;
      if ((char *)param_1[iVar5] == (char *)0x0) {
        return iVar4;
      }
      if (*(char *)param_1[iVar5] == '\0') {
        return iVar4;
      }
    }
  }
  return iVar4;
}

