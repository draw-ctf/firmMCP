/* 
 * Function: FUN_00449ea0 
 * Address: 0x449ea0 
 * Callers:  
 * Callees: 0x40cca0(httpd_get_parm), 0x449ab8(change_user_speed), 0x449de0(user_speed_data) 
 */

void FUN_00449ea0(undefined4 param_1)

{
  char *__src;
  char *pcVar1;
  char *pcVar2;
  char *pcVar3;
  char *pcVar4;
  int iVar5;
  int iVar6;
  size_t sVar7;
  undefined4 uVar8;
  undefined4 uVar9;
  int iVar10;
  int iVar11;
  undefined4 uVar12;
  undefined4 uVar13;
  undefined4 *puVar14;
  char *__dest;
  undefined1 *puVar15;
  char acStack_36839 [102401];
  char acStack_1d838 [94208];
  undefined1 auStack_6838 [8192];
  undefined1 local_4838 [4096];
  undefined1 local_3838 [2048];
  undefined1 local_3038 [4096];
  undefined1 auStack_2038 [2048];
  undefined4 local_1838 [1024];
  undefined4 local_838;
  undefined4 local_834;
  undefined4 local_830;
  int local_38;
  undefined1 *local_34;
  char *local_30;
  char *local_2c;
  
  __dest = acStack_36839 + 1;
  memset(__dest,0,0x19000);
  memset(acStack_1d838,0,0x19000);
  __src = (char *)httpd_get_parm(param_1,&DAT_0057fdc4);
  pcVar1 = (char *)httpd_get_parm(param_1,"mod_old");
  pcVar2 = (char *)httpd_get_parm(param_1,"mod_new");
  pcVar3 = (char *)httpd_get_parm(param_1,&DAT_0057fda8);
  pcVar4 = (char *)nvram_get("user_speed_list");
  if (pcVar4 == (char *)0x0) {
    pcVar4 = "";
  }
  strcpy(acStack_36839 + 1,pcVar4);
  if ((__src != (char *)0x0) && (*__src != '\0')) {
    pcVar4 = strrchr(acStack_36839 + 1,0x3c);
    sVar7 = strlen(acStack_36839 + 1);
    if (pcVar4 != acStack_36839 + sVar7) {
      strcat(__dest,"<");
    }
    strcat(__dest,__src);
  }
  if ((((pcVar1 != (char *)0x0) && (*pcVar1 != '\0')) && (pcVar2 != (char *)0x0)) &&
     (*pcVar2 != '\0')) {
    iVar5 = split_string(pcVar1,0x3c,local_4838,0x400);
    local_38 = split_string(pcVar2,0x3c,local_3038,0x400);
    iVar6 = 0;
    if ((0 < iVar5) && (puVar15 = auStack_6838, iVar5 == local_38)) {
      local_30 = acStack_1d838;
      local_2c = acStack_1d838;
      local_34 = puVar15;
      do {
        iVar10 = split_string(*(undefined4 *)(puVar15 + 0x2000),0x7c,local_3838,0x200);
        iVar11 = split_string(*(undefined4 *)(puVar15 + 0x3800),0x7c,auStack_2038,0x200);
        if ((iVar10 == 3) && (iVar11 == 3)) {
          nvparm_mod_str(__dest,0x3c,0,*(undefined4 *)(local_34 + 0x3000),
                         *(undefined4 *)(local_34 + 0x4804),1,0x7c,0,local_30);
          sVar7 = strlen(__dest);
          memset(__dest,0,sVar7);
          strcpy(__dest,local_30);
          sVar7 = strlen(local_30);
          memset(local_2c,0,sVar7);
          nvparm_mod_str(__dest,0x3c,0,*(undefined4 *)(local_34 + 0x3000),
                         *(undefined4 *)(local_34 + 0x4808),2,0x7c,0,local_30);
          sVar7 = strlen(__dest);
          memset(__dest,0,sVar7);
          strcpy(__dest,local_30);
          sVar7 = strlen(local_30);
          memset(local_2c,0,sVar7);
          uVar8 = J_atoi(*(undefined4 *)(local_34 + 0x3004));
          uVar9 = J_atoi(*(undefined4 *)(local_34 + 0x3008));
          uVar12 = J_atoi(*(undefined4 *)(local_34 + 0x4804));
          uVar13 = J_atoi(*(undefined4 *)(local_34 + 0x4808));
          change_user_speed(uVar8,uVar9,uVar12,uVar13);
        }
        iVar6 = iVar6 + 1;
        puVar15 = puVar15 + 4;
      } while ((iVar6 < iVar5) && (iVar5 == local_38));
    }
  }
  if ((pcVar3 != (char *)0x0) && (*pcVar3 != '\0')) {
    puVar14 = local_1838;
    iVar5 = split_string(pcVar3,0x3c,puVar14,0x400);
    if (0 < iVar5) {
      do {
        iVar6 = split_string(*puVar14,0x7c,&local_838,0x200);
        iVar5 = iVar5 + -1;
        puVar14 = puVar14 + 1;
        if (iVar6 == 3) {
          nvparm_del_str(__dest,0x3c,0,local_838,0x7c,0,acStack_1d838);
          sVar7 = strlen(__dest);
          memset(__dest,0,sVar7);
          strcpy(__dest,acStack_1d838);
          sVar7 = strlen(acStack_1d838);
          memset(acStack_1d838,0,sVar7);
          uVar8 = J_atoi(local_834);
          uVar9 = J_atoi(local_830);
          change_user_speed(uVar8,uVar9,0,0);
        }
      } while (iVar5 != 0);
    }
  }
  jhl_parm_set("user_speed_list",acStack_36839 + 1);
  jhl_parm_commit();
  user_speed_data(param_1);
  return;
}

