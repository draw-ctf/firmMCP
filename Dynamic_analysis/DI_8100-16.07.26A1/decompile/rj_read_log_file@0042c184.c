/* 
 * Function: rj_read_log_file 
 * Address: 0x42c184 
 * Callers: 0x42c388(FUN_0042c388) 
 * Callees:  
 */

undefined4 rj_read_log_file(char *param_1,int param_2,char *param_3,size_t param_4)

{
  char cVar1;
  int iVar2;
  FILE *__stream;
  char *pcVar3;
  undefined4 uVar4;
  int iVar5;
  undefined4 uVar6;
  char local_450 [1024];
  char *local_50 [3];
  undefined4 local_44;
  uint local_28 [2];
  
  iVar2 = get_uptime2(local_28);
  uVar6 = 0;
  iVar5 = 0;
  uVar4 = 0;
  if ((iVar2 == 0) && (param_1 != (char *)0x0)) {
    __stream = fopen(param_1,"r");
    do {
      uVar4 = uVar6;
      if (__stream == (FILE *)0x0) goto LAB_0042c350;
      pcVar3 = fgets(local_450,0x400,__stream);
      if (pcVar3 == (char *)0x0) goto LAB_0042c33c;
      pcVar3 = local_450;
      cVar1 = local_450[0];
      while (cVar1 != '\0') {
        while ((cVar1 == '\n' || (cVar1 == '\r'))) {
          *pcVar3 = '\0';
          pcVar3 = pcVar3 + 1;
          cVar1 = *pcVar3;
          if (cVar1 == '\0') goto LAB_0042c288;
        }
        pcVar3 = pcVar3 + 1;
        cVar1 = *pcVar3;
      }
LAB_0042c288:
      iVar2 = split_string(local_450,0x3c,local_50,10);
    } while ((iVar2 < 4) || (iVar2 = J_atoi(local_44), iVar2 + 300U <= local_28[0]));
    uVar6 = 1;
    if ((-1 < (int)(param_4 - 0x32)) && (param_2 == 3)) {
      cVar1 = *local_50[0];
      pcVar3 = local_50[0];
      while (cVar1 != '\0') {
        if (cVar1 == ':') {
          *pcVar3 = '\0';
        }
        pcVar3 = pcVar3 + 1;
        cVar1 = *pcVar3;
      }
      iVar5 = snprintf(param_3,param_4,"%s",local_50[0]);
      if ((int)param_4 <= iVar5) {
        iVar5 = param_4 - 1;
      }
    }
LAB_0042c33c:
    uVar4 = uVar6;
    if (__stream != (FILE *)0x0) {
      fclose(__stream);
    }
LAB_0042c350:
    param_3[iVar5] = '\0';
  }
  return uVar4;
}

