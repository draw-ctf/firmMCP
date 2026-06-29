/* 
 * Function: upgrade_filter_timeout 
 * Address: 0x459ddc 
 * Callers: 0x459ff0(upgrade_filter_now_asp) 
 * Callees: 0x40f5f4(httpd_cgi_ret) 
 */

void upgrade_filter_timeout(int param_1)

{
  undefined4 uVar1;
  uint uVar2;
  int iVar3;
  undefined4 local_210;
  undefined4 local_20c;
  undefined4 local_208;
  undefined4 local_204;
  undefined4 local_200;
  undefined4 local_1fc;
  undefined4 local_1f8;
  undefined1 local_1f4;
  
  uVar1 = nvram_get("tzk_state");
  uVar2 = J_atoi(uVar1);
  if ((1 < uVar2) && (*(int *)(param_1 + 0x192b0) < 0x1f)) {
    *(int *)(param_1 + 0x192b0) = *(int *)(param_1 + 0x192b0) + 1;
    iVar3 = jiffies_get();
    *(int *)(param_1 + 0x192a0) = param_1;
    *(code **)(param_1 + 0x1929c) = upgrade_filter_timeout;
    *(int *)(param_1 + 0x19298) = iVar3 + 1000;
    add_timer(param_1 + 0x19290);
    return;
  }
  if (uVar2 == 3) {
    killall(&DAT_00586db8,0xf);
    nvram_set("tzk_state","1");
  }
  *(code **)(param_1 + 0x1929c) = httpd_keep_alive_timeout;
  iVar3 = jiffies_get();
  *(int *)(param_1 + 0x19298) = iVar3 + 5000;
  add_timer(param_1 + 0x19290);
  uVar1 = nvram_get("tzk_state");
  iVar3 = J_atoi(uVar1);
  if (iVar3 == 0) {
    jhl_parm_commit();
    iVar3 = sprintf((char *)&local_210,"{ret:%d,msg:\'ok\'}",0);
  }
  else {
    local_1f4 = 0;
    local_20c = 0x6d2c313a;
    local_208 = 0x273a6773;
    local_204 = 0xd8d4c2cf;
    local_200 = 0xf7d5d8cc;
    local_1fc = 0xa7cae2bf;
    local_1f8 = 0x7d27dcb0;
    local_210 = 0x7465727b;
    iVar3 = 0x1c;
  }
  httpd_cgi_ret(param_1,&local_210,iVar3,4);
  return;
}

