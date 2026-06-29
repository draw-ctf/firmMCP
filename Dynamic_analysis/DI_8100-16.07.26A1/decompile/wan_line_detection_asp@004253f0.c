/* 
 * Function: wan_line_detection_asp 
 * Address: 0x4253f0 
 * Callers:  
 * Callees: 0x40cca0(httpd_get_parm), 0x40f5f4(httpd_cgi_ret), 0x425188(wan_line_detection_timeout) 
 */

undefined4 wan_line_detection_asp(int param_1)

{
  undefined4 uVar1;
  undefined4 uVar2;
  int iVar3;
  char local_248 [4];
  char local_244 [4];
  char local_240 [4];
  char local_23c [4];
  char local_238 [4];
  char local_234 [4];
  char local_230 [488];
  char *local_48;
  undefined *local_44;
  int local_40;
  undefined *local_3c;
  char *local_38;
  undefined4 local_34;
  char *local_30;
  int local_2c;
  undefined *local_28;
  char *local_24;
  undefined4 local_20;
  
  uVar1 = httpd_get_parm(param_1,"iface");
  uVar1 = J_atoi(uVar1);
  uVar2 = jhl_nvget("wan_ifname",uVar1);
  iVar3 = nvram_get(uVar2);
  if (iVar3 != 0) {
    sprintf(local_248,"/tmp/wan_detection_dhcp_%d",uVar1);
    unlink(local_248);
    local_44 = &DAT_005808e8;
    local_48 = "udhcpc";
    local_34 = 0;
    local_40 = iVar3;
    local_3c = &DAT_005808dc;
    local_38 = local_248;
    _eval_nowait(&local_48,0,0,0);
    sprintf(local_248,"/tmp/wan_detection_pppoe_%d",uVar1);
    unlink(local_248);
    local_30 = "pppoecd";
    local_20 = 0;
    local_2c = iVar3;
    local_28 = &DAT_005808dc;
    local_24 = local_248;
    _eval_nowait(&local_30,0,0,0);
    *(undefined4 *)(param_1 + 0x192b0) = 0;
    wan_line_detection_timeout(param_1);
    return 0;
  }
  local_240[0] = 'r';
  local_240[1] = 'r';
  local_240[2] = ':';
  local_240[3] = '\'';
  local_23c[0] = 'h';
  local_23c[1] = 'a';
  local_23c[2] = 'v';
  local_23c[3] = 'e';
  local_238[0] = ' ';
  local_238[1] = 'n';
  local_238[2] = 'o';
  local_238[3] = ' ';
  local_230[0] = 'e';
  local_230[1] = '\'';
  local_230[2] = '}';
  local_230[3] = '\0';
  local_244[0] = ':';
  local_244[1] = '1';
  local_244[2] = ',';
  local_244[3] = 'e';
  local_248[0] = '{';
  local_248[1] = 'r';
  local_248[2] = 'e';
  local_248[3] = 't';
  local_234[0] = 'i';
  local_234[1] = 'f';
  local_234[2] = 'a';
  local_234[3] = 'c';
  uVar1 = httpd_cgi_ret(param_1,local_248,0x1b,4);
  return uVar1;
}

