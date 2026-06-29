/* 
 * Function: ipsec_l2tp_asp 
 * Address: 0x46b954 
 * Callers:  
 * Callees: 0x40cca0(httpd_get_parm), 0x40f5f4(httpd_cgi_ret), 0x46b6c8(ipsec_l2tp_data) 
 */

void ipsec_l2tp_asp(undefined4 param_1)

{
  char *pcVar1;
  int iVar2;
  undefined4 uVar3;
  undefined4 uVar4;
  undefined4 uVar5;
  undefined4 uVar6;
  undefined4 uVar7;
  undefined4 uVar8;
  char local_428 [4];
  char local_424 [4];
  char local_420 [4];
  char local_41c [4];
  char local_418 [1008];
  
  pcVar1 = (char *)httpd_get_parm(param_1,&DAT_0057e6f4);
  if (pcVar1 != (char *)0x0) {
    iVar2 = strcmp(pcVar1,"enable");
    if (iVar2 == 0) {
      pcVar1 = (char *)httpd_get_parm(param_1,"enable");
      uVar3 = httpd_get_parm(param_1,"psk_key");
      uVar4 = httpd_get_parm(param_1,"start_ip");
      uVar5 = httpd_get_parm(param_1,"end_ip");
      uVar6 = httpd_get_parm(param_1,"port");
      uVar7 = httpd_get_parm(param_1,&DAT_00584d54);
      uVar8 = httpd_get_parm(param_1,&DAT_00588d4c);
      nvram_set("ipsec_l2tp_enable",pcVar1);
      nvram_set("ipsec_l2tp_psk_key",uVar3);
      nvram_set("ipsec_mode",&DAT_00588d54);
      nvram_set("ipsec_road_enable",&DAT_00584bf0);
      nvram_set("ipsec_net_enable",&DAT_00584bf0);
      nvram_set("l2tpd_en",pcVar1);
      nvram_set("l2tpd_stip",uVar4);
      nvram_set("l2tpd_endip",uVar5);
      nvram_set("l2tpd_port",uVar6);
      nvram_set("l2tpd_dns1",uVar7);
      nvram_set("l2tpd_dns2",uVar8);
      jhl_stop_l2tpd_srv();
      iVar2 = strcmp(pcVar1,"1");
      if (iVar2 == 0) {
        jhl_start_l2tpd_srv();
      }
      else {
        pcVar1 = (char *)nvram_get("ipsec_mode");
        if (pcVar1 == (char *)0x0) {
          pcVar1 = "none";
        }
        iVar2 = strcmp(pcVar1,"l2tp");
        if (iVar2 == 0) {
          nvram_set("ipsec_mode",&DAT_00588c98);
        }
      }
      jhl_setwanxx();
      jhl_parm_commit();
      _xstart("do-ipsec",0);
      ipsec_l2tp_data(param_1);
      return;
    }
  }
  local_428[0] = '{';
  local_428[1] = '\"';
  local_428[2] = 'e';
  local_428[3] = 'r';
  local_424[0] = 'r';
  local_424[1] = '\"';
  local_424[2] = ':';
  local_424[3] = '\"';
  local_41c[0] = 'o';
  local_41c[1] = 'p';
  local_41c[2] = 't';
  local_41c[3] = '\"';
  local_418[0] = '}';
  local_418[1] = '\0';
  local_420[0] = 'n';
  local_420[1] = 'o';
  local_420[2] = 't';
  local_420[3] = ' ';
  httpd_cgi_ret(param_1,local_428,0x11,4);
  return;
}

