/* 
 * Function: upgrade_filter_data 
 * Address: 0x45ef0c 
 * Callers:  
 * Callees: 0x40cca0(httpd_get_parm), 0x40f5f4(httpd_cgi_ret) 
 */

void upgrade_filter_data(undefined4 param_1)

{
  char *pcVar1;
  int iVar2;
  uint uVar3;
  uint uVar4;
  int iVar5;
  char *pcVar6;
  char acStack_218 [512];
  
  pcVar1 = (char *)httpd_get_parm(param_1,&DAT_0057e6f4);
  pcVar6 = (char *)0x0;
  iVar5 = 0;
  if (pcVar1 == (char *)0x0) {
LAB_0045ef94:
    uVar3 = snprintf(acStack_218,0x200,
                     "{\"tzktime\":\"%s\",\"tzkname\":\"%s\",\"JHL_ROUTER_MODEL\":\"%s\"}",pcVar6,
                     iVar5,&DAT_0057e068);
    uVar4 = 0x1ff;
    if (uVar3 < 0x200) {
      uVar4 = uVar3;
    }
    httpd_cgi_ret(param_1,acStack_218,uVar4,4);
    return;
  }
  iVar2 = strcmp(pcVar1,"get");
  if (iVar2 == 0) {
    pcVar6 = (char *)nvram_get("tzk_time");
    if (pcVar6 == (char *)0x0) {
      pcVar6 = "";
    }
    iVar5 = nvram_get("tzk_name");
    if (iVar5 == 0) {
      uVar3 = snprintf(acStack_218,0x200,
                       "{\"tzktime\":\"%s\",\"tzkname\":\"%s\",\"JHL_ROUTER_MODEL\":\"%s\"}",pcVar6,
                       "",&DAT_0057e068);
      uVar4 = 0x1ff;
      if (uVar3 < 0x200) {
        uVar4 = uVar3;
      }
      httpd_cgi_ret(param_1,acStack_218,uVar4,4);
      return;
    }
    goto LAB_0045ef94;
  }
  iVar2 = strcmp(pcVar1,"set");
  if (iVar2 != 0) goto LAB_0045ef94;
  pcVar1 = (char *)httpd_get_parm(param_1,"time");
  pcVar6 = (char *)httpd_get_parm(param_1,"name");
  if (pcVar1 == (char *)0x0) {
    pcVar1 = (char *)nvram_get("tzk_time");
    if (pcVar1 == (char *)0x0) {
      pcVar1 = "";
    }
  }
  else {
    nvram_set("tzk_time",pcVar1);
  }
  if (pcVar6 == (char *)0x0) {
    pcVar6 = (char *)nvram_get("tzk_name");
    if (pcVar6 == (char *)0x0) {
      pcVar6 = "";
      jhl_parm_commit();
      goto LAB_0045f134;
    }
  }
  else {
    nvram_set("tzk_name",pcVar6);
  }
  jhl_parm_commit();
LAB_0045f134:
  uVar3 = snprintf(acStack_218,0x200,
                   "{\"tzktime\":\"%s\",\"tzkname\":\"%s\",\"JHL_ROUTER_MODEL\":\"%s\"}",pcVar1,
                   pcVar6,&DAT_0057e068);
  uVar4 = 0x1ff;
  if (uVar3 < 0x200) {
    uVar4 = uVar3;
  }
  httpd_cgi_ret(param_1,acStack_218,uVar4,4);
  return;
}

