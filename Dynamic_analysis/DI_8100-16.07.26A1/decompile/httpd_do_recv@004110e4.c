/* 
 * Function: httpd_do_recv 
 * Address: 0x4110e4 
 * Callers: 0x413864(httpd_poll) 
 * Callees: 0x40c860(FUN_0040c860), 0x40ca38(httpd_formdata_parse), 0x40d83c(httpd_do_wwwparm), 0x40dfd4(httpd_check_user), 0x413330(mem_malloc), 0x413624(httpd_conn_close), 0x416ea0(get_name_hash) 
 */

undefined4 httpd_do_recv(int param_1)

{
  undefined4 uVar1;
  char *pcVar2;
  ssize_t sVar3;
  int iVar4;
  void *__dest;
  char cVar5;
  int iVar6;
  uint uVar7;
  char *pcVar8;
  char *pcVar9;
  size_t __n;
  code *UNRECOVERED_JUMPTABLE_00;
  
  switch(*(undefined1 *)(param_1 + 0x19)) {
  case 0:
    sVar3 = recv(*(int *)(param_1 + 0x19240),(void *)(*(int *)(param_1 + 0x19220) + param_1 + 0x220)
                 ,0x18fff - *(int *)(param_1 + 0x19220),0);
    if (0 < sVar3) {
      iVar4 = *(int *)(param_1 + 0x19220) + sVar3;
      pcVar8 = (char *)(param_1 + 0x220);
      *(undefined1 *)(iVar4 + param_1 + 0x220) = 0;
      *(int *)(param_1 + 0x19220) = iVar4;
      pcVar2 = strstr(pcVar8,"\r\n\r\n");
      if (pcVar2 == (char *)0x0) {
        iVar4 = jiffies_get();
LAB_004115a8:
        mod_timer(param_1 + 0x19290,iVar4 + 2000);
        return 0;
      }
      *(char **)(param_1 + 0x1925c) = pcVar2 + (-0x21c - param_1);
      (pcVar2 + (-0x21c - param_1))[param_1 + 0x21f] = '\0';
      iVar4 = memcmp(pcVar8,&DAT_004877bc,4);
      if (iVar4 == 0) {
        UNRECOVERED_JUMPTABLE_00 = httpd_dowith_get;
        *(undefined1 *)(param_1 + 0x18) = 1;
        *(undefined1 *)(param_1 + 0x1b) = 0;
        goto LAB_0041147c;
      }
      iVar4 = memcmp(pcVar8,"POST ",5);
      if (iVar4 == 0) {
        cVar5 = *(char *)(param_1 + 0x225);
        pcVar8 = (char *)(param_1 + 0x225);
        *(undefined1 *)(param_1 + 0x18) = 2;
        *(undefined1 *)(param_1 + 0x1b) = 0;
        *(char **)(param_1 + 0x1c) = pcVar8;
        pcVar2 = pcVar8;
        if (cVar5 == ' ') {
          cVar5 = *pcVar8;
        }
        else if ((cVar5 != '?') && (cVar5 != '\0')) {
          while( true ) {
            pcVar2 = pcVar2 + 1;
            cVar5 = *pcVar2;
            if (cVar5 == ' ') break;
            if ((cVar5 == '?') || (cVar5 == '\0')) break;
          }
        }
        pcVar9 = (char *)0x0;
        if (cVar5 == '?') {
          pcVar9 = pcVar2 + 1;
        }
        if (cVar5 != '\0') {
          *pcVar2 = '\0';
          pcVar8 = *(char **)(param_1 + 0x1c);
          pcVar2 = pcVar2 + 1;
        }
        FUN_0040c860(pcVar8);
        *(undefined4 *)(param_1 + 0x20) = 0;
        if (pcVar9 != (char *)0x0) {
          cVar5 = *pcVar2;
          while ((cVar5 != '\0' && (cVar5 != ' '))) {
            pcVar2 = pcVar2 + 1;
            cVar5 = *pcVar2;
          }
          *pcVar2 = '\0';
          httpd_formdata_parse(param_1,pcVar9,0);
          pcVar2 = pcVar2 + 1;
        }
        httpd_do_wwwparm(param_1,pcVar2);
        if (((*(uint *)(param_1 + 0x10) >> 7 ^ 1) & 1) == 0) {
          pcVar2 = (char *)(*(int *)(param_1 + 0x1c) + 1);
          if (*(char *)(*(int *)(param_1 + 0x1c) + 1) != '\0') {
            uVar1 = get_name_hash(pcVar2);
            iVar4 = httpd_find_ext_cgi(pcVar2,uVar1);
            if (iVar4 != 0) {
              __n = *(int *)(param_1 + 0x19220) - *(int *)(param_1 + 0x1925c);
              iVar6 = httpd_check_user(param_1,*(undefined4 *)(iVar4 + 8));
              if (iVar6 != 0) {
                return 0;
              }
              UNRECOVERED_JUMPTABLE_00 = *(code **)(iVar4 + 0x10);
              *(code **)(param_1 + 0x192a4) = UNRECOVERED_JUMPTABLE_00;
              iVar4 = strcmp(pcVar2,"upload_manage/upload.htm");
              if (iVar4 == 0) goto joined_r0x00411668;
              *(uint *)(param_1 + 0x192ac) =
                   (*(uint *)(param_1 + 0x19268) - (*(uint *)(param_1 + 0x19268) & 0x3ff)) + 0x401;
              __dest = (void *)mem_malloc();
              *(void **)(param_1 + 0x192a8) = __dest;
              if (__dest != (void *)0x0) {
                if (0 < (int)__n) {
                  memcpy(__dest,(void *)(*(int *)(param_1 + 0x1925c) + param_1 + 0x220),__n);
                  *(undefined1 *)(*(int *)(param_1 + 0x192a8) + __n) = 0;
                }
                *(undefined1 *)(param_1 + 0x19) = 6;
                if (*(int *)(param_1 + 0x19220) == 0x19000) {
                  *(size_t *)(param_1 + 0x19220) = __n;
                  sVar3 = recv(*(int *)(param_1 + 0x19240),
                               (void *)(*(int *)(param_1 + 0x192a8) + __n),
                               (*(int *)(param_1 + 0x192ac) - __n) - 1,0);
                  if (sVar3 < 1) break;
                  iVar4 = *(int *)(param_1 + 0x19220) + sVar3;
                  *(int *)(param_1 + 0x19220) = iVar4;
                  *(undefined1 *)(*(int *)(param_1 + 0x192a8) + iVar4) = 0;
                }
                else {
                  *(size_t *)(param_1 + 0x19220) = __n;
                }
                if (*(uint *)(param_1 + 0x19220) < *(uint *)(param_1 + 0x19268)) {
                  iVar4 = jiffies_get();
                  goto LAB_00411698;
                }
                if (*(uint *)(param_1 + 0x19268) != 0) {
                  httpd_formdata_parse(param_1,*(int *)(param_1 + 0x1925c) + param_1 + 0x220,1);
                }
                goto LAB_0041156c;
              }
              break;
            }
          }
          if (*(int *)(param_1 + 0x19220) != 0x19000) {
            if (*(uint *)(param_1 + 0x19268) <= 0x19000U - *(int *)(param_1 + 0x1925c)) {
              if (*(uint *)(param_1 + 0x19268) <=
                  (uint)(*(int *)(param_1 + 0x19220) - *(int *)(param_1 + 0x1925c))) {
                iVar4 = jiffies_get();
                mod_timer(param_1 + 0x19290,iVar4 + 5000);
                UNRECOVERED_JUMPTABLE_00 = httpd_dowith_post;
LAB_0041147c:
                    /* WARNING: Could not recover jumptable at 0x00411494. Too many branches */
                    /* WARNING: Treating indirect jump as call */
                uVar1 = (*UNRECOVERED_JUMPTABLE_00)(param_1);
                return uVar1;
              }
              *(undefined1 *)(param_1 + 0x19) = 1;
              iVar4 = jiffies_get();
LAB_00411698:
              mod_timer(param_1 + 0x19290,iVar4 + 15000);
              return 0;
            }
          }
          goto LAB_00411178;
        }
      }
    }
    break;
  case 1:
    sVar3 = recv(*(int *)(param_1 + 0x19240),(void *)(*(int *)(param_1 + 0x19220) + param_1 + 0x220)
                 ,0x18fff - *(int *)(param_1 + 0x19220),0);
    if (0 < sVar3) {
      iVar6 = *(int *)(param_1 + 0x1925c);
      uVar7 = *(uint *)(param_1 + 0x19268);
      iVar4 = *(int *)(param_1 + 0x19220) + sVar3;
      *(undefined1 *)(iVar4 + param_1 + 0x220) = 0;
      *(int *)(param_1 + 0x19220) = iVar4;
      UNRECOVERED_JUMPTABLE_00 = httpd_dowith_post;
      if ((uint)(iVar4 - iVar6) < uVar7) {
        iVar4 = jiffies_get();
        goto LAB_004115a8;
      }
      goto LAB_0041147c;
    }
    break;
  case 5:
  case 7:
  case 8:
    UNRECOVERED_JUMPTABLE_00 = *(code **)(param_1 + 0x192a4);
joined_r0x00411668:
    if (UNRECOVERED_JUMPTABLE_00 != (code *)0x0) {
                    /* WARNING: Could not recover jumptable at 0x0041116c. Too many branches */
                    /* WARNING: Treating indirect jump as call */
      uVar1 = (*UNRECOVERED_JUMPTABLE_00)(param_1);
      return uVar1;
    }
    break;
  case 6:
    sVar3 = recv(*(int *)(param_1 + 0x19240),
                 (void *)(*(int *)(param_1 + 0x192a8) + *(int *)(param_1 + 0x19220)),
                 (*(int *)(param_1 + 0x192ac) - *(int *)(param_1 + 0x19220)) - 1,0);
    if (0 < sVar3) {
      iVar4 = *(int *)(param_1 + 0x19220) + sVar3;
      *(int *)(param_1 + 0x19220) = iVar4;
      *(undefined1 *)(*(int *)(param_1 + 0x192a8) + iVar4) = 0;
      if (*(uint *)(param_1 + 0x19220) < *(uint *)(param_1 + 0x19268)) {
        iVar4 = jiffies_get();
        mod_timer(param_1 + 0x19290,iVar4 + 20000);
        return 0;
      }
      httpd_formdata_parse(param_1,*(undefined4 *)(param_1 + 0x192a8),1);
LAB_0041156c:
      UNRECOVERED_JUMPTABLE_00 = *(code **)(param_1 + 0x192a4);
      goto joined_r0x00411668;
    }
  }
LAB_00411178:
  httpd_conn_close(param_1);
  return 0xffffffff;
}

