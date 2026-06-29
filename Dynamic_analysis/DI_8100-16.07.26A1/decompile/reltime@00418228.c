/* 
 * Function: reltime 
 * Address: 0x418228 
 * Callers: 0x418360(jhl_link_uptime), 0x41841c(jhl_vpn_link_uptime) 
 * Callees:  
 */

char * reltime(char *param_1,int param_2)

{
  char *pcVar1;
  
  if (param_2 < 0) {
    param_2 = 0;
  }
  pcVar1 = "";
  if (param_2 / 0x15180 != 1) {
    pcVar1 = "s";
  }
  sprintf(param_1,"%d day%s, %02d:%02d:%02d",param_2 / 0x15180,pcVar1,
          ((param_2 / 0x3c) / 0x3c) % 0x18,(param_2 / 0x3c) % 0x3c,param_2 % 0x3c);
  return param_1;
}

