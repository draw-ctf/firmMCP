/* 
 * Function: get_json_data_len 
 * Address: 0x43e070 
 * Callers: 0x43e264(FUN_0043e264) 
 * Callees:  
 */

int get_json_data_len(char *param_1,char *param_2)

{
  char cVar1;
  bool bVar2;
  int iVar3;
  char *pcVar4;
  
  cVar1 = *param_1;
  bVar2 = false;
  pcVar4 = param_2;
  do {
    while( true ) {
      if (cVar1 == '\0') {
        iVar3 = (int)pcVar4 - (int)param_2;
        if (!bVar2) {
          iVar3 = 0;
        }
        *pcVar4 = '\0';
        return iVar3;
      }
      param_1 = param_1 + 1;
      if (cVar1 != '\'') break;
      *pcVar4 = '\\';
      pcVar4[1] = '\'';
      pcVar4[2] = '\0';
LAB_0043e108:
      cVar1 = *param_1;
      bVar2 = true;
      pcVar4 = pcVar4 + 2;
    }
    if (cVar1 == '\n') {
      *pcVar4 = '\\';
      pcVar4[1] = 'n';
      pcVar4[2] = '\0';
      goto LAB_0043e108;
    }
    if (cVar1 == '\r') {
      *pcVar4 = '\\';
      pcVar4[1] = 'r';
      pcVar4[2] = '\0';
      goto LAB_0043e108;
    }
    *pcVar4 = cVar1;
    cVar1 = *param_1;
    pcVar4 = pcVar4 + 1;
  } while( true );
}

