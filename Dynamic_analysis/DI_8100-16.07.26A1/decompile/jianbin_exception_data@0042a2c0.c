/* 
 * Function: jianbin_exception_data 
 * Address: 0x42a2c0 
 * Callers:  
 * Callees: 0x40f5f4(httpd_cgi_ret) 
 */

void jianbin_exception_data(undefined4 param_1)

{
  char *pcVar1;
  char *pcVar2;
  int iVar3;
  char acStack_19010 [102400];
  
  memset(acStack_19010,0,0x19000);
  pcVar1 = (char *)nvram_get("jianbin_excep_dns");
  if (pcVar1 == (char *)0x0) {
    pcVar1 = "";
  }
  pcVar2 = (char *)nvram_get("jianbin_excep_fips");
  if (pcVar2 == (char *)0x0) {
    pcVar2 = "";
  }
  iVar3 = sprintf(acStack_19010,"{dns:\'%s\',fips:\'%s\'}",pcVar1,pcVar2);
  httpd_cgi_ret(param_1,acStack_19010,iVar3,4);
  return;
}

