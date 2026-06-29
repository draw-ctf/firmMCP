/* 
 * Function: time_group_data 
 * Address: 0x471190 
 * Callers: 0x471298(time_group_asp) 
 * Callees: 0x40f5f4(httpd_cgi_ret) 
 */

void time_group_data(undefined4 param_1)

{
  int iVar1;
  uint uVar2;
  uint uVar3;
  char acStack_19010 [102400];
  
  iVar1 = nvram_get("time_group");
  if (iVar1 != 0) {
    uVar2 = snprintf(acStack_19010,0x19000,"{all:\'%s\'}",iVar1);
    uVar3 = 0x18fff;
    if (uVar2 < 0x19000) {
      uVar3 = uVar2;
    }
    httpd_cgi_ret(param_1,acStack_19010,uVar3,4);
    return;
  }
  uVar2 = snprintf(acStack_19010,0x19000,"{all:\'%s\'}"," ");
  uVar3 = 0x18fff;
  if (uVar2 < 0x19000) {
    uVar3 = uVar2;
  }
  httpd_cgi_ret(param_1,acStack_19010,uVar3,4);
  return;
}

