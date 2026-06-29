/* 
 * Function: dns_member_asp 
 * Address: 0x46fcb4 
 * Callers:  
 * Callees: 0x40cca0(httpd_get_parm), 0x40f5f4(httpd_cgi_ret), 0x46f320(dns_group_data), 0x46f9a8(get_dns_member_mem_by_id) 
 */

void dns_member_asp(undefined4 param_1)

{
  bool bVar1;
  int iVar2;
  char *pcVar3;
  char *pcVar4;
  char *pcVar5;
  char *__s1;
  int iVar6;
  undefined4 uVar7;
  char acStack_4b040 [12];
  char acStack_4b034 [4];
  char cStack_4b030;
  char acStack_32040 [102400];
  char *pcStack_19040;
  int iStack_1903c;
  char *pcStack_19038;
  char acStack_19030 [102408];
  
  iVar2 = httpd_get_parm(param_1,"name");
  bVar1 = false;
  pcVar3 = (char *)httpd_get_parm(param_1,&DAT_00589404);
  pcVar4 = (char *)httpd_get_parm(param_1,"mem");
  pcVar5 = (char *)httpd_get_parm(param_1,&DAT_00589400);
  __s1 = (char *)httpd_get_parm(param_1,&DAT_0057e6f4);
  if ((__s1 == (char *)0x0) ||
     (((iVar6 = strcmp(__s1,"add"), iVar6 != 0 && (iVar6 = strcmp(__s1,"mod"), iVar6 != 0)) &&
      (iVar6 = strcmp(__s1,"del"), iVar6 != 0)))) {
    uVar7 = 0xf;
    acStack_4b034[0] = 't';
    acStack_4b034[1] = '\'';
    acStack_4b034[2] = '}';
    acStack_4b034[3] = '\0';
    acStack_4b040[8] = 't';
    acStack_4b040[9] = ' ';
    acStack_4b040[10] = 'o';
    acStack_4b040[0xb] = 'p';
LAB_00470088:
    builtin_strncpy(acStack_4b040,"{err:\'no",8);
    httpd_cgi_ret(param_1,acStack_4b040,uVar7,4);
    return;
  }
  if (iVar2 == 0) {
    uVar7 = 0x10;
    cStack_4b030 = '\0';
    acStack_4b040[8] = 't';
    acStack_4b040[9] = ' ';
    acStack_4b040[10] = 'n';
    acStack_4b040[0xb] = 'a';
    acStack_4b034[0] = 'm';
    acStack_4b034[1] = 'e';
    acStack_4b034[2] = '\'';
    acStack_4b034[3] = '}';
    goto LAB_00470088;
  }
  iStack_1903c = iVar2;
  iVar2 = strcmp(__s1,"del");
  if ((iVar2 == 0) || (iVar2 = strcmp(__s1,"mod"), iVar2 == 0)) {
    if ((pcVar5 == (char *)0x0) || (*pcVar5 == '\0')) {
      pcVar5 = "0";
    }
    pcStack_19040 = pcVar5;
    jhl_parm_get(PTR_s_dns_member_005cfad8,acStack_4b040,0x19000);
    iVar2 = nvparm_del_str(acStack_4b040,0x3c,5,iStack_1903c,0x7c,1,acStack_32040);
    bVar1 = iVar2 != 0;
    memset(acStack_19030,0,0x19000);
    get_dns_member_mem_by_id(acStack_32040,acStack_19030,0x19000,pcStack_19040);
    pcStack_19038 = acStack_19030;
    set_group_to_kernel(PTR_s_dns_member_005cfad8,&DAT_0057fda8,&pcStack_19040);
  }
  iVar2 = strcmp(__s1,"add");
  if ((iVar2 == 0) || (iVar2 = strcmp(__s1,"mod"), iVar2 == 0)) {
    if ((pcVar3 == (char *)0x0) || (*pcVar3 == '\0')) {
      pcVar3 = "0";
    }
    if ((pcVar4 == (char *)0x0) || (*pcVar4 == '\0')) {
      pcVar4 = "";
    }
    pcStack_19040 = pcVar3;
    pcStack_19038 = pcVar4;
    iVar2 = set_group_to_kernel(PTR_s_dns_member_005cfad8,&DAT_0057fdc4,&pcStack_19040);
    if (iVar2 < 0) goto LAB_0046ff80;
    sprintf(acStack_4b040,"%s|%s|%s<",pcStack_19040,iStack_1903c,pcStack_19038);
    if (bVar1) {
      strcat(acStack_32040,acStack_4b040);
      goto LAB_0046ff80;
    }
    jhl_parm_get(PTR_s_dns_member_005cfad8,acStack_32040);
    strcmp(acStack_32040," ");
    strcat(acStack_32040,acStack_4b040);
  }
  else {
LAB_0046ff80:
    if (!bVar1) goto LAB_0046ffd0;
  }
  jhl_parm_set(PTR_s_dns_member_005cfad8,acStack_32040);
  jhl_parm_commit();
LAB_0046ffd0:
  dns_group_data(param_1);
  return;
}

