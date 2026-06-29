/* 
 * Function: get_wan_nvarms 
 * Address: 0x41a8a4 
 * Callers: 0x41b0f4(base_network_data), 0x420410(macset_data), 0x42aa88(FUN_0042aa88), 0x4324f0(qos_time_data), 0x48323c(shut_set_data) 
 * Callees:  
 */

int get_wan_nvarms(undefined4 *param_1,undefined4 *param_2)

{
  int iVar1;
  undefined4 uVar2;
  char *pcVar3;
  char *__s1;
  int iVar4;
  undefined4 *puVar5;
  int iVar6;
  undefined1 *puVar7;
  int iVar8;
  int iVar9;
  int iVar10;
  
  iVar1 = sq_file_get_max_wan();
  iVar9 = 9;
  iVar8 = 0;
  *param_2 = 0x6e617722;
  param_2[1] = 0x5b3a2273;
  *(undefined1 *)(param_2 + 2) = 0x20;
  *(undefined1 *)((int)param_2 + 9) = 0;
  if (0 < iVar1) {
    do {
      uVar2 = jhl_nvget("wan_ifname",iVar8);
      pcVar3 = (char *)nvram_get(uVar2);
      if (pcVar3 == (char *)0x0) {
        pcVar3 = "";
      }
      jhl_get_wan_proto(iVar8);
      if ((pcVar3 == (char *)0x0) || (*pcVar3 == '\0')) break;
      uVar2 = jhl_nvget("wan_down",iVar8);
      __s1 = (char *)nvram_get(uVar2);
      if (((__s1 == (char *)0x0) || (iVar4 = strcmp(__s1,PTR_s_1_005cfaa8), iVar4 != 0)) &&
         (iVar4 = jhl_iface_link_up_check(pcVar3,iVar8), iVar4 == 0)) {
        iVar4 = sprintf((char *)((int)param_2 + iVar9),"{\"iface\":%d,\"wan_ifname\":\"%s\",",iVar8,
                        pcVar3);
        iVar9 = iVar9 + iVar4;
        iVar4 = 0;
        if (((char *)*param_1 != (char *)0x0) &&
           (iVar10 = 0, puVar5 = param_1, *(char *)*param_1 != '\0')) {
          do {
            pcVar3 = (char *)*puVar5;
            iVar6 = strcmp(pcVar3,"wan_proto");
            if (iVar6 == 0) {
              uVar2 = jhl_nvget("wan_new_proto",iVar8);
              iVar6 = nvram_get(uVar2);
              pcVar3 = "wan_proto";
              if (iVar6 == 0) goto LAB_0041ab08;
LAB_0041aa74:
              uVar2 = get_json_data(iVar6);
              iVar6 = sprintf((char *)((int)param_2 + iVar9)," \"%s\":\"%s\",",
                              *(undefined4 *)(iVar10 + (int)param_1),uVar2);
            }
            else {
LAB_0041ab08:
              uVar2 = jhl_nvget(pcVar3,iVar8);
              iVar6 = nvram_get(uVar2);
              if (iVar6 != 0) goto LAB_0041aa74;
              iVar6 = sprintf((char *)((int)param_2 + iVar9)," \"%s\":\"\",",
                              *(undefined4 *)(iVar10 + (int)param_1));
            }
            iVar4 = iVar4 + 1;
            iVar10 = iVar4 * 4;
            iVar9 = iVar9 + iVar6;
            if (((char *)param_1[iVar4] == (char *)0x0) || (*(char *)param_1[iVar4] == '\0')) break;
            puVar5 = param_1 + iVar4;
          } while( true );
        }
        puVar7 = (undefined1 *)((int)param_2 + iVar9 + -1);
        iVar9 = iVar9 + 1;
        puVar7[2] = 0;
        *puVar7 = 0x7d;
        puVar7[1] = 0x2c;
      }
      iVar8 = iVar8 + 1;
    } while (iVar8 < iVar1);
  }
  puVar7 = (undefined1 *)((int)param_2 + iVar9 + -1);
  puVar7[2] = 0;
  *puVar7 = 0x5d;
  puVar7[1] = 0x2c;
  return iVar9 + 1;
}

