/* 
 * Function: hi_block_asp 
 * Address: 0x4358b8 
 * Callers:  
 * Callees: 0x40cca0(httpd_get_parm), 0x40f5f4(httpd_cgi_ret), 0x433e80(hilist_data) 
 */

void hi_block_asp(undefined4 param_1)

{
  undefined4 uVar1;
  undefined4 uVar2;
  uint uVar3;
  int iVar4;
  char local_418 [4];
  undefined4 local_414;
  char local_410 [4];
  char local_40c [4];
  uint local_408;
  undefined4 local_404 [251];
  
  uVar1 = httpd_get_parm(param_1,"block");
  uVar2 = httpd_get_parm(param_1,&DAT_00582d90);
  uVar3 = J_atoi(uVar2);
  memset(local_418,0,0x400);
  local_408 = uVar3 >> 0x18 | uVar3 >> 8 & 0xff00 | (uVar3 & 0xff00) << 8 | uVar3 << 0x18;
  local_40c[0] = '\r';
  local_40c[1] = '\0';
  local_40c[2] = '\0';
  local_40c[3] = '\0';
  local_418[0] = '\r';
  local_418[1] = '\0';
  local_418[2] = '\0';
  local_418[3] = '\0';
  local_414 = 0x1c;
  local_404[0] = J_atoi(uVar1);
  iVar4 = jianhl_order_opt_fun(local_418,local_414);
  if (iVar4 == 0) {
    hilist_data(param_1);
    return;
  }
  local_410[0] = 'g';
  local_410[1] = 'e';
  local_410[2] = 't';
  local_410[3] = '_';
  local_404[0]._0_1_ = 'e';
  local_404[0]._1_1_ = '\"';
  local_404[0]._2_1_ = '}';
  local_404[0]._3_1_ = '\0';
  local_418[0] = '{';
  local_418[1] = '\"';
  local_418[2] = 'e';
  local_418[3] = 'r';
  local_40c[0] = 'o';
  local_40c[1] = 'p';
  local_40c[2] = 't';
  local_40c[3] = ' ';
  local_414._0_1_ = 'r';
  local_414._1_1_ = '\"';
  local_414._2_1_ = ':';
  local_414._3_1_ = '\"';
  local_408._0_1_ = 'f';
  local_408._1_1_ = 'a';
  local_408._2_1_ = 'l';
  local_408._3_1_ = 's';
  httpd_cgi_ret(param_1,local_418,0x17,4);
  return;
}

