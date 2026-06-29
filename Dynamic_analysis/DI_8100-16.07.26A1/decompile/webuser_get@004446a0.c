/* 
 * Function: webuser_get 
 * Address: 0x4446a0 
 * Callers: 0x4449d8(FUN_004449d8) 
 * Callees:  
 */

int webuser_get(char *param_1,size_t param_2)

{
  undefined4 uVar1;
  int iVar2;
  undefined *puVar3;
  undefined **ppuVar4;
  int iVar5;
  undefined1 *puVar6;
  char *__s;
  undefined1 auStack_68 [32];
  undefined1 auStack_48 [32];
  
  memset(param_1,0,param_2);
  iVar5 = 0;
  if ((undefined **)webuser_list != &webuser_list) {
    ppuVar4 = (undefined **)webuser_list;
    __s = param_1;
    do {
      puVar6 = &DAT_00580d1c;
      if (ppuVar4[0x12] == (undefined *)0x0) {
        if (*(char *)((int)ppuVar4 + 0x53) != '\0') goto LAB_004447e4;
LAB_00444738:
        puVar3 = &DAT_0057fdc0;
        if (*(char *)((int)ppuVar4 + 0x52) == '\x01') {
          puVar3 = &DAT_005835dc;
        }
        iVar2 = sprintf(__s,"%s|%s|%s|%s|%s|%s<",puVar3,ppuVar4 + 2,ppuVar4 + 10,puVar6,
                        &DAT_00580d1c,ppuVar4 + 0x15);
      }
      else {
        puVar6 = (undefined1 *)IpToStr(auStack_68,ppuVar4[0x12]);
        if (*(char *)((int)ppuVar4 + 0x53) == '\0') goto LAB_00444738;
LAB_004447e4:
        uVar1 = MacToStr(auStack_48,ppuVar4 + 0x13);
        puVar3 = &DAT_0057fdc0;
        if (*(char *)((int)ppuVar4 + 0x52) == '\x01') {
          puVar3 = &DAT_005835dc;
        }
        iVar2 = sprintf(__s,"%s|%s|%s|%s|%s|%s<",puVar3,ppuVar4 + 2,ppuVar4 + 10,puVar6,uVar1,
                        ppuVar4 + 0x15);
      }
      iVar5 = iVar5 + iVar2;
      if ((int)(param_2 - 0x32) < iVar5) {
        return iVar5;
      }
      __s = param_1 + iVar5;
      ppuVar4 = (undefined **)*ppuVar4;
    } while (ppuVar4 != &webuser_list);
  }
  return iVar5;
}

