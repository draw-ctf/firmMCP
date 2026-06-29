/* 
 * Function: chk_qq_asp 
 * Address: 0x4680c0 
 * Callers:  
 * Callees: 0x40cca0(httpd_get_parm), 0x467e1c(chk_qq_data) 
 */

void chk_qq_asp(undefined4 param_1)

{
  char *pcVar1;
  int iVar2;
  undefined2 *puVar3;
  undefined *puVar4;
  undefined *puVar5;
  undefined4 uVar6;
  undefined1 auStack_19030 [102400];
  undefined *local_30;
  undefined4 local_2c;
  undefined *local_28;
  undefined4 local_24;
  
  pcVar1 = (char *)httpd_get_parm(param_1,&DAT_0057e6f4);
  if (pcVar1 == (char *)0x0) {
    puVar3 = (undefined2 *)httpd_get_parm(param_1,"act");
    pcVar1 = (char *)httpd_get_parm(param_1,&DAT_0058811c);
    if (puVar3 == (undefined2 *)0x0) {
      puVar3 = &DAT_00584bf0;
    }
    if (pcVar1 == (char *)0x0) {
      pcVar1 = " ";
    }
    nvram_set("chkqq_act",puVar3);
    nvram_set("chkqq_qq",pcVar1);
LAB_00468218:
    chk_qq_run();
  }
  else {
    iVar2 = strcmp(pcVar1,"def");
    if (iVar2 == 0) {
      puVar3 = (undefined2 *)httpd_get_parm(param_1,"act");
      if (puVar3 == (undefined2 *)0x0) {
        puVar3 = &DAT_00584bf0;
      }
      nvram_set("chkqq_act",puVar3);
      goto LAB_00468218;
    }
    iVar2 = strcmp(pcVar1,"add");
    if (iVar2 == 0) {
      puVar4 = (undefined *)httpd_get_parm(param_1,"name");
      puVar5 = (undefined *)httpd_get_parm(param_1,&DAT_0058811c);
      uVar6 = httpd_get_parm(param_1,"mode");
      if (puVar4 == (undefined *)0x0) {
        puVar4 = &DAT_00580634;
      }
      if (puVar5 == (undefined *)0x0) {
        puVar5 = &DAT_00588120;
      }
      if ((puVar4 == (undefined *)0x0) || (puVar5 == (undefined *)0x0)) goto LAB_004681a0;
      local_24 = 0;
      local_30 = puVar5;
      local_2c = uVar6;
      local_28 = puVar4;
      uVar6 = jhl_nv_get_def("chkqq_qq");
      iVar2 = strdb_del(uVar6,auStack_19030,puVar5,0,0x3e,0x3c,2);
      if (iVar2 == 1) {
        nvram_set("chkqq_qq",auStack_19030);
      }
      uVar6 = jhl_nv_get_def("chkqq_qq");
      iVar2 = strdb_add(uVar6,auStack_19030,&local_30,3,0x3e,0x3c);
      if (iVar2 != 0) {
        nvram_set("chkqq_qq",auStack_19030);
      }
      goto LAB_00468218;
    }
    iVar2 = strcmp(pcVar1,"del");
    if (iVar2 == 0) {
      httpd_get_parm(param_1,"name");
      iVar2 = httpd_get_parm(param_1,&DAT_00588118);
      if (iVar2 != 0) {
        uVar6 = jhl_nv_get_def("chkqq_qq");
        iVar2 = strdb_del(uVar6,auStack_19030,iVar2,0,0x3e,0x3c,2);
        if (iVar2 == 1) {
          nvram_set("chkqq_qq",auStack_19030);
          goto LAB_00468218;
        }
      }
    }
    else {
      iVar2 = strcmp(pcVar1,"mod");
      if (iVar2 == 0) {
        puVar4 = (undefined *)httpd_get_parm(param_1,"name");
        iVar2 = httpd_get_parm(param_1,&DAT_00588118);
        puVar5 = (undefined *)httpd_get_parm(param_1,&DAT_0058811c);
        uVar6 = httpd_get_parm(param_1,"mode");
        if ((puVar4 == (undefined *)0x0) || (puVar5 == (undefined *)0x0)) goto LAB_004681a0;
        local_24 = 0;
        local_30 = puVar5;
        local_2c = uVar6;
        local_28 = puVar4;
        if (iVar2 != 0) {
          uVar6 = jhl_nv_get_def("chkqq_qq");
          iVar2 = strdb_del(uVar6,auStack_19030,iVar2,0,0x3e,0x3c,2);
          if (iVar2 == 1) {
            nvram_set("chkqq_qq",auStack_19030);
          }
        }
        uVar6 = jhl_nv_get_def("chkqq_qq");
        iVar2 = strdb_del(uVar6,auStack_19030,puVar5,0,0x3e,0x3c,2);
        if (iVar2 == 1) {
          nvram_set("chkqq_qq",auStack_19030);
        }
        uVar6 = jhl_nv_get_def("chkqq_qq");
        iVar2 = strdb_add(uVar6,auStack_19030,&local_30,3,0x3e,0x3c);
        if (iVar2 != 0) {
          nvram_set("chkqq_qq",auStack_19030);
        }
        goto LAB_00468218;
      }
    }
  }
  jhl_parm_commit();
LAB_004681a0:
  chk_qq_data(param_1);
  return;
}

