/* 
 * Function: FUN_0043267c 
 * Address: 0x43267c 
 * Callers:  
 * Callees: 0x40cca0(httpd_get_parm), 0x4318f0(qos_parm_apply), 0x4324f0(qos_time_data) 
 */

void FUN_0043267c(undefined4 param_1)

{
  char cVar1;
  bool bVar2;
  char *pcVar3;
  char *pcVar4;
  undefined4 uVar5;
  int iVar6;
  int iVar7;
  undefined4 uVar8;
  char *pcVar9;
  char *__s1;
  char *pcVar10;
  undefined4 *puVar11;
  int iVar12;
  char *__s2;
  char local_5050 [20560];
  
  pcVar4 = (char *)httpd_get_parm(param_1,"wans_str");
  if (pcVar4 != (char *)0x0) {
    strncpy(local_5050,pcVar4,0xc800);
    pcVar4 = local_5050;
    pcVar9 = (char *)0x0;
    pcVar10 = pcVar4;
    while (local_5050[0] != '\0') {
      if (local_5050[0] == '{') {
        *pcVar10 = '\0';
        pcVar9 = pcVar10 + 1;
        local_5050[0] = *pcVar9;
      }
      else if (local_5050[0] == '}') {
        *pcVar10 = '\0';
        if (pcVar9 != (char *)0x0) {
          bVar2 = false;
          uVar5 = J_atoi(pcVar4);
          iVar6 = split_string(pcVar9,0x3c,&stack0x000077b0,0x200);
          pcVar4 = (char *)0x0;
          iVar12 = 0;
          if (0 < iVar6) {
            puVar11 = (undefined4 *)&stack0x000077b0;
            do {
              __s1 = (char *)*puVar11;
              cVar1 = *__s1;
              pcVar9 = __s1;
              while (pcVar3 = pcVar4, cVar1 != '\0') {
                __s2 = pcVar9 + 1;
                if (cVar1 == ';') {
                  *pcVar9 = '\0';
                  if ((__s2 != (char *)0x0) &&
                     (iVar7 = strcmp(__s1,"qos_dk"), pcVar3 = __s2, iVar7 != 0)) {
                    uVar8 = jhl_nvget(__s1,uVar5);
                    pcVar9 = (char *)nvram_get(uVar8);
                    if ((pcVar9 == (char *)0x0) ||
                       (iVar7 = strcmp(pcVar9,__s2), pcVar3 = pcVar4, iVar7 != 0)) {
                      uVar8 = jhl_nvget(__s1,uVar5);
                      bVar2 = true;
                      nvram_set(uVar8,__s2);
                      pcVar3 = pcVar4;
                    }
                  }
                  break;
                }
                pcVar9 = pcVar9 + 1;
                cVar1 = *pcVar9;
              }
              pcVar4 = pcVar3;
              puVar11 = puVar11 + 1;
              iVar12 = iVar12 + 1;
            } while (iVar12 < iVar6);
            if (pcVar4 != (char *)0x0) {
              qos_parm_apply(uVar5,pcVar4,1);
            }
            if (bVar2) {
              start_qos_time_iface(uVar5);
            }
          }
        }
        local_5050[0] = pcVar10[1];
        pcVar9 = (char *)0x0;
        pcVar4 = pcVar10 + 1;
      }
      else {
        local_5050[0] = pcVar10[1];
      }
      pcVar10 = pcVar10 + 1;
    }
  }
  jhl_parm_commit();
  qos_time_data(param_1);
  return;
}

