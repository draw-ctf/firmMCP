/* 
 * Function: ipsec_l2tp_data 
 * Address: 0x46b6c8 
 * Callers: 0x46b954(ipsec_l2tp_asp) 
 * Callees: 0x40f5f4(httpd_cgi_ret), 0x413330(mem_malloc) 
 */

void ipsec_l2tp_data(undefined4 param_1)

{
  char *__s;
  undefined2 *puVar1;
  char *pcVar2;
  char *pcVar3;
  char *pcVar4;
  char *pcVar5;
  undefined *puVar6;
  char *pcVar7;
  char *pcVar8;
  int iVar9;
  char local_90 [4];
  char local_8c [4];
  char local_88 [4];
  char local_84 [4];
  char local_80 [4];
  char local_7c [4];
  char local_78;
  
  __s = (char *)mem_malloc(0x2800);
  if (__s != (char *)0x0) {
    puVar1 = (undefined2 *)nvram_get("ipsec_l2tp_enable");
    if (puVar1 == (undefined2 *)0x0) {
      puVar1 = &DAT_00584bf0;
    }
    pcVar2 = (char *)nvram_get("ipsec_l2tp_max");
    if (pcVar2 == (char *)0x0) {
      pcVar2 = " ";
    }
    pcVar3 = (char *)nvram_get("ipsec_l2tp_psk_key");
    if (pcVar3 == (char *)0x0) {
      pcVar3 = " ";
    }
    pcVar4 = (char *)nvram_get("l2tpd_stip");
    if (pcVar4 == (char *)0x0) {
      pcVar4 = " ";
    }
    pcVar5 = (char *)nvram_get("l2tpd_endip");
    if (pcVar5 == (char *)0x0) {
      pcVar5 = " ";
    }
    puVar6 = (undefined *)nvram_get("l2tpd_port");
    if (puVar6 == (undefined *)0x0) {
      puVar6 = &DAT_00588cc4;
    }
    pcVar7 = (char *)nvram_get("l2tpd_dns1");
    if (pcVar7 == (char *)0x0) {
      pcVar7 = " ";
    }
    pcVar8 = (char *)nvram_get("l2tpd_dns2");
    if (pcVar8 == (char *)0x0) {
      pcVar8 = " ";
    }
    iVar9 = sprintf(__s,
                    "{\"enable\":\"%s\",\"max\":\"%s\",\"psk_key\":\"%s\",\"start_ip\":\"%s\",\"end_ip\":\"%s\",\"port\":\"%s\",\"dns1\":\"%s\",\"dns2\":\"%s\"}"
                    ,puVar1,pcVar2,pcVar3,pcVar4,pcVar5,puVar6,pcVar7,pcVar8);
    httpd_cgi_ret(param_1,__s,iVar9,8);
    return;
  }
  local_90[0] = '{';
  local_90[1] = '\"';
  local_90[2] = 'e';
  local_90[3] = 'r';
  local_8c[0] = 'r';
  local_8c[1] = '\"';
  local_8c[2] = ':';
  local_8c[3] = '\"';
  local_84[0] = 'm';
  local_84[1] = 'a';
  local_84[2] = 'l';
  local_84[3] = 'l';
  local_78 = '\0';
  local_88[0] = 'm';
  local_88[1] = 'e';
  local_88[2] = 'm';
  local_88[3] = '_';
  local_80[0] = 'o';
  local_80[1] = 'c';
  local_80[2] = ' ';
  local_80[3] = 'e';
  local_7c[0] = 'r';
  local_7c[1] = 'r';
  local_7c[2] = '\"';
  local_7c[3] = '}';
  httpd_cgi_ret(param_1,local_90,0x18,4);
  return;
}

