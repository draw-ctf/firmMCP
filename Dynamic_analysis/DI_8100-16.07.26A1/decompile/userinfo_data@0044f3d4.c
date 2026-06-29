/* 
 * Function: userinfo_data 
 * Address: 0x44f3d4 
 * Callers:  
 * Callees: 0x40cca0(httpd_get_parm), 0x40d4a8(check_client_is_or_not_mobile), 0x40f5f4(httpd_cgi_ret) 
 */

void userinfo_data(int param_1)

{
  int iVar1;
  char *__src;
  undefined4 uVar2;
  undefined4 local_1058;
  undefined4 local_1054;
  undefined4 local_1050;
  undefined4 local_104c;
  undefined4 local_1048;
  undefined4 local_1044;
  undefined2 local_1040;
  undefined1 local_103e;
  undefined4 local_858;
  undefined4 local_854;
  int local_850;
  undefined4 local_84c;
  char acStack_848 [64];
  undefined4 local_808;
  int local_804;
  undefined4 local_800;
  undefined4 local_7fc;
  undefined4 local_7f8;
  int local_7dc;
  int local_7d8;
  char acStack_660 [64];
  undefined2 local_620 [256];
  undefined4 local_420;
  undefined4 local_41c;
  undefined4 local_418;
  undefined4 local_414;
  undefined4 local_410;
  undefined4 local_40c;
  undefined2 local_408;
  undefined1 local_406;
  
  uVar2 = *(undefined4 *)(param_1 + 0x1924c);
  iVar1 = httpd_get_parm(param_1,"i");
  __src = (char *)httpd_get_parm(param_1,&DAT_0058b36c);
  if (((iVar1 != 0) && (iVar1 = J_atoi(iVar1), iVar1 != 0)) && (__src != (char *)0x0)) {
    memset(&local_858,0,500);
    local_854 = 0x88;
    local_84c = 0x16;
    local_858 = 0x10;
    local_808 = uVar2;
    local_804 = iVar1;
    strncpy(acStack_848,__src,0x40);
    iVar1 = jianhl_order_opt_fun(&local_858,local_854);
    if (((iVar1 == 0) && (local_850 == 0)) && (local_7d8 == 0x10)) {
      jhl_parm_get("rzglLx",local_620,0x200);
      if ((char)local_620[0] == '\0') {
        local_620[0] = 0x20;
      }
      if (local_7dc == 2) {
        jhl_parm_get("rzglMsg",&local_420,0x400);
        if ((char)local_420 == '\0') {
          local_420 = CONCAT22(local_420._2_2_,0x20);
        }
      }
      else if (local_7dc == 1) {
        local_420 = 0xc4b5e3c4;
        local_406 = 0;
        local_41c = 0xc5bacbd5;
        local_418 = 0xadbed1d2;
        local_414 = 0xdac6bdb5;
        local_410 = 0xc72ccbc1;
        local_40c = 0xb7c9bdeb;
        local_408 = 0x21d1;
      }
      else {
        local_420 = CONCAT22(local_420._2_2_,0x20);
      }
      strncpy(acStack_660,&DAT_00585c70,0x3f);
      iVar1 = check_client_is_or_not_mobile(param_1);
      if (iVar1 != 0) {
        strncpy(acStack_660,&DAT_00585d34,0x3f);
      }
      nvram_get("web_exit");
      iVar1 = sprintf((char *)&local_1058,
                      "{\"ret\":0,\"tm\":%u,\"up\":%u,\"down\":%u,\"zup\":%llu,\"zdown\":%llu,\"dtm\":%u,\"state\":%d,\"msg\":\"%s\",\"lx\":\"%s\",\"exit\":\"%s\", \"client_type\":\"%s\", \"dis_mod_pwd\":\"%d\",\"callAdmin\":\"1\"}"
                      ,local_800,local_7fc,local_7f8);
      goto LAB_0044f53c;
    }
  }
  iVar1 = 0x1a;
  local_1058 = 0x6572227b;
  local_103e = 0;
  local_1054 = 0x313a2274;
  local_1050 = 0x736d222c;
  local_104c = 0x223a2267;
  local_1048 = 0xb3cdb5cf;
  local_1044 = 0xf3ceedb4;
  local_1040 = 0x7d22;
LAB_0044f53c:
  httpd_cgi_ret(param_1,&local_1058,iVar1,4);
  return;
}

