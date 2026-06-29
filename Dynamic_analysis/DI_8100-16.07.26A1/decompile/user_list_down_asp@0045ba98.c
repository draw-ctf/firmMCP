/* 
 * Function: user_list_down_asp 
 * Address: 0x45ba98 
 * Callers:  
 * Callees: 0x40cca0(httpd_get_parm), 0x40f5f4(httpd_cgi_ret), 0x44819c(ipdown_set) 
 */

void user_list_down_asp(undefined4 param_1)

{
  char *pcVar1;
  char *pcVar2;
  int iVar3;
  uint uVar4;
  undefined **ppuVar5;
  undefined4 local_28c8;
  undefined4 local_28c4;
  undefined4 local_28c0;
  undefined4 local_28bc;
  undefined4 local_28b8;
  undefined4 local_28b4;
  char local_28b0 [4];
  char local_28ac [100];
  undefined *local_2848;
  undefined *local_2844;
  undefined4 local_2840;
  undefined *local_283c;
  undefined4 local_2838;
  undefined *local_2830;
  undefined *local_282c;
  undefined *local_2828;
  undefined *local_2824;
  undefined4 local_2820;
  char local_2818 [10240];
  
  memset(&local_28c8,0,0x80);
  pcVar1 = (char *)httpd_get_parm(param_1,"id");
  pcVar2 = (char *)httpd_get_parm(param_1,&DAT_0057e6f4);
  if ((pcVar1 == (char *)0x0) || (pcVar2 == (char *)0x0)) {
    local_28c8._0_1_ = '{';
    local_28c8._1_1_ = '\"';
    local_28c8._2_1_ = 'r';
    local_28c8._3_1_ = 'e';
    local_28c4._0_1_ = 't';
    local_28c4._1_1_ = '\"';
    local_28c4._2_1_ = ':';
    local_28c4._3_1_ = '\"';
    local_28bc._0_1_ = 'm';
    local_28bc._1_1_ = 's';
    local_28bc._2_1_ = 'g';
    local_28bc._3_1_ = '\"';
    local_28b8._0_1_ = ':';
    local_28b8._1_1_ = '\"';
    local_28b8._2_1_ = 'o';
    local_28b8._3_1_ = 'p';
    local_28ac[0] = 'l';
    local_28ac[1] = '\"';
    local_28ac[2] = '}';
    local_28ac[3] = '\0';
    local_28c0._0_1_ = '1';
    local_28c0._1_1_ = '\"';
    local_28c0._2_1_ = ',';
    local_28c0._3_1_ = '\"';
    local_28b4._0_1_ = 't';
    local_28b4._1_1_ = ' ';
    local_28b4._2_1_ = 'i';
    local_28b4._3_1_ = 's';
    local_28b0[0] = ' ';
    local_28b0[1] = 'n';
    local_28b0[2] = 'u';
    local_28b0[3] = 'l';
    httpd_cgi_ret(param_1,&local_28c8,0x1f,4);
    return;
  }
  iVar3 = strcmp(pcVar2,"all");
  if (iVar3 == 0) {
    iVar3 = strcmp(pcVar1,"pppoe");
    if (iVar3 == 0) {
      ppuVar5 = &local_2848;
      local_2848 = PTR_DAT_005d4998;
      local_2838 = DAT_005d49a8;
      local_2844 = PTR_s_user_005d499c;
      local_2840 = DAT_005d49a0;
      local_283c = PTR_s_pppoe_005d49a4;
    }
    else {
      iVar3 = strcmp(pcVar1,"web");
      if (iVar3 != 0) goto LAB_0045bb5c;
      ppuVar5 = &local_2830;
      local_2830 = PTR_DAT_005d4984;
      local_2820 = DAT_005d4994;
      local_282c = PTR_s_user_005d4988;
      local_2828 = PTR_s_down_all_005d498c;
      local_2824 = PTR_DAT_005d4990;
    }
    _eval(ppuVar5,0,0,0);
  }
  else {
    iVar3 = strcmp(pcVar2,"select");
    if (iVar3 == 0) {
      memset(local_2818,0,0x2800);
      pcVar1 = (char *)httpd_get_parm(param_1,"ips");
      if (pcVar1 != (char *)0x0) {
        strncpy(local_2818,pcVar1,0x27ff);
        pcVar1 = local_2818;
        while (local_2818[0] != '\0') {
          pcVar2 = strchr(pcVar1,0x7c);
          if (pcVar2 != (char *)0x0) {
            *pcVar2 = '\0';
            pcVar2 = pcVar2 + 1;
          }
          uVar4 = J_atoi(pcVar1);
          if (uVar4 != 0) {
            ipdown_set(uVar4 >> 0x18 | (uVar4 & 0xff0000) >> 8 | (uVar4 & 0xff00) << 8 |
                       uVar4 << 0x18);
          }
          if (pcVar2 == (char *)0x0) break;
          pcVar1 = pcVar2;
          local_2818[0] = *pcVar2;
        }
      }
    }
  }
LAB_0045bb5c:
  local_28c8 = 0x6572227b;
  local_28c4 = 0x223a2274;
  local_28bc = 0x2267736d;
  local_28b8 = 0x6b6f223a;
  local_28c0 = 0x222c2230;
  local_28b4 = CONCAT13(local_28b4._3_1_,0x7d22);
  httpd_cgi_ret(param_1,&local_28c8,0x16,4);
  return;
}

