/* 
 * Function: wan_3g_data 
 * Address: 0x4559e8 
 * Callers: 0x455c78(wan_3g_set) 
 * Callees: 0x40f5f4(httpd_cgi_ret), 0x413330(mem_malloc) 
 */

void wan_3g_data(undefined4 param_1)

{
  char *__s;
  char *pcVar1;
  char *pcVar2;
  char *pcVar3;
  char *pcVar4;
  char *pcVar5;
  undefined4 uVar6;
  undefined4 uVar7;
  undefined4 uVar8;
  undefined4 uVar9;
  int iVar10;
  char local_40 [2];
  char local_3e;
  undefined4 local_30;
  undefined4 local_2c;
  
  __s = (char *)mem_malloc(0x2800);
  if (__s != (char *)0x0) {
    local_30 = jhl_nv_get_def("wan_3g_enable");
    local_2c = jhl_nv_get_def("wan_3g_isp");
    pcVar1 = (char *)nvram_get("wan_3g_apn");
    if (pcVar1 == (char *)0x0) {
      pcVar1 = "";
    }
    pcVar2 = (char *)nvram_get("wan_3g_dial");
    if (pcVar2 == (char *)0x0) {
      pcVar2 = "";
    }
    pcVar3 = (char *)nvram_get("wan_3g_pin");
    if (pcVar3 == (char *)0x0) {
      pcVar3 = "";
    }
    pcVar4 = (char *)nvram_get("wan_3g_user");
    if (pcVar4 == (char *)0x0) {
      pcVar4 = "";
    }
    pcVar5 = (char *)nvram_get("wan_3g_pass");
    if (pcVar5 == (char *)0x0) {
      pcVar5 = "";
    }
    uVar6 = jhl_nv_get_def("wan_3g_connect_mode");
    uVar7 = jhl_nv_get_def("wan_3g_enable_dk");
    uVar8 = jhl_nv_get_def("g3_warn_bytes");
    uVar9 = jhl_nv_get_def("g3_warn_time");
    iVar10 = sprintf(__s,
                     "{\"wan_3g_enable\":\"%s\",\"wan_3g_isp\":\"%s\",\"wan_3g_apn\":\"%s\",\"wan_3g_dial\":\"%s\",\"wan_3g_pin\":\"%s\",\"wan_3g_user\":\"%s\",\"wan_3g_pass\":\"%s\",\"wan_3g_connect_mode\":\"%s\",\"wan_3g_enable_dk\":\"%s\",\"g3_warn_bytes\":\"%s\",\"g3_warn_time\":\"%s\"}"
                     ,local_30,local_2c,pcVar1,pcVar2,pcVar3,pcVar4,pcVar5,uVar6,uVar7,uVar8,uVar9);
    httpd_cgi_ret(param_1,__s,iVar10,8);
    return;
  }
  local_40[0] = '{';
  local_40[1] = '}';
  local_3e = '\0';
  httpd_cgi_ret(param_1,local_40,2,4);
  return;
}

