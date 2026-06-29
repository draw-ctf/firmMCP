/* 
 * Function: NetworkTypeInUseSanity 
 * Address: 0x47c0b0 
 * Callers: 0x47c1c4(get_site_survey_data), 0x47cee8(get_site_survey_info) 
 * Callees:  
 */

int NetworkTypeInUseSanity(int param_1)

{
  int iVar1;
  uint uVar2;
  byte bVar3;
  int iVar4;
  
  iVar4 = 1;
  if (*(byte *)(param_1 + 6) < 0xf) {
    uVar2 = 0;
    iVar1 = param_1;
    if (*(byte *)(param_1 + 0x61) != 0) {
      do {
        uVar2 = uVar2 + 1 & 0xff;
        bVar3 = *(byte *)(iVar1 + 0x55) & 0x7f;
        if ((((bVar3 != 2) && (bVar3 != 4)) && (bVar3 != 0xb)) && (bVar3 != 0x16)) {
          iVar4 = 3;
          break;
        }
        iVar1 = uVar2 + param_1;
      } while (uVar2 < *(byte *)(param_1 + 0x61));
    }
    if (iVar4 != 3) {
      uVar2 = 0;
      if (*(byte *)(param_1 + 0x6e) != 0) {
        do {
          iVar1 = uVar2 + param_1;
          uVar2 = uVar2 + 1 & 0xff;
          bVar3 = *(byte *)(iVar1 + 0x62) & 0x7f;
          if (((bVar3 != 2) && (bVar3 != 4)) && ((bVar3 != 0xb && (bVar3 != 0x16)))) {
            iVar4 = 3;
            break;
          }
        } while (uVar2 < *(byte *)(param_1 + 0x6e));
      }
    }
  }
  else {
    iVar4 = 2;
  }
  iVar1 = iVar4;
  if ((*(char *)(param_1 + 0x6f) != '\0') && (iVar1 = 5, iVar4 != 2)) {
    iVar1 = 6;
  }
  return iVar1;
}

