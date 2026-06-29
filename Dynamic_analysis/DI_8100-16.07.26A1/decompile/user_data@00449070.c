/* 
 * Function: user_data 
 * Address: 0x449070 
 * Callers: 0x44923c(user_asp), 0x44f308(usernamedown_asp) 
 * Callees: 0x40f5f4(httpd_cgi_ret), 0x413330(mem_malloc), 0x4135d0(mem_free), 0x433d44(jhl_data_giz), 0x448c34(user_get_state) 
 */

void user_data(undefined4 param_1)

{
  char *__s;
  char *pcVar1;
  int iVar2;
  char *pcVar3;
  char local_38 [4];
  char local_34 [4];
  char local_30 [4];
  char local_2c [4];
  char local_28 [4];
  char local_24 [4];
  char local_20;
  
  __s = (char *)mem_malloc(0x100000);
  if (__s != (char *)0x0) {
    pcVar1 = (char *)mem_malloc(0x100000);
    if (pcVar1 != (char *)0x0) {
      iVar2 = user_get_state(pcVar1);
      if (iVar2 == 0) {
        pcVar1[1] = '\0';
        *pcVar1 = ' ';
      }
      pcVar3 = (char *)nvram_get("group");
      if (pcVar3 == (char *)0x0) {
        pcVar3 = "";
      }
      iVar2 = sprintf(__s,
                      "{\"pppoe_client\":\"%d\",\"vlan_en\":\"%d\",\"gid\":\"%s\",\"beizhu_show\":%d,\"all\":\"%s\" }"
                      ,0,0,pcVar3,1,pcVar1);
      mem_free(pcVar1);
      jhl_data_giz(param_1,__s,iVar2,0x100000);
      return;
    }
    mem_free(__s,0x100000);
  }
  local_38[0] = '{';
  local_38[1] = '\"';
  local_38[2] = 'e';
  local_38[3] = 'r';
  local_34[0] = 'r';
  local_34[1] = '\"';
  local_34[2] = ':';
  local_34[3] = '\"';
  local_20 = '\0';
  local_30[0] = 'm';
  local_30[1] = 'e';
  local_30[2] = 'm';
  local_30[3] = '_';
  local_2c[0] = 'm';
  local_2c[1] = 'a';
  local_2c[2] = 'l';
  local_2c[3] = 'l';
  local_28[0] = 'o';
  local_28[1] = 'c';
  local_28[2] = ' ';
  local_28[3] = 'e';
  local_24[0] = 'r';
  local_24[1] = 'r';
  local_24[2] = '\"';
  local_24[3] = '}';
  httpd_cgi_ret(param_1,local_38,0x18,4);
  return;
}

