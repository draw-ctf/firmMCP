/* 
 * Function: asp_lipp 
 * Address: 0x4184d4 
 * Callers: 0x42127c(nat_base_data), 0x421938(dmz_data) 
 * Callees:  
 */

int asp_lipp(char *param_1)

{
  char *pcVar1;
  int iVar2;
  char acStack_48 [64];
  
  pcVar1 = (char *)nvram_get("lan_ipaddr");
  iVar2 = 0;
  if (pcVar1 != (char *)0x0) {
    strcpy(acStack_48,pcVar1);
    pcVar1 = strrchr(acStack_48,0x2e);
    if (pcVar1 != (char *)0x0) {
      *pcVar1 = '\0';
    }
    iVar2 = sprintf(param_1,"%s",acStack_48);
  }
  return iVar2;
}

