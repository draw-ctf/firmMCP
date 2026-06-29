/* 
 * Function: exec_service 
 * Address: 0x4178b0 
 * Callers: 0x429590(mr_addr_update_asp), 0x42bfd0(prepare_upgrade), 0x4510b8(thd_update_asp), 0x46a438(wayos_guanggao_asp), 0x46a6d0(FUN_0046a6d0), 0x482bbc(url_update_asp) 
 * Callees:  
 */

void exec_service(char *param_1)

{
  bool bVar1;
  char *pcVar2;
  int iVar3;
  int iVar4;
  
  iVar4 = 10;
  while (((pcVar2 = (char *)nvram_get("action_service"), pcVar2 == (char *)0x0 ||
          (iVar3 = strcmp(pcVar2,""), iVar3 != 0)) && (bVar1 = 0 < iVar4, iVar4 = iVar4 + -1, bVar1)
         )) {
    sleep(1);
  }
  nvram_set("action_service",param_1);
  iVar4 = 3;
  kill(1,0x10);
  while( true ) {
    pcVar2 = (char *)nvram_get("action_service");
    if (pcVar2 == (char *)0x0) {
      return;
    }
    iVar3 = strcmp(pcVar2,param_1);
    if (iVar3 != 0) break;
    bVar1 = iVar4 < 1;
    iVar4 = iVar4 + -1;
    if (bVar1) {
      return;
    }
    sleep(1);
  }
  return;
}

