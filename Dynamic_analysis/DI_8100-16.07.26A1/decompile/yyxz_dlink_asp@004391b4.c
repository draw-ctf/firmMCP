/* 
 * Function: yyxz_dlink_asp 
 * Address: 0x4391b4 
 * Callers:  
 * Callees: 0x40cca0(httpd_get_parm), 0x40f5f4(httpd_cgi_ret), 0x438f70(restart_yyxz) 
 */

void yyxz_dlink_asp(undefined4 param_1)

{
  int iVar1;
  char *__s;
  char *pcVar2;
  int iVar3;
  char acStack_2770 [5000];
  char local_13e8 [5000];
  undefined4 local_60;
  undefined4 local_5c;
  undefined4 local_58;
  undefined4 local_54;
  undefined4 local_50;
  undefined4 local_40;
  uint local_3c;
  undefined4 local_38;
  undefined4 local_34;
  undefined4 local_30;
  undefined4 local_2c;
  
  local_40 = 0;
  local_3c = 0;
  local_38 = 0;
  local_34 = 0;
  local_30 = 0;
  local_2c = 0;
  iVar1 = httpd_get_parm(param_1,"id");
  iVar3 = 0;
  if (iVar1 == 0) {
    local_40 = 0x7a787979;
    local_3c = local_3c & 0xffffff00;
    memset(local_13e8,0,5000);
    __s = (char *)httpd_get_parm(param_1,"all");
  }
  else {
    sprintf((char *)&local_40,"yyxz_%s",iVar1);
    memset(local_13e8,0,5000);
    __s = (char *)httpd_get_parm(param_1,"all");
  }
  if (__s == (char *)0x0) {
    __s = " ";
  }
  if (*__s != '\0') {
    do {
      pcVar2 = strchr(__s,0x3c);
      if (pcVar2 != (char *)0x0) {
        *pcVar2 = '\0';
        pcVar2 = pcVar2 + 1;
      }
      iVar1 = split_string(__s,0x7c,&local_60,5);
      if (iVar1 == 5) {
        iVar1 = sprintf(local_13e8 + iVar3,"%s|%s|%s|%s|%s<",local_60,local_5c,local_58,local_54,
                        local_50);
        iVar3 = iVar3 + iVar1;
      }
    } while ((pcVar2 != (char *)0x0) && (__s = pcVar2, *pcVar2 != '\0'));
  }
  if (local_13e8[0] == '\0') {
    local_13e8[0] = ' ';
  }
  nvram_set(&local_40,local_13e8);
  jhl_parm_commit();
  restart_yyxz();
  iVar3 = sprintf(acStack_2770,"{all:\'%s\'}",local_13e8);
  httpd_cgi_ret(param_1,acStack_2770,iVar3,4);
  return;
}

