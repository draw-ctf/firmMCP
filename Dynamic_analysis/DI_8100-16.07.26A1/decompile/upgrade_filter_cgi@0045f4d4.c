/* 
 * Function: upgrade_filter_cgi 
 * Address: 0x45f4d4 
 * Callers:  
 * Callees: 0x40cca0(httpd_get_parm), 0x40f5f4(httpd_cgi_ret), 0x42c770(find_file_head), 0x42c7c8(find_file_end) 
 */

void upgrade_filter_cgi(int param_1)

{
  undefined4 *puVar1;
  undefined4 *puVar2;
  int iVar3;
  void *__ptr;
  FILE *__s;
  undefined4 uVar4;
  undefined4 uVar5;
  undefined4 uVar6;
  undefined4 *puVar7;
  undefined4 *puVar8;
  int iVar9;
  char *pcVar10;
  undefined4 local_c20 [2];
  undefined2 local_c18 [2];
  undefined4 local_c14 [253];
  char acStack_820 [2048];
  
  pcVar10 = "Error reading file";
  httpd_get_parm(param_1,"name");
  iVar3 = httpd_get_parm(param_1,"time");
  iVar9 = *(int *)(param_1 + 0x19220);
  __ptr = (void *)find_file_head(param_1,*(undefined4 *)(param_1 + 0x192a8),iVar9);
  if (__ptr != (void *)0x0) {
    iVar9 = find_file_end(param_1,__ptr,iVar9 - ((int)__ptr - *(int *)(param_1 + 0x192a8)));
    if (iVar9 != 0) {
      if (iVar9 - (int)__ptr < 0x400) {
        pcVar10 = "Invalid file";
      }
      else {
        __s = fopen("/tmp/upgrade/upgrade_file","w");
        if (__s == (FILE *)0x0) {
          pcVar10 = "Unable to Open ko";
        }
        else {
          fwrite(__ptr,1,iVar9 - (int)__ptr,__s);
          fclose(__s);
          iVar9 = jiffies_get();
          mod_timer(param_1 + 0x19290,iVar9 + 100000);
          iVar9 = wayos_file_upgrade("/tmp/upgrade","upgrade_file");
          if (iVar9 == 0) {
            if (iVar3 != 0) {
              nvram_set("tzk_time",iVar3);
            }
            nvram_set("tzk_state",&DAT_00584bf0);
            jhl_parm_commit();
            nvram_set("tzk_upgrade_info","");
            local_c20[0] = 0xc2d0fcb8;
            local_c20[1] = 0xa6b9c9b3;
            local_c18[0] = 0x21;
            iVar3 = sprintf(acStack_820,&DAT_005876a8,local_c20,local_c20);
            httpd_cgi_ret(param_1,acStack_820,iVar3,4);
            return;
          }
          nvram_set("tzk_state","1");
          jhl_parm_commit();
        }
      }
    }
  }
  printf("%s",pcVar10);
  puVar1 = &DAT_0058767c;
  puVar2 = local_c20;
  do {
    puVar8 = puVar2;
    puVar7 = puVar1;
    uVar4 = puVar7[1];
    uVar5 = puVar7[2];
    uVar6 = puVar7[3];
    *puVar8 = *puVar7;
    puVar8[1] = uVar4;
    puVar8[2] = uVar5;
    puVar8[3] = uVar6;
    puVar1 = puVar7 + 4;
    puVar2 = puVar8 + 4;
  } while (puVar7 + 4 != &DAT_0058769c);
  uVar5 = puVar7[5];
  uVar4 = puVar7[6];
  puVar8[4] = 0xeed7c9d3;
  puVar8[5] = uVar5;
  puVar8[6] = uVar4;
  iVar3 = sprintf(acStack_820,&DAT_005876a8,local_c20,local_c20);
  httpd_cgi_ret(param_1,acStack_820,iVar3,4);
  return;
}

