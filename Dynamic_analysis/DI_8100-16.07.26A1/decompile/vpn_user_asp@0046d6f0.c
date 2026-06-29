/* 
 * Function: vpn_user_asp 
 * Address: 0x46d6f0 
 * Callers:  
 * Callees: 0x40cca0(httpd_get_parm), 0x40f5f4(httpd_cgi_ret), 0x46d4c4(vpn_user_data) 
 */

void vpn_user_asp(undefined4 param_1)

{
  int iVar1;
  char *pcVar2;
  char *pcVar3;
  int iVar4;
  char *__s1;
  undefined4 uVar5;
  int iVar6;
  char local_438 [16];
  char local_428 [2];
  char local_426;
  undefined4 local_38;
  undefined4 local_34;
  undefined4 local_30;
  undefined4 local_2c;
  
  iVar1 = httpd_get_parm(param_1,"user");
  local_38 = httpd_get_parm(param_1,&DAT_00585b94);
  local_34 = httpd_get_parm(param_1,&DAT_00582880);
  local_30 = httpd_get_parm(param_1,"type");
  local_2c = httpd_get_parm(param_1,"utype");
  pcVar2 = (char *)httpd_get_parm(param_1,"route");
  pcVar3 = (char *)httpd_get_parm(param_1,"mem");
  iVar4 = httpd_get_parm(param_1,"en");
  __s1 = (char *)httpd_get_parm(param_1,&DAT_0057e6f4);
  uVar5 = httpd_get_parm(param_1,"id");
  if ((__s1 == (char *)0x0) ||
     ((((iVar6 = strcmp(__s1,"add"), iVar6 != 0 && (iVar6 = strcmp(__s1,"mod"), iVar6 != 0)) &&
       (iVar6 = strcmp(__s1,"del"), iVar6 != 0)) && (iVar6 = strcmp(__s1,"delall"), iVar6 != 0)))) {
    uVar5 = 0x11;
    local_428[0] = '}';
    local_428[1] = '\0';
    local_438[0xc] = 'o';
    local_438[0xd] = 'p';
    local_438[0xe] = 't';
    local_438[0xf] = '\"';
    goto LAB_0046da2c;
  }
  iVar6 = strcmp(__s1,"del");
  if (((iVar6 == 0) || (iVar6 = strcmp(__s1,"mod"), iVar6 == 0)) ||
     (iVar6 = strcmp(__s1,"add"), iVar6 == 0)) {
    if (iVar1 != 0) {
      vpn_user_del(iVar1,uVar5);
      goto LAB_0046d8cc;
    }
  }
  else {
LAB_0046d8cc:
    iVar6 = strcmp(__s1,"add");
    if ((iVar6 != 0) && (iVar6 = strcmp(__s1,"mod"), iVar6 != 0)) {
LAB_0046d958:
      jhl_parm_commit();
      vpn_user_data(param_1);
      return;
    }
    if (iVar1 != 0) {
      if (pcVar3 == (char *)0x0) {
        pcVar3 = " ";
      }
      if (pcVar2 == (char *)0x0) {
        pcVar2 = "";
      }
      if (iVar4 == 0) {
        pcVar2 = "1";
      }
      vpn_user_add(iVar4,iVar1,local_38,local_2c,local_34,local_30,pcVar2,pcVar3,uVar5);
      goto LAB_0046d958;
    }
  }
  uVar5 = 0x12;
  local_426 = '\0';
  local_438[0xc] = 'u';
  local_438[0xd] = 's';
  local_438[0xe] = 'e';
  local_438[0xf] = 'r';
  local_428[0] = '\"';
  local_428[1] = '}';
LAB_0046da2c:
  builtin_strncpy(local_438,"{\"err\":\"not ",0xc);
  httpd_cgi_ret(param_1,local_438,uVar5,4);
  return;
}

