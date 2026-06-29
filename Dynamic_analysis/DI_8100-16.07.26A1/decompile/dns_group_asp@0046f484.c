/* 
 * Function: dns_group_asp 
 * Address: 0x46f484 
 * Callers:  
 * Callees: 0x40cca0(httpd_get_parm), 0x40f5f4(httpd_cgi_ret), 0x46f320(dns_group_data) 
 */

void dns_group_asp(undefined4 param_1)

{
  bool bVar1;
  int iVar2;
  char *pcVar3;
  char *__s1;
  int iVar4;
  int iVar5;
  undefined4 uVar6;
  char acStack_32038 [12];
  char acStack_3202c [4];
  undefined2 uStack_32028;
  char cStack_32026;
  char acStack_19038 [102400];
  int local_38;
  char *local_34;
  
  iVar2 = httpd_get_parm(param_1,"name");
  bVar1 = false;
  pcVar3 = (char *)httpd_get_parm(param_1,"id");
  __s1 = (char *)httpd_get_parm(param_1,&DAT_0057e6f4);
  if ((__s1 == (char *)0x0) ||
     ((((iVar4 = strcmp(__s1,"add"), iVar4 != 0 && (iVar4 = strcmp(__s1,"mod"), iVar4 != 0)) &&
       (iVar4 = strcmp(__s1,"del"), iVar4 != 0)) && (iVar4 = strcmp(__s1,"delall"), iVar4 != 0)))) {
    uVar6 = 0xf;
    acStack_3202c[0] = 't';
    acStack_3202c[1] = '\'';
    acStack_3202c[2] = '}';
    acStack_3202c[3] = '\0';
    acStack_32038[8] = 't';
    acStack_32038[9] = ' ';
    acStack_32038[10] = 'o';
    acStack_32038[0xb] = 'p';
LAB_0046f788:
    builtin_strncpy(acStack_32038,"{err:\'no",8);
    httpd_cgi_ret(param_1,acStack_32038,uVar6,4);
    return;
  }
  iVar4 = strcmp(__s1,"delall");
  if (iVar4 == 0) {
    iVar2 = dns_group_cgi_delall();
    if (-1 < iVar2) {
      jhl_parm_commit();
      goto LAB_0046f6c4;
    }
    uVar6 = 0x12;
    cStack_32026 = '\0';
    acStack_32038[8] = 't';
    acStack_32038[9] = ' ';
    acStack_32038[10] = 'd';
    acStack_32038[0xb] = 'e';
    acStack_3202c[0] = 'l';
    acStack_3202c[1] = 'a';
    acStack_3202c[2] = 'l';
    acStack_3202c[3] = 'l';
    uStack_32028._0_1_ = '\'';
    uStack_32028._1_1_ = '}';
    goto LAB_0046f788;
  }
  if (iVar2 == 0) {
    uVar6 = 0x10;
    acStack_32038[8] = 't';
    acStack_32038[9] = ' ';
    acStack_32038[10] = 'n';
    acStack_32038[0xb] = 'a';
    acStack_3202c[0] = 'm';
    acStack_3202c[1] = 'e';
    acStack_3202c[2] = '\'';
    acStack_3202c[3] = '}';
    uStack_32028 = (ushort)uStack_32028._1_1_ << 8;
    goto LAB_0046f788;
  }
  local_38 = iVar2;
  iVar4 = strcmp(__s1,"del");
  if (iVar4 == 0) {
    iVar4 = set_group_to_kernel("dns_group",__s1,&local_38);
    if (iVar4 < 0) goto LAB_0046f6c4;
    jhl_parm_get("dns_group",acStack_32038,0x19000);
    iVar2 = nvparm_del_str(acStack_32038,0x3c,6,iVar2,0x7c,0,acStack_19038);
    if (iVar2 == 0) goto LAB_0046f6c4;
  }
  else {
    iVar4 = strcmp(__s1,"add");
    if ((iVar4 != 0) && (iVar4 = strcmp(__s1,"mod"), iVar4 != 0)) goto LAB_0046f6c4;
    if ((pcVar3 == (char *)0x0) || (*pcVar3 == '\0')) {
      pcVar3 = "0";
    }
    local_34 = pcVar3;
    iVar4 = set_group_to_kernel("dns_group",__s1,&local_38);
    if (iVar4 < 0) goto LAB_0046f6c4;
    iVar5 = strcmp(__s1,"mod");
    if (iVar5 == 0) {
      jhl_parm_get("dns_group",acStack_32038,0x19000);
      iVar2 = nvparm_del_str(acStack_32038,0x3c,6,iVar2,0x7c,0,acStack_19038);
      bVar1 = iVar2 != 0;
    }
    sprintf(acStack_32038,"%s|%d|0|0<",local_38,iVar4);
    if (!bVar1) {
      jhl_parm_get("dns_group",acStack_19038);
      strcmp(acStack_19038," ");
    }
    strcat(acStack_19038,acStack_32038);
  }
  jhl_parm_set("dns_group",acStack_19038);
  jhl_parm_commit();
LAB_0046f6c4:
  dns_group_data(param_1);
  return;
}

