/* 
 * Function: FUN_0047d688 
 * Address: 0x47d688 
 * Callers:  
 * Callees: 0x40cca0(httpd_get_parm), 0x40f5f4(httpd_cgi_ret) 
 */

void FUN_0047d688(undefined4 param_1)

{
  char *__s1;
  undefined4 uVar1;
  undefined4 uVar2;
  undefined4 uVar3;
  undefined4 uVar4;
  undefined4 uVar5;
  undefined4 uVar6;
  undefined4 uVar7;
  int iVar8;
  char local_248 [2];
  char local_246;
  undefined4 local_48;
  undefined4 local_44;
  undefined4 local_40;
  undefined4 local_3c;
  undefined4 local_38;
  undefined4 local_34;
  undefined4 local_30;
  undefined4 local_2c;
  
  __s1 = (char *)httpd_get_parm(param_1,"ApCliEnable");
  local_48 = httpd_get_parm(param_1,"Channel");
  uVar1 = httpd_get_parm(param_1,"apcli_ssid");
  local_44 = httpd_get_parm(param_1,"apcli_bssid");
  local_40 = httpd_get_parm(param_1,"apcli_mode");
  local_3c = httpd_get_parm(param_1,"EncrypType");
  local_38 = httpd_get_parm(param_1,"WPAPSK");
  uVar2 = httpd_get_parm(param_1,"DefaultKeyID");
  uVar3 = httpd_get_parm(param_1,"Key1Type");
  local_34 = httpd_get_parm(param_1,"Key2Type");
  local_30 = httpd_get_parm(param_1,"Key3Type");
  local_2c = httpd_get_parm(param_1,"Key4Type");
  uVar4 = httpd_get_parm(param_1,"Key1Str");
  uVar5 = httpd_get_parm(param_1,"Key2Str");
  uVar6 = httpd_get_parm(param_1,"Key3Str");
  uVar7 = httpd_get_parm(param_1,"Key4Str");
  nvram_set("ApCliEnable",__s1);
  iVar8 = strcmp(__s1,"1");
  if (iVar8 == 0) {
    nvram_set("WdsEnable",&DAT_00584bf0);
  }
  nvram_set("ApCliSsid",uVar1);
  nvram_set("Channel",local_48);
  nvram_set("ApCliBssid",local_44);
  nvram_set("ApCliAuthMode",local_40);
  nvram_set("ApCliEncrypType",local_3c);
  nvram_set("ApCliWPAPSK",local_38);
  nvram_set("ApCliDefaultKeyID",uVar2);
  nvram_set("ApCliKey1Type",uVar3);
  nvram_set("ApCliKey1Str",uVar4);
  nvram_set("ApCliKey2Type",local_34);
  nvram_set("ApCliKey2Str",uVar5);
  nvram_set("ApCliKey3Type",local_30);
  nvram_set("ApCliKey3Str",uVar6);
  nvram_set("ApCliKey4Type",local_2c);
  nvram_set("ApCliKey4Str",uVar7);
  jhl_parm_commit();
  restart_wlan();
  local_248[0] = '{';
  local_248[1] = '}';
  local_246 = '\0';
  httpd_cgi_ret(param_1,local_248,2,4);
  return;
}

