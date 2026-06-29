/* 
 * Function: jhl_web_save_parms 
 * Address: 0x41b77c 
 * Callers: 0x41b9d0(ident_webset), 0x41bb60(lan_webset), 0x41eac4(base_time_webset), 0x46ab7c(vpn_asp) 
 * Callees: 0x40cca0(httpd_get_parm) 
 */

undefined4 jhl_web_save_parms(undefined4 param_1,undefined4 *param_2,int param_3)

{
  char *pcVar1;
  char *__s1;
  int iVar2;
  undefined4 *puVar3;
  int iVar4;
  undefined4 uVar5;
  
  iVar4 = 0;
  uVar5 = 0;
  if (((char *)*param_2 != (char *)0x0) && (*(char *)*param_2 != '\0')) {
    iVar2 = 0;
    do {
      puVar3 = (undefined4 *)(iVar2 + (int)param_2);
      pcVar1 = (char *)httpd_get_parm(param_1,*puVar3);
      if (((pcVar1 == (char *)0x0) || (iVar2 = strcmp(pcVar1,"undefined"), iVar2 == 0)) ||
         ((__s1 = (char *)nvram_get(*puVar3), __s1 != (char *)0x0 &&
          (iVar2 = strcmp(__s1,pcVar1), iVar2 == 0)))) {
        pcVar1 = (char *)param_2[iVar4 + 1];
      }
      else {
        if (param_3 == 1) {
          nvram_set(*puVar3,pcVar1);
        }
        uVar5 = 1;
        pcVar1 = (char *)param_2[iVar4 + 1];
      }
      iVar2 = (iVar4 + 1) * 4;
    } while ((pcVar1 != (char *)0x0) && (iVar4 = iVar4 + 1, *pcVar1 != '\0'));
  }
  return uVar5;
}

