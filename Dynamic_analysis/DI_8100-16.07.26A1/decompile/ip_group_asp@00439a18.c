/* 
 * Function: ip_group_asp 
 * Address: 0x439a18 
 * Callers:  
 * Callees: 0x40cca0(httpd_get_parm), 0x40f5f4(httpd_cgi_ret), 0x438f70(restart_yyxz), 0x439974(ip_group_data) 
 */

void ip_group_asp(undefined4 param_1)

{
  bool bVar1;
  int iVar2;
  char *pcVar3;
  char *__s1;
  int iVar4;
  undefined4 uVar5;
  char acStack_32020 [12];
  char acStack_32014 [4];
  char cStack_32010;
  char acStack_19020 [102400];
  
  iVar2 = httpd_get_parm(param_1,"name");
  bVar1 = false;
  pcVar3 = (char *)httpd_get_parm(param_1,"ips");
  __s1 = (char *)httpd_get_parm(param_1,&DAT_0057e6f4);
  if ((__s1 == (char *)0x0) ||
     (((iVar4 = strcmp(__s1,"add"), iVar4 != 0 && (iVar4 = strcmp(__s1,"mod"), iVar4 != 0)) &&
      (iVar4 = strcmp(__s1,"del"), iVar4 != 0)))) {
    uVar5 = 0xf;
    acStack_32014[0] = 't';
    acStack_32014[1] = '\'';
    acStack_32014[2] = '}';
    acStack_32014[3] = '\0';
    acStack_32020[8] = 't';
    acStack_32020[9] = ' ';
    acStack_32020[10] = 'o';
    acStack_32020[0xb] = 'p';
LAB_00439be0:
    builtin_strncpy(acStack_32020,"{err:\'no",8);
    httpd_cgi_ret(param_1,acStack_32020,uVar5,4);
    return;
  }
  if (iVar2 == 0) {
    uVar5 = 0x10;
    cStack_32010 = '\0';
    acStack_32020[8] = 't';
    acStack_32020[9] = ' ';
    acStack_32020[10] = 'n';
    acStack_32020[0xb] = 'a';
    acStack_32014[0] = 'm';
    acStack_32014[1] = 'e';
    acStack_32014[2] = '\'';
    acStack_32014[3] = '}';
    goto LAB_00439be0;
  }
  iVar4 = strcmp(__s1,"del");
  if ((iVar4 == 0) || (iVar4 = strcmp(__s1,"mod"), iVar4 == 0)) {
    jhl_parm_get("ip_group",acStack_32020,0x19000);
    iVar4 = nvparm_del_str(acStack_32020,0x3c,2,iVar2,0x7c,0,acStack_19020);
    if (iVar4 != 0) {
      bVar1 = true;
    }
  }
  iVar4 = strcmp(__s1,"add");
  if ((iVar4 == 0) || (iVar4 = strcmp(__s1,"mod"), iVar4 == 0)) {
    if ((pcVar3 == (char *)0x0) || (*pcVar3 == '\0')) {
      uVar5 = 0xe;
      acStack_32020[8] = 't';
      acStack_32020[9] = ' ';
      acStack_32020[10] = 'i';
      acStack_32020[0xb] = 'p';
      acStack_32014[0] = '\'';
      acStack_32014[1] = '}';
      acStack_32014[2] = '\0';
      goto LAB_00439be0;
    }
    sprintf(acStack_32020,"%s|%s<",iVar2,pcVar3);
    if (bVar1) {
      strcat(acStack_19020,acStack_32020);
      goto LAB_00439cd4;
    }
    jhl_parm_get("ip_group",acStack_19020);
    strcmp(acStack_19020," ");
    strcat(acStack_19020,acStack_32020);
  }
  else {
LAB_00439cd4:
    if (!bVar1) goto LAB_00439d24;
  }
  jhl_parm_set("ip_group",acStack_19020);
  jhl_parm_commit();
  restart_yyxz();
LAB_00439d24:
  ip_group_data(param_1);
  return;
}

