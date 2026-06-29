/* 
 * Function: FUN_0042a6fc 
 * Address: 0x42a6fc 
 * Callers:  
 * Callees: 0x40f5f4(httpd_cgi_ret), 0x413330(mem_malloc), 0x41660c(httpd_conn_check_user) 
 */

void FUN_0042a6fc(int param_1)

{
  undefined1 uVar1;
  undefined2 uVar2;
  char *pcVar3;
  int iVar4;
  undefined4 uVar5;
  undefined4 uVar6;
  undefined4 uVar7;
  undefined4 *puVar8;
  undefined4 *puVar9;
  undefined4 *puVar10;
  undefined4 *puVar11;
  undefined *puVar12;
  undefined4 local_898 [5];
  undefined2 uStack_884;
  undefined1 auStack_882 [80];
  undefined4 local_832 [19];
  undefined1 local_7e3;
  undefined1 local_7e2;
  undefined1 local_7e1;
  undefined4 local_498 [7];
  undefined2 auStack_47c [498];
  char local_98 [4];
  char local_94 [4];
  char local_90 [4];
  char local_8c [4];
  char local_88 [4];
  char local_84 [2];
  char local_82;
  undefined *local_30;
  undefined4 local_2c;
  
  puVar12 = &UNK_005816a8;
  pcVar3 = (char *)nvram_get("SHIBIE_menu");
  if ((pcVar3 == (char *)0x0) || (*pcVar3 == '\0')) {
    local_30 = PTR_s_shibie_init_sh_005d45f4;
    local_2c = DAT_005d45f8;
    _eval(&local_30,0,0,0);
    nvram_get("SHIBIE_menu");
  }
  local_498[0]._0_2_ = 0x20;
  local_898[0]._0_2_ = 0x20;
  puVar8 = &DAT_005816e4;
  puVar9 = local_898;
  do {
    puVar11 = puVar9;
    puVar10 = puVar8;
    uVar5 = puVar10[1];
    uVar6 = puVar10[2];
    uVar7 = puVar10[3];
    *puVar11 = *puVar10;
    puVar11[1] = uVar5;
    puVar11[2] = uVar6;
    puVar11[3] = uVar7;
    puVar8 = puVar10 + 4;
    puVar9 = puVar11 + 4;
  } while (puVar10 + 4 != (undefined4 *)&UNK_00581744);
  uVar1 = *(undefined1 *)((int)puVar10 + 0x16);
  puVar9 = &DAT_0058174c;
  *(undefined2 *)(puVar11 + 5) = *(undefined2 *)(puVar10 + 5);
  *(undefined1 *)((int)puVar11 + 0x16) = uVar1;
  puVar11[4] = 0xa7bbc3d3;
  puVar8 = local_832;
  do {
    uVar5 = puVar9[1];
    uVar6 = puVar9[2];
    *puVar8 = *puVar9;
    puVar8[1] = uVar5;
    uVar5 = puVar9[3];
    puVar8[2] = uVar6;
    puVar9 = puVar9 + 4;
    puVar8[3] = uVar5;
    puVar8 = puVar8 + 4;
  } while (puVar9 != &DAT_0058179c);
  local_7e3 = 0x5d;
  local_7e2 = 0x7d;
  local_7e1 = 0;
  puVar8 = local_498;
  puVar9 = &DAT_0058179c;
  do {
    puVar11 = puVar9;
    puVar10 = puVar8;
    uVar5 = puVar11[1];
    uVar6 = puVar11[2];
    uVar7 = puVar11[3];
    *puVar10 = *puVar11;
    puVar10[1] = uVar5;
    puVar10[2] = uVar6;
    puVar10[3] = uVar7;
    puVar8 = puVar10 + 4;
    puVar9 = puVar11 + 4;
  } while (puVar11 + 4 != (undefined4 *)&DAT_0058184c);
  uVar5 = puVar11[5];
  uVar2 = *(undefined2 *)(puVar11 + 7);
  uVar6 = puVar11[6];
  puVar10[4] = 0x4e50564f;
  puVar10[5] = uVar5;
  *(undefined2 *)(puVar10 + 7) = uVar2;
  puVar10[6] = uVar6;
  httpd_conn_check_user(param_1);
  if (*(int *)(param_1 + 0x192c0) < 4) {
    puVar12 = &DAT_0058185c;
  }
  pcVar3 = (char *)mem_malloc(0x316a0);
  if (pcVar3 == (char *)0x0) {
    local_98[0] = '{';
    local_98[1] = 'e';
    local_98[2] = 'r';
    local_98[3] = 'r';
    local_94[0] = ':';
    local_94[1] = '\'';
    local_94[2] = 'm';
    local_94[3] = 'e';
    local_8c[0] = 'l';
    local_8c[1] = 'l';
    local_8c[2] = 'o';
    local_8c[3] = 'c';
    local_82 = '\0';
    local_90[0] = 'm';
    local_90[1] = '_';
    local_90[2] = 'm';
    local_90[3] = 'a';
    local_88[0] = ' ';
    local_88[1] = 'e';
    local_88[2] = 'r';
    local_88[3] = 'r';
    local_84[0] = '\'';
    local_84[1] = '}';
    httpd_cgi_ret(param_1,local_98,0x16,4);
    return;
  }
  get_wans_num();
  iVar4 = sprintf(pcVar3,menu_js_str,puVar12," "," ",local_898,local_498,&DAT_00581890," ",
                  &DAT_0058196c," "," ",&DAT_00581a4c);
  httpd_cgi_ret(param_1,pcVar3,iVar4,8);
  return;
}

