/* 
 * Function: upgrade_filter_asp 
 * Address: 0x45f20c 
 * Callers:  
 * Callees: 0x40cca0(httpd_get_parm), 0x40f5f4(httpd_cgi_ret) 
 */

void upgrade_filter_asp(int param_1)

{
  char *__src;
  int iVar1;
  int iVar2;
  char *pcVar3;
  undefined4 uVar4;
  undefined4 uVar5;
  undefined4 uVar6;
  undefined4 uVar7;
  undefined4 *puVar8;
  undefined4 *puVar9;
  undefined4 local_418 [4];
  undefined4 local_408;
  undefined1 local_404;
  char acStack_218 [7];
  char acStack_211 [505];
  
  memset(acStack_218,0,0x200);
  __src = (char *)httpd_get_parm(param_1,"path");
  httpd_get_parm(param_1,"name");
  iVar1 = httpd_get_parm(param_1,"time");
  strcpy(acStack_218,__src);
  iVar2 = memcmp(acStack_218,&DAT_0058517c,7);
  pcVar3 = acStack_211;
  if (iVar2 != 0) {
    pcVar3 = acStack_218;
  }
  pcVar3 = strchr(pcVar3,0x2f);
  *pcVar3 = '\0';
  nvram_set("tzk_upgrade_info","");
  nvram_set("tzk_state",&DAT_00584bf0);
  iVar2 = jiffies_get();
  mod_timer(param_1 + 0x19290,iVar2 + 100000);
  sprintf((char *)local_418,"wys wget download %s",__src);
  system((char *)local_418);
  uVar4 = nvram_get("tzk_state");
  iVar2 = J_atoi(uVar4);
  if (iVar2 == 0) {
    if (iVar1 != 0) {
      nvram_set("tzk_time",iVar1);
    }
    jhl_parm_commit();
    local_418[0] = 0x6572227b;
    local_418[1] = 0x303a2274;
    local_418[3] = 0x223a2267;
    local_408 = 0x7d226b6f;
    local_404 = 0;
    local_418[2] = 0x736d222c;
    httpd_cgi_ret(param_1,local_418,0x14,4);
    return;
  }
  puVar9 = local_418;
  puVar8 = &DAT_00587658;
  do {
    uVar4 = *puVar8;
    uVar5 = puVar8[1];
    uVar6 = puVar8[2];
    uVar7 = puVar8[3];
    puVar8 = puVar8 + 4;
    *puVar9 = uVar4;
    puVar9[1] = uVar5;
    puVar9[2] = uVar6;
    puVar9[3] = uVar7;
    puVar9 = puVar9 + 4;
  } while (puVar8 != (undefined4 *)&DAT_00587678);
  *(undefined1 *)puVar9 = 0;
  httpd_cgi_ret(param_1,local_418,0x20,4);
  return;
}

