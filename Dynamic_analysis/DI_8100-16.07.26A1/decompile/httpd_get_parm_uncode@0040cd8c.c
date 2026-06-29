/* 
 * Function: httpd_get_parm_uncode 
 * Address: 0x40cd8c 
 * Callers: 0x45c2ac(user_sms_asp), 0x472664(web_keyword_asp) 
 * Callees:  
 */

char * httpd_get_parm_uncode(int param_1,char *param_2)

{
  char cVar1;
  char *pcVar2;
  undefined4 *puVar3;
  char *pcVar4;
  char *pcVar5;
  
  pcVar2 = *(char **)(param_1 + 0x20);
  puVar3 = (undefined4 *)(param_1 + 0x20);
  if (pcVar2 != (char *)0x0) {
    do {
      pcVar4 = param_2;
      if (*pcVar2 == *param_2) {
        do {
          cVar1 = pcVar4[1];
          pcVar4 = pcVar4 + 2;
          pcVar5 = pcVar2 + 1;
          if (pcVar2[1] != cVar1) break;
          cVar1 = *pcVar4;
          pcVar2 = pcVar2 + 2;
          pcVar5 = pcVar2;
        } while (*pcVar2 == cVar1);
      }
      else {
        cVar1 = *param_2;
        pcVar5 = pcVar2;
      }
      if ((cVar1 == '\0') && (*pcVar5 == '=')) {
        return pcVar5 + 1;
      }
      puVar3 = puVar3 + 1;
      pcVar2 = (char *)*puVar3;
    } while (pcVar2 != (char *)0x0);
  }
  return (char *)0x0;
}

