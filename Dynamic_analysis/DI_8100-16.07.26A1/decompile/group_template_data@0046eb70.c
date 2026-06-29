/* 
 * Function: group_template_data 
 * Address: 0x46eb70 
 * Callers: 0x46ecec(user_group_asp), 0x470744(ips_group_asp) 
 * Callees: 0x40f5f4(httpd_cgi_ret) 
 */

void group_template_data(undefined4 param_1,undefined4 param_2)

{
  char *pcVar1;
  int iVar2;
  uint uVar3;
  uint uVar4;
  char acStack_19010 [102400];
  
  pcVar1 = (char *)nvram_get(param_2);
  if (pcVar1 == (char *)0x0) {
    pcVar1 = " ";
    iVar2 = nvram_get("group_attr");
  }
  else {
    iVar2 = nvram_get("group_attr");
  }
  if (iVar2 != 0) {
    uVar3 = snprintf(acStack_19010,0x19000,"{attr:\'%s\',all:\'%s\'}",iVar2,pcVar1);
    uVar4 = 0x18fff;
    if (uVar3 < 0x19000) {
      uVar4 = uVar3;
    }
    httpd_cgi_ret(param_1,acStack_19010,uVar4,4);
    return;
  }
  uVar3 = snprintf(acStack_19010,0x19000,"{attr:\'%s\',all:\'%s\'}",&DAT_00589334,pcVar1);
  uVar4 = 0x18fff;
  if (uVar3 < 0x19000) {
    uVar4 = uVar3;
  }
  httpd_cgi_ret(param_1,acStack_19010,uVar4,4);
  return;
}

