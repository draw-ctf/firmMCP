/* 
 * Function: get_client_info 
 * Address: 0x417d2c 
 * Callers: 0x41b0f4(base_network_data), 0x420410(macset_data) 
 * Callees:  
 */

undefined4 get_client_info(undefined4 param_1,undefined4 param_2,int param_3)

{
  FILE *__stream;
  char *pcVar1;
  int iVar2;
  in_addr_t iVar3;
  char acStack_130 [256];
  char acStack_30 [16];
  
  __stream = fopen("/proc/net/arp","r");
  if (__stream != (FILE *)0x0) {
    while( true ) {
      pcVar1 = fgets(acStack_130,0x100,__stream);
      if (pcVar1 == (char *)0x0) break;
      iVar2 = sscanf(acStack_130,"%15s %*s %*s %17s %*s %16s",acStack_30,param_1,param_2);
      if ((iVar2 == 3) && (iVar3 = inet_addr(acStack_30), iVar3 == *(in_addr_t *)(param_3 + 4))) {
        fclose(__stream);
        return 1;
      }
    }
    fclose(__stream);
  }
  return 0;
}

