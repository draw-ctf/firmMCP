/* 
 * Function: get_vpn_nvarms 
 * Address: 0x46dad0 
 * Callers: 0x46e188(vpn_client_data) 
 * Callees:  
 */

int get_vpn_nvarms(undefined4 *param_1,undefined4 *param_2)

{
  char cVar1;
  int iVar2;
  undefined4 uVar3;
  int iVar4;
  char *pcVar5;
  undefined1 *puVar6;
  int iVar7;
  undefined4 *puVar8;
  int iVar9;
  int iVar10;
  
  *param_2 = 0x6e617722;
  param_2[1] = 0x5b3a2273;
  iVar9 = 9;
  *(undefined1 *)(param_2 + 2) = 0x20;
  *(undefined1 *)((int)param_2 + 9) = 0;
  iVar10 = 0;
  do {
    iVar2 = sprintf((char *)((int)param_2 + iVar9),"{\"iface\":%d,",iVar10);
    iVar2 = iVar9 + iVar2;
    iVar9 = 0;
    if ((char *)*param_1 != (char *)0x0) {
      iVar7 = 0;
      cVar1 = *(char *)*param_1;
      while (cVar1 != '\0') {
        puVar8 = (undefined4 *)(iVar7 + (int)param_1);
        uVar3 = jhl_vpnget(*puVar8,iVar10);
        iVar7 = jhl_nv_get_def(uVar3);
        if (iVar7 == 0) {
          iVar4 = sprintf((char *)((int)param_2 + iVar2)," \"%s\":\"\",",*puVar8);
          pcVar5 = (char *)param_1[iVar9 + 1];
        }
        else {
          uVar3 = get_json_data(iVar7," \"%s\":\"\",",get_json_data);
          iVar4 = sprintf((char *)((int)param_2 + iVar2)," \"%s\":\"%s\",",*puVar8,uVar3);
          pcVar5 = (char *)param_1[iVar9 + 1];
        }
        iVar7 = (iVar9 + 1) * 4;
        iVar2 = iVar2 + iVar4;
        if (pcVar5 == (char *)0x0) break;
        iVar9 = iVar9 + 1;
        cVar1 = *pcVar5;
      }
    }
    iVar10 = iVar10 + 1;
    puVar6 = (undefined1 *)((int)param_2 + iVar2 + -1);
    puVar6[2] = 0;
    *puVar6 = 0x7d;
    puVar6[1] = 0x2c;
    iVar9 = iVar2 + 1;
    if (0x13 < iVar10) {
      puVar6 = (undefined1 *)((int)param_2 + iVar2);
      puVar6[2] = 0;
      *puVar6 = 0x5d;
      puVar6[1] = 0x2c;
      return iVar2 + 2;
    }
  } while( true );
}

