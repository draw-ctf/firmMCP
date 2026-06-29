/* 
 * Function: FUN_0045e3b4 
 * Address: 0x45e3b4 
 * Callers:  
 * Callees: 0x40cca0(httpd_get_parm), 0x40f5f4(httpd_cgi_ret), 0x45e328(mail_firewall_data) 
 */

void FUN_0045e3b4(undefined4 param_1)

{
  bool bVar1;
  int iVar2;
  undefined4 uVar3;
  char *__s1;
  int iVar4;
  char acStack_32020 [16];
  char acStack_32010 [2];
  char cStack_3200e;
  char acStack_19020 [102400];
  
  iVar2 = httpd_get_parm(param_1,"name");
  bVar1 = false;
  uVar3 = httpd_get_parm(param_1,"url");
  __s1 = (char *)httpd_get_parm(param_1,&DAT_0057e6f4);
  if ((__s1 == (char *)0x0) ||
     ((((iVar4 = strcmp(__s1,"add"), iVar4 != 0 && (iVar4 = strcmp(__s1,"mod"), iVar4 != 0)) &&
       (iVar4 = strcmp(__s1,"del"), iVar4 != 0)) && (iVar4 = strcmp(__s1,"def"), iVar4 != 0)))) {
    uVar3 = 0x11;
    acStack_32010[0] = '}';
    acStack_32010[1] = '\0';
    acStack_32020[0xc] = 'o';
    acStack_32020[0xd] = 'p';
    acStack_32020[0xe] = 't';
    acStack_32020[0xf] = '\"';
  }
  else {
    if (iVar2 != 0) {
      iVar4 = strcmp(__s1,"del");
      if ((iVar4 == 0) || (iVar4 = strcmp(__s1,"mod"), iVar4 == 0)) {
        jhl_parm_get("mail_firewall_rules",acStack_32020,0x19000);
        url_member_add(0x45,iVar2,uVar3,0);
        iVar4 = nvparm_del_str(acStack_32020,0x3c,4,iVar2,0x7c,0,acStack_19020);
        if (iVar4 != 0) {
          bVar1 = true;
        }
      }
      iVar4 = strcmp(__s1,"add");
      if ((iVar4 == 0) || (iVar4 = strcmp(__s1,"mod"), iVar4 == 0)) {
        sprintf(acStack_32020,"%s|%s<",iVar2,uVar3);
        if (!bVar1) {
          jhl_parm_get("mail_firewall_rules",acStack_19020);
          bVar1 = true;
        }
        strcat(acStack_19020,acStack_32020);
        url_member_del(uVar3);
      }
      if (bVar1) {
        jhl_parm_set("mail_firewall_rules",acStack_19020);
        jhl_parm_commit();
      }
      mail_firewall_data(param_1);
      return;
    }
    uVar3 = 0x12;
    cStack_3200e = '\0';
    acStack_32020[0xc] = 'n';
    acStack_32020[0xd] = 'a';
    acStack_32020[0xe] = 'm';
    acStack_32020[0xf] = 'e';
    acStack_32010[0] = '\"';
    acStack_32010[1] = '}';
  }
  builtin_strncpy(acStack_32020,"{\"err\":\"not ",0xc);
  httpd_cgi_ret(param_1,acStack_32020,uVar3,4);
  return;
}

