/* 
 * Function: shibie_enable_data 
 * Address: 0x4746f4 
 * Callers:  
 * Callees: 0x40f5f4(httpd_cgi_ret) 
 */

void shibie_enable_data(undefined4 param_1)

{
  char *pcVar1;
  char *pcVar2;
  int iVar3;
  char acStack_19030 [102400];
  char *local_30;
  char *local_2c;
  char *local_28;
  char *local_24;
  undefined4 local_20;
  
  pcVar1 = (char *)nvram_get("SHIBIE_get_all");
  if ((pcVar1 == (char *)0x0) || (*pcVar1 == '\0')) {
    local_30 = "shibie_get_all.sh";
    local_2c = "ALL_SHIBIE";
    local_24 = "SHIBIE_enable_all";
    local_20 = 0;
    local_28 = "SHIBIE_get_all";
    _eval(&local_30,0,0,0);
    pcVar1 = (char *)nvram_get("SHIBIE_get_all");
    if (pcVar1 == (char *)0x0) {
      pcVar1 = "";
    }
  }
  pcVar2 = (char *)nvram_get("SHIBIE_enable_all");
  if (pcVar2 == (char *)0x0) {
    pcVar2 = "1";
  }
  iVar3 = sprintf(acStack_19030,"{shibie:\'%s\',all:\'%s\'}",pcVar1,pcVar2);
  httpd_cgi_ret(param_1,acStack_19030,iVar3,4);
  return;
}

