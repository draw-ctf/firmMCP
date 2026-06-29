/* 
 * Function: __auth_check_card_pwd 
 * Address: 0x44e4bc 
 * Callers:  
 * Callees:  
 */

undefined4 __auth_check_card_pwd(char *param_1,byte *param_2,char *param_3)

{
  size_t sVar1;
  int iVar2;
  undefined4 uVar3;
  uint uVar4;
  uint uVar5;
  char acStack_2878 [10240];
  undefined4 auStack_78 [12];
  undefined4 auStack_48 [12];
  
  sVar1 = strlen((char *)param_2);
  uVar3 = 0xffffffff;
  if (1 < sVar1) {
    uVar4 = *param_2 - 0x41 & 0xff;
    uVar5 = param_2[1] - 0x30 & 0xff;
    if (param_1 != (char *)0x0) {
      sVar1 = strlen(param_1);
      if (10 < sVar1) {
        memset(acStack_2878,0,0x2800);
        strncpy(acStack_2878,param_1,0x2800);
        iVar2 = split_string(acStack_2878,0x3c,auStack_78,10);
        if ((int)uVar4 < iVar2) {
          iVar2 = split_string(auStack_78[uVar4],0x7c,auStack_48,10);
          if ((int)uVar5 < iVar2) {
            iVar2 = strcmp((char *)auStack_48[uVar5],param_3);
            if (iVar2 == 0) {
              return 0;
            }
            return 0xfffffffe;
          }
        }
      }
    }
    uVar3 = 0xfffffffe;
  }
  return uVar3;
}

