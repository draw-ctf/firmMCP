/* 
 * Function: userinfo_asp 
 * Address: 0x44eebc 
 * Callers:  
 * Callees: 0x40cca0(httpd_get_parm), 0x40f5f4(httpd_cgi_ret), 0x44819c(ipdown_set) 
 */

void userinfo_asp(undefined4 param_1)

{
  char *__src;
  char *__src_00;
  char *__s1;
  int iVar1;
  char *__src_01;
  int iVar2;
  undefined4 *puVar3;
  int unaff_s4;
  undefined4 uVar4;
  undefined4 local_2f0;
  undefined4 local_2ec;
  undefined4 local_2e8;
  undefined4 local_2e4;
  undefined4 local_2e0;
  undefined4 local_2dc;
  undefined4 local_2d8;
  undefined4 local_2d4;
  undefined4 local_f0;
  undefined4 local_ec;
  int local_e8;
  undefined4 local_e4;
  char acStack_e0 [64];
  char acStack_a0 [64];
  char acStack_60 [56];
  
  __src = (char *)httpd_get_parm(param_1,&DAT_00585b94);
  uVar4 = 0;
  __src_00 = (char *)httpd_get_parm(param_1,&DAT_00585b90);
  __s1 = (char *)httpd_get_parm(param_1,&DAT_0057e6f4);
  iVar1 = httpd_get_parm(param_1,"i");
  __src_01 = (char *)httpd_get_parm(param_1,&DAT_0058b36c);
  if ((__s1 == (char *)0x0) ||
     ((iVar2 = strcmp(__s1,"modpwd"), iVar2 != 0 && (iVar2 = strcmp(__s1,"down"), iVar2 != 0)))) {
    uVar4 = 0x19;
    local_2f0 = 0x6572227b;
    local_2ec = 0x313a2274;
    local_2e8 = 0x736d222c;
    local_2e4 = 0x223a2267;
    local_2e0 = 0x2074706f;
    local_2dc = 0x22727265;
    local_2d8 = CONCAT22(local_2d8._2_2_,0x7d);
    goto LAB_0044f180;
  }
  if (((iVar1 == 0) || (iVar1 = J_atoi(iVar1), iVar1 == 0)) || (__src_01 == (char *)0x0)) {
LAB_0044f1cc:
    local_2f0 = 0x6572227b;
    local_2ec = 0x313a2274;
    local_2e4 = 0x223a2267;
    local_2e0 = 0xb3cdb5cf;
    local_2e8 = 0x736d222c;
    local_2dc = 0xf3ceedb4;
    local_2d8 = CONCAT13(local_2d8._3_1_,0x7d22);
    httpd_cgi_ret(param_1,&local_2f0,0x1a,4);
    return;
  }
  iVar2 = strcmp(__s1,"down");
  if (iVar2 == 0) {
    uVar4 = 0x1b;
    ipdown_set(iVar1);
    local_2f0 = 0x6572227b;
    local_2d8 = 0x7d2221;
    local_2ec = 0x303a2274;
    local_2e8 = 0x736d222c;
    local_2e4 = 0x223a2267;
    local_2e0 = 0xaabfcfb6;
    local_2dc = 0xa6b9c9b3;
    goto LAB_0044f180;
  }
  iVar1 = strcmp(__s1,"modpwd");
  if (iVar1 != 0) goto LAB_0044f180;
  memset(&local_f0,0,200);
  local_f0 = 0x10;
  local_e4 = 0x15;
  local_ec = 0xdc;
  strncpy(acStack_e0,__src_01,0x3f);
  strncpy(acStack_60,__src,0x3f);
  strncpy(acStack_a0,__src_00,0x3f);
  iVar1 = jianhl_order_opt_fun(&local_f0,local_ec);
  if ((iVar1 != 0) || (local_e8 != 0)) goto LAB_0044f1cc;
  if (unaff_s4 == 2) {
    puVar3 = &DAT_00585c38;
  }
  else if (unaff_s4 < 3) {
    if (unaff_s4 == 0) {
      puVar3 = &DAT_00585ba0;
    }
    else {
LAB_0044f0d4:
      puVar3 = &DAT_00585bc0;
    }
  }
  else {
    if (unaff_s4 != 0xd) goto LAB_0044f0d4;
    puVar3 = &DAT_00585c18;
  }
  local_2d4 = 0x7d2221;
  local_2f0 = 0x6572227b;
  uVar4 = 0x1f;
  local_2ec = puVar3[1];
  local_2e8 = puVar3[2];
  local_2e4 = puVar3[3];
  local_2e0 = puVar3[4];
  local_2dc = puVar3[5];
  local_2d8 = puVar3[6];
LAB_0044f180:
  httpd_cgi_ret(param_1,&local_2f0,uVar4,4);
  return;
}

