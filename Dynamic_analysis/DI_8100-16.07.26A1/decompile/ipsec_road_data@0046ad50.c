/* 
 * Function: ipsec_road_data 
 * Address: 0x46ad50 
 * Callers: 0x46b17c(ipsec_road_asp) 
 * Callees: 0x40f5f4(httpd_cgi_ret), 0x413330(mem_malloc) 
 */

void ipsec_road_data(undefined4 param_1)

{
  char *__s;
  undefined *puVar1;
  undefined *puVar2;
  undefined *puVar3;
  undefined *puVar4;
  undefined *puVar5;
  char *pcVar6;
  char *pcVar7;
  undefined *puVar8;
  undefined *puVar9;
  int iVar10;
  char local_b0 [4];
  char local_ac [4];
  char local_a8 [4];
  char local_a4 [4];
  char local_a0 [4];
  char local_9c [4];
  char local_98;
  undefined2 *local_48;
  char *local_44;
  char *local_40;
  undefined *local_3c;
  char *local_38;
  undefined *local_34;
  undefined *local_30;
  undefined *local_2c;
  
  __s = (char *)mem_malloc(0x2800);
  if (__s != (char *)0x0) {
    local_48 = (undefined2 *)nvram_get("ipsec_road_enable");
    if (local_48 == (undefined2 *)0x0) {
      local_48 = &DAT_00584bf0;
    }
    local_44 = (char *)nvram_get("ipsec_road_host_ip");
    if (local_44 == (char *)0x0) {
      local_44 = "";
    }
    local_40 = (char *)nvram_get("ipsec_road_host_mask");
    if (local_40 == (char *)0x0) {
      local_40 = "";
    }
    local_3c = (undefined *)nvram_get("ipsec_road_ike_type");
    if (local_3c == (undefined *)0x0) {
      local_3c = &DAT_005888dc;
    }
    local_38 = (char *)nvram_get("ipsec_road_psk_key");
    if (local_38 == (char *)0x0) {
      local_38 = "";
    }
    local_34 = (undefined *)nvram_get("ipsec_road_ike_dh_group");
    if (local_34 == (undefined *)0x0) {
      local_34 = &DAT_00584384;
    }
    local_30 = (undefined *)nvram_get("ipsec_road_ike_encrypt");
    if (local_30 == (undefined *)0x0) {
      local_30 = &DAT_00588924;
    }
    local_2c = (undefined *)nvram_get("ipsec_road_ike_auth");
    if (local_2c == (undefined *)0x0) {
      local_2c = &DAT_00588940;
    }
    puVar1 = (undefined *)nvram_get("ipsec_road_ike_lifetime");
    if (puVar1 == (undefined *)0x0) {
      puVar1 = &DAT_0058895c;
    }
    puVar2 = (undefined *)nvram_get("ipsec_road_ike_pfs_group");
    if (puVar2 == (undefined *)0x0) {
      puVar2 = &DAT_00584384;
    }
    puVar3 = (undefined *)nvram_get("ipsec_road_ipsec_encrypt");
    if (puVar3 == (undefined *)0x0) {
      puVar3 = &DAT_00588924;
    }
    puVar4 = (undefined *)nvram_get("ipsec_road_ipsec_auth");
    if (puVar4 == (undefined *)0x0) {
      puVar4 = &DAT_00588940;
    }
    puVar5 = (undefined *)nvram_get("ipsec_road_ipsec_lifetime");
    if (puVar5 == (undefined *)0x0) {
      puVar5 = &DAT_0058895c;
    }
    pcVar6 = (char *)nvram_get("ipsec_road_ip_compress");
    if (pcVar6 == (char *)0x0) {
      pcVar6 = "1";
    }
    pcVar7 = (char *)nvram_get("ipsec_road_ike_pfs");
    if (pcVar7 == (char *)0x0) {
      pcVar7 = "1";
    }
    puVar8 = (undefined *)nvram_get("ipsec_road_dpd_time");
    if (puVar8 == (undefined *)0x0) {
      puVar8 = &DAT_005827ec;
    }
    puVar9 = (undefined *)nvram_get("ipsec_road_dpd_latertime");
    if (puVar9 == (undefined *)0x0) {
      puVar9 = &DAT_00588a2c;
    }
    iVar10 = sprintf(__s,
                     "{\"enable\":\"%s\",\"host_ip\":\"%s\",\"host_mask\":\"%s\",\"ike_type\":\"%s\",\"psk_key\":\"%s\",\"ike_dh_group\":\"%s\",\"ike_encrypt\":\"%s\",\"ike_auth\":\"%s\",\"ike_lifetime\":\"%s\",\"ike_pfs_group\":\"%s\",\"ipsec_encrypt\":\"%s\",\"ipsec_auth\":\"%s\",\"ipsec_lifetime\":\"%s\",\"ip_compress\":\"%s\",\"ike_pfs\":\"%s\",\"dpd_time\":\"%s\",\"dpd_latertime\":\"%s\"}"
                     ,local_48,local_44,local_40,local_3c,local_38,local_34,local_30,local_2c,puVar1
                     ,puVar2,puVar3,puVar4,puVar5,pcVar6,pcVar7,puVar8,puVar9);
    httpd_cgi_ret(param_1,__s,iVar10,8);
    return;
  }
  local_b0[0] = '{';
  local_b0[1] = '\"';
  local_b0[2] = 'e';
  local_b0[3] = 'r';
  local_ac[0] = 'r';
  local_ac[1] = '\"';
  local_ac[2] = ':';
  local_ac[3] = '\"';
  local_a4[0] = 'm';
  local_a4[1] = 'a';
  local_a4[2] = 'l';
  local_a4[3] = 'l';
  local_98 = '\0';
  local_a8[0] = 'm';
  local_a8[1] = 'e';
  local_a8[2] = 'm';
  local_a8[3] = '_';
  local_a0[0] = 'o';
  local_a0[1] = 'c';
  local_a0[2] = ' ';
  local_a0[3] = 'e';
  local_9c[0] = 'r';
  local_9c[1] = 'r';
  local_9c[2] = '\"';
  local_9c[3] = '}';
  httpd_cgi_ret(param_1,local_b0,0x18,4);
  return;
}

