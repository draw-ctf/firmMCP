/* 
 * Function: FUN_0042e3f8 
 * Address: 0x42e3f8 
 * Callers:  
 * Callees: 0x40cca0(httpd_get_parm), 0x40f5f4(httpd_cgi_ret) 
 */

void FUN_0042e3f8(int param_1)

{
  int iVar1;
  int iVar2;
  undefined4 uVar3;
  char *pcVar4;
  undefined4 uVar5;
  undefined4 uVar6;
  undefined4 uVar7;
  undefined4 *puVar8;
  char local_210 [4];
  undefined4 local_20c [3];
  char acStack_200 [496];
  
  iVar1 = httpd_get_parm(param_1,"path");
  if (iVar1 != 0) {
    iVar2 = jiffies_get();
    mod_timer(param_1 + 0x19290,iVar2 + 200000);
    sprintf(local_210,"wys version_upgrade %s %s",iVar1,&DAT_00584bf0);
    jhl_system(local_210);
    uVar3 = nvram_get("version_upgrade_state");
    iVar1 = J_atoi(uVar3);
    if (iVar1 == 0) {
      iVar1 = sprintf(local_210,&DAT_0058261c,0);
    }
    else {
      pcVar4 = (char *)nvram_get("version_upgrade_msg");
      if (pcVar4 == (char *)0x0) {
        pcVar4 = "";
      }
      iVar1 = sprintf(local_210,&DAT_005825f4,iVar1,pcVar4);
    }
    httpd_cgi_ret(param_1,local_210,iVar1,4);
    return;
  }
  pcVar4 = local_210;
  puVar8 = &DAT_00582648;
  do {
    uVar3 = *puVar8;
    uVar5 = puVar8[1];
    uVar6 = puVar8[2];
    uVar7 = puVar8[3];
    puVar8 = puVar8 + 4;
    *(undefined4 *)pcVar4 = uVar3;
    *(undefined4 *)(pcVar4 + 4) = uVar5;
    *(undefined4 *)(pcVar4 + 8) = uVar6;
    *(undefined4 *)(pcVar4 + 0xc) = uVar7;
    pcVar4 = pcVar4 + 0x10;
  } while (puVar8 != (undefined4 *)&UNK_00582678);
  *pcVar4 = '\0';
  httpd_cgi_ret(param_1,local_210,0x30,4);
  return;
}

