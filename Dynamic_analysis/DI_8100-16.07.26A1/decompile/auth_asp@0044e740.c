/* 
 * Function: auth_asp 
 * Address: 0x44e740 
 * Callers:  
 * Callees: 0x40cca0(httpd_get_parm), 0x40d4a8(check_client_is_or_not_mobile), 0x40f5f4(httpd_cgi_ret), 0x44e108(webauth_data) 
 */

void auth_asp(int param_1)

{
  char cVar1;
  undefined2 uVar2;
  char *pcVar3;
  char *pcVar4;
  int iVar5;
  int iVar6;
  undefined2 *puVar7;
  undefined4 uVar8;
  undefined4 uVar9;
  undefined4 *puVar10;
  undefined4 *puVar11;
  undefined4 *puVar12;
  undefined4 *puVar13;
  undefined4 uVar14;
  undefined4 local_ce8 [5];
  undefined4 local_cd4;
  undefined4 local_cd0;
  undefined2 local_ccc;
  undefined4 local_8e8;
  undefined4 local_8e4;
  int local_8e0;
  undefined4 local_8dc;
  char acStack_8d8 [64];
  char acStack_898 [64];
  undefined4 local_858;
  undefined4 local_854;
  undefined4 local_850;
  char acStack_820 [2048];
  
  uVar14 = *(undefined4 *)(param_1 + 0x1924c);
  pcVar3 = (char *)httpd_get_parm(param_1,&DAT_005849b8);
  pcVar4 = (char *)httpd_get_parm(param_1,&DAT_00585b94);
  iVar5 = httpd_get_parm(param_1,"callback");
  if ((pcVar3 == (char *)0x0) || (pcVar4 == (char *)0x0)) {
    puVar10 = local_ce8;
    pcVar3 = "{\"ret\":1,\"msg\":\"not user or password err\"}";
    do {
      pcVar4 = pcVar3;
      uVar14 = *(undefined4 *)(pcVar4 + 4);
      uVar8 = *(undefined4 *)(pcVar4 + 8);
      uVar9 = *(undefined4 *)(pcVar4 + 0xc);
      *puVar10 = *(undefined4 *)pcVar4;
      puVar10[1] = uVar14;
      puVar10[2] = uVar8;
      puVar10[3] = uVar9;
      puVar10 = puVar10 + 4;
      pcVar3 = pcVar4 + 0x10;
    } while (pcVar4 + 0x10 != "word err\"}");
    cVar1 = pcVar4[0x1a];
    pcVar3 = "word err\"}";
LAB_0044e9a0:
    uVar14 = *(undefined4 *)pcVar3;
    uVar8 = *(undefined4 *)(pcVar3 + 4);
    uVar2 = *(undefined2 *)(pcVar3 + 8);
    iVar6 = 0x2a;
    *(char *)((int)puVar10 + 10) = cVar1;
    *puVar10 = uVar14;
    puVar10[1] = uVar8;
    *(undefined2 *)(puVar10 + 2) = uVar2;
    goto joined_r0x0044e914;
  }
  memset(&local_8e8,0,200);
  local_8e8 = 0x10;
  local_8dc = 0x12;
  local_8e4 = 0x9c;
  local_858 = uVar14;
  strncpy(acStack_8d8,pcVar3,0x3f);
  strncpy(acStack_898,pcVar4,0x3f);
  local_854 = 0;
  iVar6 = check_client_is_or_not_mobile(param_1);
  if (iVar6 != 0) {
    local_854 = 1;
    iVar6 = jianhl_order_opt_fun(&local_8e8,local_8e4);
    if (iVar6 == 0) goto LAB_0044e878;
LAB_0044e8cc:
    iVar6 = 0x1a;
    local_ce8[0] = 0x6572227b;
    local_ce8[1] = 0x313a2274;
    local_ce8[2] = 0x736d222c;
    local_ce8[3] = 0x223a2267;
    local_ce8[4] = 0xb3cdb5cf;
    local_cd4 = 0xf3ceedb4;
    local_cd0 = CONCAT13(local_cd0._3_1_,0x7d22);
    goto joined_r0x0044e914;
  }
  iVar6 = jianhl_order_opt_fun(&local_8e8,local_8e4);
  if (iVar6 != 0) goto LAB_0044e8cc;
LAB_0044e878:
  if (local_8e0 != 0) goto LAB_0044e8cc;
  switch(local_850) {
  default:
    iVar6 = sprintf((char *)local_ce8,&DAT_00585a38,local_850);
    break;
  case 1:
  case 2:
    puVar13 = local_ce8;
    puVar10 = &DAT_00585a90;
    do {
      puVar11 = puVar10;
      uVar14 = puVar11[1];
      uVar8 = puVar11[2];
      uVar9 = puVar11[3];
      *puVar13 = *puVar11;
      puVar13[1] = uVar14;
      puVar13[2] = uVar8;
      puVar13[3] = uVar9;
      puVar13 = puVar13 + 4;
      puVar10 = puVar11 + 4;
    } while (puVar11 + 4 != &DAT_00585ab0);
    uVar2 = *(undefined2 *)(puVar11 + 6);
    puVar10 = &DAT_00585ab0;
    goto LAB_0044eaf8;
  case 3:
    puVar10 = &DAT_00585abc;
    puVar13 = local_ce8;
    do {
      puVar12 = puVar13;
      puVar11 = puVar10;
      uVar14 = puVar11[1];
      uVar8 = puVar11[2];
      uVar9 = puVar11[3];
      *puVar12 = *puVar11;
      puVar12[1] = uVar14;
      puVar12[2] = uVar8;
      puVar12[3] = uVar9;
      puVar10 = puVar11 + 4;
      puVar13 = puVar12 + 4;
    } while (puVar11 + 4 != (undefined4 *)&UNK_00585aec);
    iVar6 = 0x37;
    puVar12[5] = puVar11[5];
    puVar12[4] = 0xb1d4edc0;
    break;
  case 4:
  case 5:
  case 0xc:
  case 0xe:
    iVar6 = 0x1b;
    local_ce8[0] = 0x6572227b;
    local_cd0 = 0x7d2221;
    local_ce8[1] = 0x313a2274;
    local_ce8[2] = 0x736d222c;
    local_ce8[3] = 0x223a2267;
    local_ce8[4] = 0xa8b7c7b7;
    local_cd4 = 0xbcc2c7b5;
    break;
  case 7:
    puVar10 = &DAT_00585af4;
    puVar13 = local_ce8;
    do {
      puVar12 = puVar13;
      puVar11 = puVar10;
      uVar14 = puVar11[1];
      uVar8 = puVar11[2];
      uVar9 = puVar11[3];
      *puVar12 = *puVar11;
      puVar12[1] = uVar14;
      puVar12[2] = uVar8;
      puVar12[3] = uVar9;
      puVar10 = puVar11 + 4;
      puVar13 = puVar12 + 4;
    } while (puVar11 + 4 != &DAT_00585b14);
    uVar2 = *(undefined2 *)(puVar11 + 5);
    iVar6 = 0x26;
    *(undefined1 *)((int)puVar12 + 0x16) = *(undefined1 *)((int)puVar11 + 0x16);
    puVar12[4] = 0xbcc2c7b5;
    *(undefined2 *)(puVar12 + 5) = uVar2;
    break;
  case 8:
    puVar13 = local_ce8;
    puVar10 = &DAT_00585b1c;
    do {
      puVar11 = puVar10;
      uVar14 = puVar11[1];
      uVar8 = puVar11[2];
      uVar9 = puVar11[3];
      *puVar13 = *puVar11;
      puVar13[1] = uVar14;
      puVar13[2] = uVar8;
      puVar13[3] = uVar9;
      puVar13 = puVar13 + 4;
      puVar10 = puVar11 + 4;
    } while (puVar11 + 4 != &DAT_00585b3c);
    uVar2 = *(undefined2 *)(puVar11 + 6);
    puVar10 = &DAT_00585b3c;
LAB_0044eaf8:
    uVar14 = *puVar10;
    uVar8 = puVar10[1];
    iVar6 = 0x29;
    *(undefined2 *)(puVar13 + 2) = uVar2;
    *puVar13 = uVar14;
    puVar13[1] = uVar8;
    break;
  case 9:
    puVar10 = local_ce8;
    puVar13 = &DAT_00585b48;
    do {
      puVar11 = puVar13;
      uVar14 = puVar11[1];
      uVar8 = puVar11[2];
      uVar9 = puVar11[3];
      *puVar10 = *puVar11;
      puVar10[1] = uVar14;
      puVar10[2] = uVar8;
      puVar10[3] = uVar9;
      puVar10 = puVar10 + 4;
      puVar13 = puVar11 + 4;
    } while (puVar11 + 4 != &DAT_00585b68);
    cVar1 = *(char *)((int)puVar11 + 0x1a);
    pcVar3 = (char *)&DAT_00585b68;
    goto LAB_0044e9a0;
  case 10:
    iVar6 = 0x1d;
    local_ce8[0] = 0x7465727b;
    local_ccc = 0x7d;
    local_ce8[1] = 0x6d2c313a;
    local_ce8[2] = 0x273a6773;
    local_ce8[3] = 0xc4b5e3c4;
    local_ce8[4] = 0xc5bacad5;
    local_cd4 = 0xfdb9d1d2;
    local_cd0 = 0x2721dac6;
    break;
  case 0xb:
  case 0x10:
    puVar7 = (undefined2 *)nvram_get("rzgl_redirct_en");
    if (puVar7 == (undefined2 *)0x0) {
      puVar7 = &DAT_00584bf0;
    }
    pcVar3 = (char *)nvram_get("rzgl_redirct_url");
    if (pcVar3 == (char *)0x0) {
      pcVar3 = "";
    }
    iVar6 = sprintf((char *)local_ce8,
                    "{\"ret\":0,\"u\":\"%s\",\"i\":%u,\"e\":\"%s\",\"l\":\"%s\",\"isto_en\":\"%d\"}"
                    ,acStack_8d8,local_858,puVar7,pcVar3,0);
    break;
  case 0xf:
    webauth_data(param_1);
    return;
  }
joined_r0x0044e914:
  if (iVar5 == 0) {
    pcVar3 = (char *)local_ce8;
  }
  else {
    pcVar3 = acStack_820;
    memset(pcVar3,0,0x800);
    iVar6 = sprintf(pcVar3,"try{%s(%s);}catch(e){}",iVar5,local_ce8);
  }
  httpd_cgi_ret(param_1,pcVar3,iVar6,4);
  return;
}

