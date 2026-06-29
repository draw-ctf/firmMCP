/* 
 * Function: find_mac_asp 
 * Address: 0x43fc08 
 * Callers:  
 * Callees: 0x40cca0(httpd_get_parm), 0x40f5f4(httpd_cgi_ret) 
 */

void find_mac_asp(undefined4 param_1)

{
  undefined4 uVar1;
  int iVar2;
  undefined4 local_1a0;
  undefined4 local_19c;
  undefined4 local_198;
  undefined4 local_194;
  undefined4 local_190;
  undefined3 local_18c [45];
  undefined4 local_d8;
  undefined4 local_d4;
  int local_d0;
  undefined4 local_cc;
  int local_c8;
  byte local_bc;
  byte local_bb;
  byte local_ba;
  byte local_b9;
  byte local_b8;
  byte local_b7;
  
  uVar1 = httpd_get_parm(param_1,&DAT_00582880);
  local_c8 = get_ip_from_str(uVar1);
  if (local_c8 == 0) {
    local_198 = 0xb5205049;
    local_194 = 0xb4b7d6d8;
    local_190 = 0x21f3ceed;
    local_19c = 0x223a2272;
    local_1a0 = 0x7265227b;
    local_18c[0] = 0x7d22;
    httpd_cgi_ret(param_1,&local_1a0,0x16,4);
    return;
  }
  memset(&local_d8,0,200);
  local_d8 = 3;
  local_cc = 10;
  local_d4 = 200;
  iVar2 = jianhl_order_opt_fun(&local_d8,200);
  if (iVar2 == 0) {
    if (local_d0 != 0) {
      local_198 = 0xd2d5b4ce;
      local_194 = 0x2221bdb5;
      local_1a0 = 0x7265227b;
      local_19c = 0x223a2272;
      local_190 = CONCAT22(local_190._2_2_,0x7d);
      httpd_cgi_ret(param_1,&local_1a0,0x11,4);
      return;
    }
    iVar2 = sprintf((char *)&local_1a0,"{\"mac\":\"%02X:%02X:%02X:%02X:%02X:%02X\"}",(uint)local_bc,
                    (uint)local_bb,(uint)local_ba,(uint)local_b9,(uint)local_b8,(uint)local_b7);
    httpd_cgi_ret(param_1,&local_1a0,iVar2,4);
    return;
  }
  local_19c._0_1_ = 'r';
  local_19c._1_1_ = '\"';
  local_19c._2_1_ = ':';
  local_19c._3_1_ = '\"';
  local_198._0_1_ = 'g';
  local_198._1_1_ = 'e';
  local_198._2_1_ = 't';
  local_198._3_1_ = '_';
  local_194._0_1_ = 'o';
  local_194._1_1_ = 'p';
  local_194._2_1_ = 't';
  local_194._3_1_ = ' ';
  local_190._0_1_ = 'f';
  local_190._1_1_ = 'a';
  local_190._2_1_ = 'l';
  local_190._3_1_ = 's';
  local_18c[0]._0_1_ = 'e';
  local_18c[0]._1_1_ = '\"';
  local_18c[0]._2_1_ = '}';
  local_18c[0]._3_1_ = '\0';
  local_1a0._0_1_ = '{';
  local_1a0._1_1_ = '\"';
  local_1a0._2_1_ = 'e';
  local_1a0._3_1_ = 'r';
  httpd_cgi_ret(param_1,&local_1a0,0x17,4);
  return;
}

