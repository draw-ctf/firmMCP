/* 
 * Function: FUN_00456d74 
 * Address: 0x456d74 
 * Callers:  
 * Callees: 0x40f5f4(httpd_cgi_ret) 
 */

void FUN_00456d74(undefined4 param_1)

{
  char *pcVar1;
  uint uVar2;
  uint uVar3;
  char acStack_19010 [102400];
  
  pcVar1 = (char *)nvram_get("pppoe_client_msg");
  if (pcVar1 == (char *)0x0) {
    pcVar1 = "";
  }
  uVar2 = snprintf(acStack_19010,0x19000,"{msg:\'%s\'}",pcVar1);
  uVar3 = 0x18fff;
  if (uVar2 < 0x19000) {
    uVar3 = uVar2;
  }
  httpd_cgi_ret(param_1,acStack_19010,uVar3,4);
  return;
}

