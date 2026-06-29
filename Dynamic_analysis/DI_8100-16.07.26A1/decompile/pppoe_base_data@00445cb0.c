/* 
 * Function: pppoe_base_data 
 * Address: 0x445cb0 
 * Callers:  
 * Callees: 0x40f5f4(httpd_cgi_ret), 0x413330(mem_malloc) 
 */

void pppoe_base_data(undefined4 param_1)

{
  char *__s;
  int iVar1;
  char local_1468 [2];
  char local_1466;
  undefined1 auStack_1460 [5120];
  undefined *local_60;
  char *local_5c;
  char *local_58;
  undefined *local_54;
  char *local_50;
  undefined *local_4c;
  undefined *local_48;
  char *local_44;
  undefined2 *local_40;
  undefined2 *local_3c;
  undefined2 *local_38;
  char *local_34;
  char *local_30;
  char *local_2c;
  undefined *local_28;
  
  __s = (char *)mem_malloc(0x1400);
  if (__s != (char *)0x0) {
    jhl_parm_get("pppoeBase",auStack_1460,0x1400);
    memset(&local_60,0,0x44);
    split_string(auStack_1460,0x3c,&local_60,0xf);
    if (local_60 == (undefined *)0x0) {
      local_60 = &DAT_0057e6cc;
    }
    if (local_5c == (char *)0x0) {
      local_5c = "Router_PPPoE";
    }
    if (local_58 == (char *)0x0) {
      local_58 = "10.0.0.1";
    }
    if (local_54 == (undefined *)0x0) {
      local_54 = &DAT_00584be4;
    }
    if (local_50 == (char *)0x0) {
      local_50 = "6";
    }
    if (local_4c == (undefined *)0x0) {
      local_4c = &DAT_00485340;
    }
    if (local_48 == (undefined *)0x0) {
      local_48 = &DAT_0057e6cc;
    }
    if (local_44 == (char *)0x0) {
      local_44 = "1";
    }
    if (local_40 == (undefined2 *)0x0) {
      local_40 = &DAT_00584bf0;
    }
    if (local_3c == (undefined2 *)0x0) {
      local_3c = &DAT_00584bf0;
    }
    if (local_38 == (undefined2 *)0x0) {
      local_38 = &DAT_00584bf0;
    }
    if (local_34 == (char *)0x0) {
      local_34 = "1";
    }
    if (local_30 == (char *)0x0) {
      local_30 = "0.0.0.0";
    }
    if (local_2c == (char *)0x0) {
      local_2c = "0.0.0.0";
    }
    if (local_28 == (undefined *)0x0) {
      local_28 = &DAT_0057e6cc;
    }
    iVar1 = sprintf(__s,
                    "{\"en\":\"%s\",\"acn\":\"%s\",\"stip\":\"%s\",\"endip\":\"%s\",\"chktm\":%s,\"chkmax\":%s,\"only_pppoe\":\"%s\",\"pap_en\":\"%s\",\"chap_en\":\"%s\",\"mschap_en\":\"%s\",\"mschap2_en\":\"%s\",\"any_acname\":\"%s\",\"dns0\":\"%s\",\"dns1\":\"%s\",\"any_user\":\"%s\""
                    ,local_60,local_5c,local_58,local_54,local_50,local_4c,local_48,local_44,
                    local_40,local_3c,local_38,local_34,local_30,local_2c,local_28);
    builtin_strncpy(__s + iVar1,",\"iface_show\":\"0\"}",0x13);
    httpd_cgi_ret(param_1,__s,iVar1 + 0x12,8);
    return;
  }
  local_1468[0] = '{';
  local_1468[1] = '}';
  local_1466 = '\0';
  httpd_cgi_ret(param_1,local_1468,2,4);
  return;
}

