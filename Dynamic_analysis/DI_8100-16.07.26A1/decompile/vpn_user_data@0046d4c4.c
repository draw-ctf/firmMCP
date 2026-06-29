/* 
 * Function: vpn_user_data 
 * Address: 0x46d4c4 
 * Callers: 0x46d6f0(vpn_user_asp) 
 * Callees: 0x40cca0(httpd_get_parm), 0x40f5f4(httpd_cgi_ret), 0x413330(mem_malloc) 
 */

void vpn_user_data(undefined4 param_1)

{
  char *pcVar1;
  char *__s;
  int iVar2;
  undefined4 uVar3;
  undefined4 uVar4;
  char *pcVar5;
  char local_80 [12];
  char local_74 [4];
  char local_70 [4];
  char local_6c [4];
  char local_68;
  
  pcVar1 = (char *)httpd_get_parm(param_1,"id");
  __s = (char *)mem_malloc(0x2800);
  if (__s == (char *)0x0) {
    local_74[0] = 'm';
    local_74[1] = 'a';
    local_74[2] = 'l';
    local_74[3] = 'l';
    local_68 = '\0';
    local_80[8] = 'm';
    local_80[9] = 'e';
    local_80[10] = 'm';
    local_80[0xb] = '_';
    local_70[0] = 'o';
    local_70[1] = 'c';
    local_70[2] = ' ';
    local_70[3] = 'e';
    local_6c[0] = 'r';
    local_6c[1] = 'r';
    local_6c[2] = '\"';
    local_6c[3] = '}';
    uVar3 = 0x18;
    goto LAB_0046d670;
  }
  if (pcVar1 != (char *)0x0) {
    iVar2 = strcmp(pcVar1,"pptp");
    if (iVar2 != 0) {
      iVar2 = strcmp(pcVar1,"l2tp");
      if (iVar2 == 0) {
        pcVar1 = "l2tp_vpn_users";
        pcVar5 = "l2tp_vpn_users_st";
        goto LAB_0046d550;
      }
      iVar2 = strcmp(pcVar1,"pptp_l2tp");
      if (iVar2 != 0) goto LAB_0046d624;
    }
    pcVar1 = "pptp_vpn_users";
    pcVar5 = "pptp_vpn_users_st";
LAB_0046d550:
    uVar3 = jhl_nv_get_def(pcVar1);
    uVar4 = jhl_nv_get_def(pcVar5);
    iVar2 = sprintf(__s,"{\"all\":\"%s\",\"state\":\"%s\",\"vpn_type\":\"%s\"}",uVar3,uVar4,"all");
    httpd_cgi_ret(param_1,__s,iVar2,8);
    return;
  }
LAB_0046d624:
  local_74[0] = '_';
  local_74[1] = 't';
  local_74[2] = 'y';
  local_74[3] = 'p';
  local_6c[0] = 'r';
  local_6c[1] = '\"';
  local_6c[2] = '}';
  local_6c[3] = '\0';
  local_80[8] = 'u';
  local_80[9] = 's';
  local_80[10] = 'e';
  local_80[0xb] = 'r';
  local_70[0] = 'e';
  local_70[1] = ' ';
  local_70[2] = 'e';
  local_70[3] = 'r';
  uVar3 = 0x17;
LAB_0046d670:
  builtin_strncpy(local_80,"{\"err\":\"",8);
  httpd_cgi_ret(param_1,local_80,uVar3,4);
  return;
}

