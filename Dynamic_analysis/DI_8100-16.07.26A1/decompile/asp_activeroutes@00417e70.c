/* 
 * Function: asp_activeroutes 
 * Address: 0x417e70 
 * Callers: 0x420e0c(router_data) 
 * Callees:  
 */

int asp_activeroutes(char *param_1)

{
  FILE *__stream;
  char *pcVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  undefined4 uVar5;
  char acStack_288 [512];
  undefined1 auStack_88 [24];
  char local_70 [4];
  char local_6c [12];
  undefined2 local_60 [8];
  char acStack_50 [16];
  in_addr local_40;
  uint local_3c;
  undefined4 local_38;
  in_addr local_34;
  in_addr local_30 [2];
  
  builtin_strncpy(param_1,"\"activeroutes\" : [",0x13);
  __stream = fopen("/proc/net/route","r");
  iVar3 = 0x12;
  iVar4 = 0;
  if (__stream == (FILE *)0x0) {
LAB_0041807c:
    (param_1 + iVar3)[1] = '\0';
    param_1[iVar3] = ']';
    return iVar3 + 1;
  }
  uVar5._0_1_ = 'd';
  uVar5._1_1_ = 'e';
  uVar5._2_1_ = 'f';
  uVar5._3_1_ = 'a';
  do {
    pcVar1 = fgets(acStack_288,0x200,__stream);
    while( true ) {
      if (pcVar1 == (char *)0x0) {
        fclose(__stream);
        goto LAB_0041807c;
      }
      iVar2 = sscanf(acStack_288,"%16s%x%x%x%*s%*s%u%x",auStack_88,local_30,&local_40,&local_3c,
                     &local_38,&local_34);
      if ((iVar2 != 6) || (((local_3c ^ 1) & 1) != 0)) break;
      if (local_30[0].s_addr == 0) {
        local_6c[0] = 'u';
        local_6c[1] = 'l';
        local_6c[2] = 't';
        local_6c[3] = '\0';
        local_70 = (char  [4])uVar5;
      }
      else {
        pcVar1 = inet_ntoa(local_30[0]);
        strcpy(local_70,pcVar1);
      }
      if (local_40.s_addr == 0) {
        local_60[0] = 0x2a;
      }
      else {
        pcVar1 = inet_ntoa(local_40);
        strcpy((char *)local_60,pcVar1);
      }
      pcVar1 = inet_ntoa(local_34);
      strcpy(acStack_50,pcVar1);
      if (iVar4 == 0) {
        pcVar1 = "";
      }
      else {
        pcVar1 = ",";
      }
      iVar2 = sprintf(param_1 + iVar3,
                      "%s{\"dev\":\"%s\",\"dst\":\"%s\",\"gw\":\"%s\",\"mask\":\"%s\",\"met\":%u}",
                      pcVar1,auStack_88,local_70,local_60,acStack_50,local_38);
      iVar3 = iVar3 + iVar2;
      pcVar1 = fgets(acStack_288,0x200,__stream);
      iVar4 = iVar4 + 1;
    }
  } while( true );
}

