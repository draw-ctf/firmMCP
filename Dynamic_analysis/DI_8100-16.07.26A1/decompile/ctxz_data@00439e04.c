/* 
 * Function: ctxz_data 
 * Address: 0x439e04 
 * Callers: 0x439fa8(ctxz_asp) 
 * Callees: 0x40f5f4(httpd_cgi_ret) 
 */

void ctxz_data(undefined4 param_1)

{
  char *pcVar1;
  char *pcVar2;
  uint uVar3;
  uint uVar4;
  char acStack_19160 [102400];
  char acStack_160 [256];
  undefined4 local_60 [3];
  undefined4 local_54;
  undefined4 local_48;
  undefined4 local_3c;
  undefined4 local_30;
  
  memset(acStack_160,0,0x100);
  pcVar1 = (char *)jhl_nv_get_def("hixz3");
  strncpy(acStack_160,pcVar1,0x100);
  split_string(acStack_160,0x3c,local_60,0xf);
  pcVar1 = (char *)nvram_get("hixz_ct");
  if (pcVar1 == (char *)0x0) {
    pcVar1 = "";
  }
  pcVar2 = (char *)nvram_get("ct_max");
  if (pcVar2 == (char *)0x0) {
    pcVar2 = "";
  }
  uVar3 = snprintf(acStack_19160,0x19000,
                   "{\"all\":\"%s\",\"def\":\"%s\",\"defTcp\":\"%s\",\"defUdp\":\"%s\",\"defIcmp\":\"%s\",\"defOther\":\"%s\",\"ct_max\":\"%s\"}"
                   ,pcVar1,local_60[0],local_54,local_48,local_3c,local_30,pcVar2);
  uVar4 = 0x18fff;
  if (uVar3 < 0x19000) {
    uVar4 = uVar3;
  }
  httpd_cgi_ret(param_1,acStack_19160,uVar4,4);
  return;
}

