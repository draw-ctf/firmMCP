/* 
 * Function: user_speed_data 
 * Address: 0x449de0 
 * Callers: 0x449ea0(FUN_00449ea0) 
 * Callees: 0x40f5f4(httpd_cgi_ret) 
 */

void user_speed_data(undefined4 param_1)

{
  char *pcVar1;
  int iVar2;
  char acStack_19008 [102400];
  
  memset(acStack_19008,0,0x19000);
  pcVar1 = (char *)nvram_get("user_speed_list");
  if (pcVar1 == (char *)0x0) {
    pcVar1 = "";
  }
  iVar2 = sprintf(acStack_19008,"{\"speed_list\":\"%s\"}",pcVar1);
  httpd_cgi_ret(param_1,acStack_19008,iVar2,4);
  return;
}

