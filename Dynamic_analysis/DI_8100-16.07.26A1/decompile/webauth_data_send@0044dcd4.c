/* 
 * Function: webauth_data_send 
 * Address: 0x44dcd4 
 * Callers: 0x44df98(webauth_data_timeout) 
 * Callees: 0x40cca0(httpd_get_parm), 0x40f5f4(httpd_cgi_ret) 
 */

void webauth_data_send(int param_1,int param_2)

{
  int iVar1;
  undefined2 *puVar2;
  char *pcVar3;
  undefined4 uVar4;
  undefined4 uVar5;
  undefined4 uVar6;
  undefined4 uVar7;
  undefined4 *puVar8;
  undefined4 *puVar9;
  undefined4 *puVar10;
  undefined4 *puVar11;
  int iVar12;
  undefined4 local_c10 [4];
  undefined4 local_c00;
  undefined4 local_bfc;
  undefined4 local_bf8;
  undefined2 local_bf4;
  char acStack_810 [2048];
  
  iVar1 = httpd_get_parm(param_1,"callback");
  if (param_2 == 1) {
    puVar2 = (undefined2 *)nvram_get("rzgl_redirct_en");
    if (puVar2 == (undefined2 *)0x0) {
      puVar2 = &DAT_00584bf0;
    }
    pcVar3 = (char *)nvram_get("rzgl_redirct_url");
    if (pcVar3 == (char *)0x0) {
      pcVar3 = "";
    }
    iVar12 = sprintf((char *)local_c10,"{ret:0,i:%u,e:\'%s\',l:\'%s\',isto_en:\'%d\'}",
                     *(undefined4 *)(param_1 + 0x1924c),puVar2,pcVar3,0);
    goto joined_r0x0044de3c;
  }
  if (param_2 < 2) {
    if (param_2 == 0) {
      puVar11 = local_c10;
      puVar9 = &DAT_0058583c;
      do {
        uVar4 = *puVar9;
        uVar5 = puVar9[1];
        uVar6 = puVar9[2];
        uVar7 = puVar9[3];
        puVar9 = puVar9 + 4;
        *puVar11 = uVar4;
        puVar11[1] = uVar5;
        puVar11[2] = uVar6;
        puVar11[3] = uVar7;
        puVar11 = puVar11 + 4;
      } while (puVar9 != (undefined4 *)&DAT_0058585c);
      iVar12 = 0x21;
      *(undefined2 *)puVar11 = 0x7d;
      goto joined_r0x0044de3c;
    }
  }
  else {
    if (param_2 == 2) {
      puVar9 = &DAT_00585804;
      puVar11 = local_c10;
      do {
        puVar10 = puVar11;
        puVar8 = puVar9;
        uVar4 = puVar8[1];
        uVar5 = puVar8[2];
        uVar6 = puVar8[3];
        *puVar10 = *puVar8;
        puVar10[1] = uVar4;
        puVar10[2] = uVar5;
        puVar10[3] = uVar6;
        puVar9 = puVar8 + 4;
        puVar11 = puVar10 + 4;
      } while (puVar8 + 4 != (undefined4 *)&UNK_00585834);
      iVar12 = 0x34;
      *(undefined1 *)(puVar10 + 5) = *(undefined1 *)(puVar8 + 5);
      puVar10[4] = 0x7d2721fc;
      goto joined_r0x0044de3c;
    }
    if (param_2 == 4) {
      iVar12 = 0x1d;
      local_c10[0] = 0x7465727b;
      local_bf4 = 0x7d;
      local_c10[1] = 0x6d2c313a;
      local_c10[2] = 0x273a6773;
      local_c10[3] = 0xc4b5e3c4;
      local_c00 = 0xc5bacad5;
      local_bfc = 0xfdb9d1d2;
      local_bf8 = 0x2721dac6;
      goto joined_r0x0044de3c;
    }
  }
  iVar12 = 0x17;
  local_c10[0] = 0x7465727b;
  local_bfc = 0x7d2721;
  local_c10[1] = 0x6d2c313a;
  local_c10[2] = 0x273a6773;
  local_c10[3] = 0xa8b7c7b7;
  local_c00 = 0xbcc2c7b5;
joined_r0x0044de3c:
  if (iVar1 == 0) {
    httpd_cgi_ret(param_1,local_c10,iVar12,4);
    return;
  }
  memset(acStack_810,0,0x800);
  iVar1 = sprintf(acStack_810,"try{%s(%s);}catch(e){}",iVar1,local_c10);
  httpd_cgi_ret(param_1,acStack_810,iVar1,4);
  return;
}

