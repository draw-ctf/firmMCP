/* 
 * Function: arp_sys_asp 
 * Address: 0x43e550 
 * Callers:  
 * Callees: 0x40cca0(httpd_get_parm), 0x40f5f4(httpd_cgi_ret) 
 */

void arp_sys_asp(undefined4 param_1)

{
  undefined *puVar1;
  undefined *puVar2;
  undefined *puVar3;
  char *pcVar4;
  undefined *puVar5;
  char *__src;
  undefined4 local_210;
  undefined4 local_20c;
  undefined4 local_208;
  undefined4 local_204;
  undefined4 local_200;
  undefined1 local_1fc;
  char acStack_148 [256];
  undefined *local_48;
  undefined *local_44;
  undefined *local_40;
  undefined *local_3c;
  char *local_38;
  undefined *local_34;
  undefined4 local_30;
  undefined4 local_2c;
  
  puVar1 = (undefined *)httpd_get_parm(param_1,"notify");
  puVar2 = (undefined *)httpd_get_parm(param_1,"notify_tm");
  puVar3 = (undefined *)httpd_get_parm(param_1,"check");
  pcVar4 = (char *)httpd_get_parm(param_1,"check_tm");
  puVar5 = (undefined *)httpd_get_parm(param_1,"zn_jb");
  __src = (char *)jhl_nv_get_def("arp_sys");
  strncpy(acStack_148,__src,0x100);
  local_48 = (undefined *)0x0;
  local_44 = (undefined *)0x0;
  local_40 = (undefined *)0x0;
  local_3c = (undefined *)0x0;
  local_38 = (char *)0x0;
  local_34 = (undefined *)0x0;
  local_30 = 0;
  local_2c = 0;
  split_string(acStack_148,0x3c,&local_48,6);
  if (local_48 == (undefined *)0x0) {
    local_48 = &DAT_0057e6cc;
  }
  if (local_44 == (undefined *)0x0) {
    local_44 = &DAT_0057e6cc;
  }
  if (local_40 == (undefined *)0x0) {
    local_40 = &DAT_0057e6cc;
  }
  if (local_3c == (undefined *)0x0) {
    local_3c = &DAT_00583e70;
  }
  if (local_38 == (char *)0x0) {
    local_38 = "10";
  }
  if (local_34 == (undefined *)0x0) {
    local_34 = &DAT_00583e70;
  }
  if (puVar1 != (undefined *)0x0) {
    local_44 = puVar1;
  }
  if (puVar3 != (undefined *)0x0) {
    local_40 = puVar3;
  }
  if (puVar2 != (undefined *)0x0) {
    local_3c = puVar2;
  }
  if (pcVar4 != (char *)0x0) {
    local_38 = pcVar4;
  }
  if (puVar5 != (undefined *)0x0) {
    local_34 = puVar5;
  }
  sprintf((char *)&local_210,"%s<%s<%s<%s<%s<%s",local_48,local_44,local_40,local_3c,local_38,
          local_34);
  nvram_set("arp_sys",&local_210);
  jhl_parm_commit();
  start_arp_sys();
  local_210 = 0x6572227b;
  local_20c = 0x303a2274;
  local_204 = 0x223a2267;
  local_1fc = 0;
  local_208 = 0x736d222c;
  local_200 = 0x7d226b6f;
  httpd_cgi_ret(param_1,&local_210,0x14,4);
  return;
}

