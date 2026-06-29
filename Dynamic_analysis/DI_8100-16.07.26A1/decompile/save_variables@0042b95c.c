/* 
 * Function: save_variables 
 * Address: 0x42b95c 
 * Callers: 0x419514(webgl_asp), 0x41e374(base_network1_asp), 0x41e7e4(base_ident_asp), 0x41fe9c(base_exec_service_asp), 0x42032c(FUN_0042032c), 0x420604(macset_asp), 0x420874(FUN_00420874), 0x421170(router_asp), 0x42145c(nat_base_asp), 0x425620(ovpn_asp), 0x4835f8(shut_set_asp) 
 * Callees: 0x40cca0(httpd_get_parm), 0x42b940(resmsg_set), 0x4318f0(qos_parm_apply) 
 */

/* WARNING: Type propagation algorithm not settling */

undefined4 save_variables(undefined4 param_1,int param_2)

{
  char cVar1;
  uint uVar2;
  uint uVar3;
  uint uVar4;
  uint uVar5;
  char *pcVar6;
  int iVar7;
  char *pcVar8;
  undefined4 uVar9;
  size_t sVar10;
  int iVar11;
  undefined4 uVar12;
  undefined *puVar13;
  char *pcVar14;
  char *pcVar15;
  undefined **ppuVar16;
  undefined4 *puVar17;
  int iVar18;
  char *__s2;
  uint local_17f0;
  uint local_17ec;
  uint local_17e8;
  uint local_17e4;
  uint local_17e0;
  uint local_17dc;
  char acStack_17d8 [256];
  char local_16d8 [5120];
  char acStack_2d8 [512];
  undefined4 local_d8 [40];
  char *local_38;
  undefined4 local_34;
  char *local_30;
  
  pcVar6 = (char *)httpd_get_parm(param_1,"wans_str");
  local_34 = 0;
  local_30 = (char *)httpd_get_parm(param_1,"isbase64");
  if (pcVar6 != (char *)0x0) {
    pcVar8 = local_16d8;
    strncpy(pcVar8,pcVar6,0x1400);
    pcVar15 = (char *)0x0;
    pcVar6 = pcVar8;
    while (local_16d8[0] != '\0') {
      if (local_16d8[0] == '{') {
        *pcVar6 = '\0';
        pcVar15 = pcVar6 + 1;
        local_16d8[0] = *pcVar15;
      }
      else if (local_16d8[0] == '}') {
        *pcVar6 = '\0';
        pcVar14 = pcVar6 + 1;
        if (pcVar15 != (char *)0x0) {
          iVar18 = 0;
          uVar9 = J_atoi(pcVar8);
          iVar7 = split_string(pcVar15,0x2c,local_d8,0x28);
          if (0 < iVar7) {
            puVar17 = local_d8;
LAB_0042bbc8:
            do {
              pcVar15 = (char *)*puVar17;
              cVar1 = *pcVar15;
              pcVar8 = pcVar15;
              while (cVar1 != '\0') {
                __s2 = pcVar8 + 1;
                if (cVar1 == ';') {
                  *pcVar8 = '\0';
                  if ((__s2 != (char *)0x0) && (param_2 != 0)) {
                    iVar11 = strcmp(pcVar15,"qos_dk");
                    if (iVar11 == 0) {
                      qos_parm_apply(uVar9,__s2,0);
                      iVar18 = iVar18 + 1;
                      local_34 = 1;
                      puVar17 = puVar17 + 1;
                      if (iVar18 < iVar7) goto LAB_0042bbc8;
                      local_16d8[0] = *pcVar14;
                      goto LAB_0042bc10;
                    }
                    uVar12 = jhl_nvget(pcVar15,uVar9);
                    pcVar8 = (char *)nvram_get(uVar12);
                    if ((pcVar8 == (char *)0x0) || (iVar11 = strcmp(pcVar8,__s2), iVar11 != 0)) {
                      pcVar8 = __s2;
                      if ((local_30 != (char *)0x0) &&
                         ((iVar11 = strcmp(local_30,"1"), iVar11 == 0 &&
                          (iVar11 = strcmp(pcVar15,"ppp_passwd"), iVar11 == 0)))) {
                        memset(acStack_2d8,0,0x200);
                        sVar10 = strlen(__s2);
                        pcVar8 = acStack_2d8;
                        base64_decode(__s2,pcVar8,sVar10);
                      }
                      uVar12 = jhl_nvget(pcVar15,uVar9);
                      local_34 = 1;
                      iVar18 = iVar18 + 1;
                      nvram_set(uVar12,pcVar8);
                      puVar17 = puVar17 + 1;
                      if (iVar18 < iVar7) goto LAB_0042bbc8;
                      local_16d8[0] = *pcVar14;
                      goto LAB_0042bc10;
                    }
                  }
                  break;
                }
                pcVar8 = pcVar8 + 1;
                cVar1 = *pcVar8;
              }
              iVar18 = iVar18 + 1;
              puVar17 = puVar17 + 1;
            } while (iVar18 < iVar7);
          }
        }
        local_16d8[0] = *pcVar14;
LAB_0042bc10:
        pcVar15 = (char *)0x0;
        pcVar8 = pcVar14;
      }
      else {
        local_16d8[0] = pcVar6[1];
      }
      pcVar6 = pcVar6 + 1;
    }
  }
  ppuVar16 = &PTR_s_router_name_005cf224;
  if (PTR_s_router_name_005cf224 != (undefined *)0x0) {
    do {
      while ((pcVar6 = (char *)httpd_get_parm(param_1), pcVar6 == (char *)0x0 ||
             (iVar7 = strcmp(pcVar6,"undefined"), iVar7 == 0))) {
LAB_0042ba60:
        ppuVar16 = ppuVar16 + 4;
        if (*ppuVar16 == (undefined *)0x0) goto LAB_0042bb2c;
      }
      puVar13 = ppuVar16[1];
      if (puVar13 == (undefined *)0x3) {
        sVar10 = strtol(pcVar6,&local_38,10);
        if ((pcVar6 == local_38) || (*local_38 != '\0')) goto LAB_0042bccc;
LAB_0042bd0c:
        if (((int)sVar10 < (int)ppuVar16[2]) || ((int)ppuVar16[3] < (int)sVar10)) {
LAB_0042bccc:
          sprintf(acStack_17d8,PTR_s_The_field___s__is_invalid__Pleas_005d4800,*ppuVar16);
          resmsg_set(acStack_17d8);
          return 0;
        }
      }
      else if (puVar13 < (undefined *)0x4) {
        if (puVar13 == (undefined *)0x1) {
          sVar10 = strlen(pcVar6);
          goto LAB_0042bd0c;
        }
      }
      else {
        if (puVar13 == (undefined *)0x4) {
          iVar7 = sscanf(pcVar6,"%3u.%3u.%3u.%3u",&local_17f0,&local_17ec,&local_17e8,&local_17e4);
          uVar2 = local_17ec;
          uVar3 = local_17e8;
          uVar4 = local_17e4;
          uVar5 = local_17f0;
          if (iVar7 != 4) goto LAB_0042bccc;
        }
        else {
          if (puVar13 != (undefined *)0x5) goto LAB_0042bac4;
          iVar7 = sscanf(pcVar6,"%2x:%2x:%2x:%2x:%2x:%2x",&local_17f0,&local_17ec,&local_17e8,
                         &local_17e4,&local_17e0,&local_17dc);
          if (((iVar7 != 6) || (0xff < local_17f0)) ||
             (uVar2 = local_17e4, uVar3 = local_17e0, uVar4 = local_17dc, uVar5 = local_17e8,
             0xff < local_17ec)) goto LAB_0042bccc;
        }
        if (((0xff < uVar5) || (0xff < uVar2)) || ((0xff < uVar3 || (0xff < uVar4))))
        goto LAB_0042bccc;
      }
LAB_0042bac4:
      if ((param_2 == 0) ||
         ((pcVar8 = (char *)nvram_get(*ppuVar16), pcVar8 != (char *)0x0 &&
          (iVar7 = strcmp(pcVar8,pcVar6), iVar7 == 0)))) goto LAB_0042ba60;
      puVar13 = *ppuVar16;
      if (ppuVar16[1] != (undefined *)0x6) {
        local_34 = 1;
      }
      ppuVar16 = ppuVar16 + 4;
      nvram_set(puVar13,pcVar6);
    } while (*ppuVar16 != (undefined *)0x0);
  }
LAB_0042bb2c:
  if (param_2 == 0) {
    local_34 = 1;
  }
  return local_34;
}

