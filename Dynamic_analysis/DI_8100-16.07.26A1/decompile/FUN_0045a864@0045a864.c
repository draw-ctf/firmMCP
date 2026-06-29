/* 
 * Function: FUN_0045a864 
 * Address: 0x45a864 
 * Callers:  
 * Callees: 0x40f5f4(httpd_cgi_ret), 0x45a78c(find_hs_mac) 
 */

void FUN_0045a864(int param_1)

{
  undefined4 uVar1;
  undefined4 uVar2;
  uint uVar3;
  uint uVar4;
  char acStack_458 [1024];
  undefined4 local_58;
  undefined4 local_54;
  undefined4 local_50;
  undefined4 local_4c;
  undefined4 local_48;
  undefined4 local_44;
  undefined4 local_40;
  undefined4 local_3c;
  undefined4 local_38;
  undefined4 local_34;
  undefined4 local_30;
  undefined4 local_2c;
  undefined4 local_28;
  undefined4 local_24;
  undefined4 local_20;
  undefined4 local_1c;
  undefined4 local_18;
  undefined4 local_14;
  
  memset(acStack_458,0,0x400);
  local_58 = 0;
  local_54 = 0;
  local_50 = 0;
  local_4c = 0;
  local_48 = 0;
  local_44 = 0;
  local_40 = 0;
  local_3c = 0;
  local_38 = 0;
  local_34 = 0;
  local_30 = 0;
  local_2c = 0;
  local_28 = 0;
  local_24 = 0;
  local_20 = 0;
  local_1c = 0;
  local_18 = 0;
  local_14 = 0;
  find_hs_mac(param_1,&local_18);
  uVar1 = MacToStr2(&local_38,&local_18);
  uVar2 = IpToStr(&local_58,*(undefined4 *)(param_1 + 0x1924c));
  uVar3 = snprintf(acStack_458,0x400,"{\"mac\":\"%s\",\"ipaddr\":\"%s\"}",uVar1,uVar2);
  uVar4 = 0x3ff;
  if (uVar3 < 0x400) {
    uVar4 = uVar3;
  }
  httpd_cgi_ret(param_1,acStack_458,uVar4,4);
  return;
}

