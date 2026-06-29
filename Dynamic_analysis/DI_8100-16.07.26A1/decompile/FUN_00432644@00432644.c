/* 
 * Function: FUN_00432644 
 * Address: 0x432644 
 * Callers:  
 * Callees:  
 */

void FUN_00432644(undefined4 param_1)

{
  char cVar1;
  char *pcVar2;
  char *pcVar3;
  undefined4 uVar4;
  int iVar5;
  int iVar6;
  undefined4 uVar7;
  char *pcVar8;
  char *__s1;
  char *pcVar9;
  undefined4 *puVar10;
  int iVar11;
  char *__s2;
  char acStack_d030 [51200];
  undefined4 auStack_830 [512];
  int iStack_30;
  
  pcVar3 = (char *)httpd_get_parm(param_1,"wans_str");
  if (pcVar3 != (char *)0x0) {
    strncpy(acStack_d030,pcVar3,0xc800);
    pcVar3 = acStack_d030;
    pcVar8 = (char *)0x0;
    pcVar9 = pcVar3;
    while (acStack_d030[0] != '\0') {
      if (acStack_d030[0] == '{') {
        *pcVar9 = '\0';
        pcVar8 = pcVar9 + 1;
        acStack_d030[0] = *pcVar8;
      }
      else if (acStack_d030[0] == '}') {
        *pcVar9 = '\0';
        if (pcVar8 != (char *)0x0) {
          iStack_30 = 0;
          uVar4 = J_atoi(pcVar3);
          iVar5 = split_string(pcVar8,0x3c,auStack_830,0x200);
          pcVar3 = (char *)0x0;
          iVar11 = 0;
          if (0 < iVar5) {
            puVar10 = auStack_830;
            do {
              __s1 = (char *)*puVar10;
              cVar1 = *__s1;
              pcVar8 = __s1;
              while (pcVar2 = pcVar3, cVar1 != '\0') {
                __s2 = pcVar8 + 1;
                if (cVar1 == ';') {
                  *pcVar8 = '\0';
                  if ((__s2 != (char *)0x0) &&
                     (iVar6 = strcmp(__s1,"qos_dk"), pcVar2 = __s2, iVar6 != 0)) {
                    uVar7 = jhl_nvget(__s1,uVar4);
                    pcVar8 = (char *)nvram_get(uVar7);
                    if ((pcVar8 == (char *)0x0) ||
                       (iVar6 = strcmp(pcVar8,__s2), pcVar2 = pcVar3, iVar6 != 0)) {
                      uVar7 = jhl_nvget(__s1,uVar4);
                      iStack_30 = 1;
                      nvram_set(uVar7,__s2);
                      pcVar2 = pcVar3;
                    }
                  }
                  break;
                }
                pcVar8 = pcVar8 + 1;
                cVar1 = *pcVar8;
              }
              pcVar3 = pcVar2;
              puVar10 = puVar10 + 1;
              iVar11 = iVar11 + 1;
            } while (iVar11 < iVar5);
            if (pcVar3 != (char *)0x0) {
              qos_parm_apply(uVar4,pcVar3,1);
            }
            if (iStack_30 != 0) {
              start_qos_time_iface(uVar4);
            }
          }
        }
        acStack_d030[0] = pcVar9[1];
        pcVar8 = (char *)0x0;
        pcVar3 = pcVar9 + 1;
      }
      else {
        acStack_d030[0] = pcVar9[1];
      }
      pcVar9 = pcVar9 + 1;
    }
  }
  jhl_parm_commit();
  qos_time_data(param_1);
  return;
}

