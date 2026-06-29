/* 
 * Function: asp_jhl_dns 
 * Address: 0x4186ac 
 * Callers: 0x4187e0(state_view_data) 
 * Callees:  
 */

char * asp_jhl_dns(char *param_1,undefined4 param_2)

{
  in_addr_t *piVar1;
  in_addr_t *piVar2;
  size_t sVar3;
  char *pcVar4;
  char *pcVar5;
  int iVar6;
  
  *param_1 = '\0';
  piVar2 = (in_addr_t *)jhl_get_dns(param_2);
  param_1[2] = '\0';
  param_1[1] = ' ';
  *param_1 = '[';
  iVar6 = 0;
  piVar1 = piVar2;
  if (0 < (int)*piVar2) {
    do {
      sVar3 = strlen(param_1);
      pcVar4 = inet_ntoa((in_addr)piVar1[1]);
      pcVar5 = "";
      if (iVar6 != 0) {
        pcVar5 = ",";
      }
      sprintf(param_1 + sVar3,"%s\"%s\"",pcVar5,pcVar4);
      iVar6 = iVar6 + 1;
      piVar1 = piVar1 + 1;
    } while (iVar6 < (int)*piVar2);
  }
  strcat(param_1,"]");
  return param_1;
}

