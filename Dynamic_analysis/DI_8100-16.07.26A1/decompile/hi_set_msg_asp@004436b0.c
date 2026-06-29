/* 
 * Function: hi_set_msg_asp 
 * Address: 0x4436b0 
 * Callers:  
 * Callees: 0x40cca0(httpd_get_parm), 0x40f5f4(httpd_cgi_ret), 0x443624(hi_msg_set) 
 */

void hi_set_msg_asp(undefined4 param_1)

{
  int iVar1;
  int iVar2;
  uint uVar3;
  char *pcVar4;
  undefined4 local_d8;
  undefined4 local_d4;
  undefined4 local_d0;
  undefined4 local_cc;
  undefined3 local_c8;
  char cStack_c5;
  char local_c4 [180];
  
  iVar1 = httpd_get_parm(param_1,&DAT_00582d90);
  if (iVar1 != 0) {
    iVar2 = httpd_get_parm(param_1,"msg");
    if (iVar2 == 0) {
      uVar3 = J_atoi(iVar1);
      iVar1 = hi_msg_set(uVar3 >> 0x18 | uVar3 >> 8 & 0xff00 | (uVar3 & 0xff00) << 8 | uVar3 << 0x18
                         ,&DAT_005848ac);
    }
    else {
      uVar3 = J_atoi(iVar1);
      iVar1 = hi_msg_set(uVar3 >> 0x18 | uVar3 >> 8 & 0xff00 | (uVar3 & 0xff00) << 8 | uVar3 << 0x18
                         ,iVar2);
    }
    if (iVar1 == -1) {
      iVar2 = 0x15;
      local_d8._0_1_ = '{';
      local_d8._1_1_ = 'e';
      local_d8._2_1_ = 'r';
      local_d8._3_1_ = 'r';
      local_c4[0] = '}';
      local_c4[1] = '\0';
      local_d4._0_1_ = ':';
      local_d4._1_1_ = '\'';
      local_d4._2_1_ = 's';
      local_d4._3_1_ = 'e';
      local_d0._0_1_ = 't';
      local_d0._1_1_ = '_';
      local_d0._2_1_ = 'o';
      local_d0._3_1_ = 'p';
      local_cc._0_1_ = 't';
      local_cc._1_1_ = ' ';
      local_cc._2_1_ = 'f';
      local_cc._3_1_ = 'a';
      local_c8._0_1_ = 'l';
      local_c8._1_1_ = 's';
      local_c8._2_1_ = 'e';
      cStack_c5 = '\'';
    }
    else {
      iVar2 = 10;
      if (iVar1 == 0) {
        local_d8._0_1_ = '{';
        local_d8._1_1_ = 'e';
        local_d8._2_1_ = 'r';
        local_d8._3_1_ = 'r';
        local_d4._0_1_ = ':';
        local_d4._1_1_ = '\'';
        local_d4._2_1_ = 'o';
        local_d4._3_1_ = 'k';
        local_d0._0_3_ = 0x7d27;
      }
      else {
        if (iVar1 - 1U < 0x38) {
          pcVar4 = *(char **)(jhlret_err_str + iVar1 * 4);
          if (pcVar4 == (char *)0x0) {
            pcVar4 = "not find err!";
          }
        }
        else {
          pcVar4 = "not find err!";
        }
        iVar2 = sprintf((char *)&local_d8,"{err:\'%s\'}",pcVar4);
      }
    }
    httpd_cgi_ret(param_1,&local_d8,iVar2,4);
    return;
  }
  local_d8 = 0x7272657b;
  local_d4 = 0xf7d6273a;
  local_cc = 0xdad4e6b4;
  local_d0 = 0xbbb2fabb;
  _local_c8 = CONCAT13(cStack_c5,0x7d27);
  httpd_cgi_ret(param_1,&local_d8,0x12,4);
  return;
}

