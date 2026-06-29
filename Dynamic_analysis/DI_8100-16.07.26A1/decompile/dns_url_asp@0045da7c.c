/* 
 * Function: dns_url_asp 
 * Address: 0x45da7c 
 * Callers:  
 * Callees: 0x40cca0(httpd_get_parm), 0x40f5f4(httpd_cgi_ret), 0x45d244(dns_url_data) 
 */

void dns_url_asp(undefined4 param_1)

{
  int iVar1;
  int iVar2;
  char *pcVar3;
  int iVar4;
  char acStack_19018 [4];
  char acStack_19014 [4];
  char acStack_19010 [4];
  char acStack_1900c [4];
  char acStack_19008 [4];
  char acStack_19004 [4];
  uint uStack_19000;
  
  iVar1 = httpd_get_parm(param_1,"name");
  iVar2 = httpd_get_parm(param_1,&DAT_00582880);
  pcVar3 = (char *)httpd_get_parm(param_1,&DAT_0057e6f4);
  if ((pcVar3 == (char *)0x0) ||
     ((iVar4 = strcmp(pcVar3,"add"), iVar4 != 0 && (iVar4 = strcmp(pcVar3,"del"), iVar4 != 0)))) {
    iVar1 = 0x11;
    acStack_19018[0] = '{';
    acStack_19018[1] = '\"';
    acStack_19018[2] = 'e';
    acStack_19018[3] = 'r';
    acStack_19014[0] = 'r';
    acStack_19014[1] = '\"';
    acStack_19014[2] = ':';
    acStack_19014[3] = '\"';
    acStack_19010[0] = 'n';
    acStack_19010[1] = 'o';
    acStack_19010[2] = 't';
    acStack_19010[3] = ' ';
    acStack_1900c[0] = 'o';
    acStack_1900c[1] = 'p';
    acStack_1900c[2] = 't';
    acStack_1900c[3] = '\"';
    acStack_19008[0] = '}';
    acStack_19008[1] = '\0';
    goto LAB_0045dc64;
  }
  if (iVar1 == 0) {
    iVar1 = 0x15;
    acStack_19018[0] = '{';
    acStack_19018[1] = '\"';
    acStack_19018[2] = 'e';
    acStack_19018[3] = 'r';
    acStack_19014[0] = 'r';
    acStack_19014[1] = '\"';
    acStack_19014[2] = ':';
    acStack_19014[3] = '\"';
    acStack_19010[0] = 'n';
    acStack_19010[1] = 'a';
    acStack_19010[2] = 'm';
    acStack_19010[3] = 'e';
    acStack_1900c[0] = ' ';
    acStack_1900c[1] = 'e';
    acStack_1900c[2] = 'r';
    acStack_1900c[3] = 'r';
    acStack_19008[0] = 'o';
    acStack_19008[1] = 'r';
    acStack_19008[2] = '!';
    acStack_19008[3] = '\"';
    acStack_19004[0] = '}';
    acStack_19004[1] = '\0';
    goto LAB_0045dc64;
  }
  iVar4 = strcmp(pcVar3,"del");
  if (iVar4 == 0) {
    iVar4 = dns_url_del(iVar1);
    if (iVar4 == -1) {
LAB_0045dd38:
      iVar1 = 0x18;
      acStack_19018[0] = '{';
      acStack_19018[1] = '\"';
      acStack_19018[2] = 'e';
      acStack_19018[3] = 'r';
      acStack_19014[0] = 'r';
      acStack_19014[1] = '\"';
      acStack_19014[2] = ':';
      acStack_19014[3] = '\"';
      acStack_19010[0] = 's';
      acStack_19010[1] = 'e';
      acStack_19010[2] = 't';
      acStack_19010[3] = '_';
      acStack_1900c[0] = 'o';
      acStack_1900c[1] = 'p';
      acStack_1900c[2] = 't';
      acStack_1900c[3] = ' ';
      acStack_19008[0] = 'f';
      acStack_19008[1] = 'a';
      acStack_19008[2] = 'l';
      acStack_19008[3] = 's';
      acStack_19004[0] = 'e';
      acStack_19004[1] = '!';
      acStack_19004[2] = '\"';
      acStack_19004[3] = '}';
      uStack_19000 = uStack_19000 & 0xffffff00;
      goto LAB_0045dc64;
    }
    if (iVar4 == 0) goto LAB_0045db4c;
  }
  else {
LAB_0045db4c:
    iVar4 = strcmp(pcVar3,"add");
    if (iVar4 != 0) {
LAB_0045db90:
      iVar1 = dns_url_get(acStack_19018,0x19000);
      if (iVar1 == 0) {
        pcVar3 = "";
      }
      else {
        pcVar3 = acStack_19018;
      }
      jhl_parm_set("dnsUrl",pcVar3);
      jhl_parm_commit();
      dns_url_data(param_1);
      return;
    }
    if (iVar2 == 0) {
      iVar1 = 0x1b;
      acStack_19018[0] = '{';
      acStack_19018[1] = '\"';
      acStack_19018[2] = 'e';
      acStack_19018[3] = 'r';
      uStack_19000._0_1_ = '!';
      uStack_19000._1_1_ = '\"';
      uStack_19000._2_1_ = '}';
      uStack_19000._3_1_ = '\0';
      acStack_19014[0] = 'r';
      acStack_19014[1] = '\"';
      acStack_19014[2] = ':';
      acStack_19014[3] = '\"';
      acStack_19010[0] = 'i';
      acStack_19010[1] = 'p';
      acStack_19010[2] = ' ';
      acStack_19010[3] = 'a';
      acStack_1900c[0] = 'd';
      acStack_1900c[1] = 'd';
      acStack_1900c[2] = 'r';
      acStack_1900c[3] = 'e';
      acStack_19008[0] = 's';
      acStack_19008[1] = 's';
      acStack_19008[2] = ' ';
      acStack_19008[3] = 'e';
      acStack_19004[0] = 'r';
      acStack_19004[1] = 'r';
      acStack_19004[2] = 'o';
      acStack_19004[3] = 'r';
      goto LAB_0045dc64;
    }
    iVar4 = dns_url_add(iVar1,iVar2,0);
    if (iVar4 == -1) goto LAB_0045dd38;
    if (iVar4 == 0) goto LAB_0045db90;
  }
  if ((0x37 < iVar4 - 1U) ||
     (pcVar3 = *(char **)(jhlret_err_str + iVar4 * 4), pcVar3 == (char *)0x0)) {
    pcVar3 = "not find err!";
  }
  iVar1 = sprintf(acStack_19018,"{\"err\":\"%s\"}",pcVar3);
LAB_0045dc64:
  httpd_cgi_ret(param_1,acStack_19018,iVar1,4);
  return;
}

