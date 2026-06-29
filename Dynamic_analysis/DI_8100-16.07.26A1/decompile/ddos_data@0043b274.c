/* 
 * Function: ddos_data 
 * Address: 0x43b274 
 * Callers: 0x43b484(ddos_asp) 
 * Callees: 0x40f5f4(httpd_cgi_ret) 
 */

void ddos_data(undefined4 param_1)

{
  char *__src;
  char *pcVar1;
  undefined4 uVar2;
  undefined4 uVar3;
  undefined4 uVar4;
  uint uVar5;
  uint uVar6;
  char acStack_19170 [102400];
  char acStack_170 [256];
  undefined1 auStack_70 [4];
  undefined4 local_6c;
  undefined4 local_68;
  undefined4 local_60;
  undefined4 local_5c;
  undefined4 local_54;
  undefined4 local_50;
  undefined4 local_48;
  undefined4 local_44;
  undefined4 local_3c;
  undefined4 local_38;
  
  memset(acStack_170,0,0x100);
  __src = (char *)jhl_nv_get_def("hixz3");
  pcVar1 = (char *)nvram_get("hixz_ddos");
  if (pcVar1 == (char *)0x0) {
    pcVar1 = " ";
  }
  strncpy(acStack_170,__src,0x100);
  split_string(acStack_170,0x3c,auStack_70,0xf);
  uVar2 = jhl_nv_get_def("ddos_maclist");
  uVar3 = jhl_nv_get_def("ddos_wan_reconn_en");
  uVar4 = jhl_nv_get_def("ddos_wan_reconn_limit");
  uVar5 = snprintf(acStack_19170,0x19000,
                   "{\"all\":\"%s\",\"def_max\":\"%s\",\"def_time\":\"%s\",\"def_tcp_max\":\"%s\",\"def_tcp_time\":\"%s\",\"def_udp_max\":\"%s\",\"def_udp_time\":\"%s\",\"def_icmp_max\":\"%s\",\"def_icmp_time\":\"%s\",\"def_other_max\":\"%s\",\"def_other_time\":\"%s\",\"maclist\":\"%s\",\"reconn_en\":\"%s\",\"reconn_limit\":\"%s\"}"
                   ,pcVar1,local_6c,local_68,local_60,local_5c,local_54,local_50,local_48,local_44,
                   local_3c,local_38,uVar2,uVar3,uVar4);
  uVar6 = 0x18fff;
  if (uVar5 < 0x19000) {
    uVar6 = uVar5;
  }
  httpd_cgi_ret(param_1,acStack_19170,uVar6,4);
  return;
}

