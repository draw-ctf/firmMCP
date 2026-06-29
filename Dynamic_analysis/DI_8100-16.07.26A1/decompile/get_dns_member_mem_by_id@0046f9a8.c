/* 
 * Function: get_dns_member_mem_by_id 
 * Address: 0x46f9a8 
 * Callers: 0x46fcb4(dns_member_asp) 
 * Callees:  
 */

int get_dns_member_mem_by_id(char *param_1,int param_2,int param_3,char *param_4)

{
  int iVar1;
  int iVar2;
  size_t sVar3;
  undefined1 *puVar4;
  int iVar5;
  char acStack_26008 [102400];
  char acStack_d008 [28672];
  undefined1 auStack_6008 [22528];
  undefined4 local_808 [500];
  char *local_38 [2];
  undefined4 local_30;
  
  strncpy(acStack_26008,param_1,0x19000);
  iVar1 = split_string(acStack_26008,0x3c,local_808,500);
  iVar5 = 0;
  if (0 < iVar1) {
    puVar4 = auStack_6008;
    do {
      while( true ) {
        strncpy(acStack_d008,*(char **)(puVar4 + 0x5800),0xc800);
        iVar2 = split_string(*(undefined4 *)(puVar4 + 0x5800),0x7c,local_38,4);
        iVar1 = iVar1 + -1;
        puVar4 = puVar4 + 4;
        if (0 < iVar2) break;
LAB_0046fa88:
        if (iVar1 == 0) goto LAB_0046fb4c;
      }
      sVar3 = param_3 - iVar5;
      iVar2 = strcmp(local_38[0],param_4);
      if (iVar2 != 0) goto LAB_0046fa88;
      iVar2 = snprintf((char *)(param_2 + iVar5),sVar3,"%s,",local_30);
      if ((int)sVar3 <= iVar2) {
        iVar2 = sVar3 - 1;
      }
      iVar5 = iVar5 + iVar2;
    } while (iVar1 != 0);
  }
LAB_0046fb4c:
  iVar1 = f_read("/root/dns_member_sys.cfg",acStack_26008,0x19000);
  acStack_26008[iVar1] = '\0';
  iVar1 = split_string(acStack_26008,0x3c,local_808,500);
  if (0 < iVar1) {
    puVar4 = auStack_6008;
    do {
      while( true ) {
        strncpy(acStack_d008,*(char **)(puVar4 + 0x5800),0xc800);
        iVar2 = split_string(*(undefined4 *)(puVar4 + 0x5800),0x7c,local_38,4);
        iVar1 = iVar1 + -1;
        puVar4 = puVar4 + 4;
        if (0 < iVar2) break;
LAB_0046fbb4:
        if (iVar1 == 0) {
          return iVar5;
        }
      }
      sVar3 = param_3 - iVar5;
      iVar2 = strcmp(local_38[0],param_4);
      if (iVar2 != 0) goto LAB_0046fbb4;
      iVar2 = snprintf((char *)(param_2 + iVar5),sVar3,"%s,",local_30);
      if ((int)sVar3 <= iVar2) {
        iVar2 = sVar3 - 1;
      }
      iVar5 = iVar5 + iVar2;
    } while (iVar1 != 0);
  }
  return iVar5;
}

