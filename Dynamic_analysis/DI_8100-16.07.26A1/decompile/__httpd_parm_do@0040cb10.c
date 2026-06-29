/* 
 * Function: __httpd_parm_do 
 * Address: 0x40cb10 
 * Callers: 0x40cca0(httpd_get_parm) 
 * Callees:  
 */

void __httpd_parm_do(char *param_1)

{
  char cVar1;
  char cVar2;
  int iVar3;
  char *pcVar4;
  char *pcVar5;
  char cVar6;
  int iVar7;
  
  cVar1 = *param_1;
  do {
    while( true ) {
      if (cVar1 == '\0') {
        return;
      }
      if (cVar1 == '%') break;
LAB_0040cb24:
      cVar1 = param_1[1];
      param_1 = param_1 + 1;
    }
    cVar1 = param_1[1];
    iVar3 = (int)cVar1;
    if (((9 < iVar3 - 0x30U) && (5 < iVar3 - 0x61U)) && (5 < iVar3 - 0x41U)) goto LAB_0040cb24;
    cVar2 = param_1[2];
    iVar3 = (int)cVar2;
    if (((9 < iVar3 - 0x30U) && (5 < iVar3 - 0x61U)) && (5 < iVar3 - 0x41U)) goto LAB_0040cb24;
    iVar3 = (int)cVar1;
    cVar6 = (char)(iVar3 - 0x30U);
    iVar7 = (int)cVar2;
    if (9 < (iVar3 - 0x30U & 0xff)) {
      if (iVar3 - 0x61U < 6) {
        cVar6 = cVar1 + -0x57;
      }
      else {
        cVar6 = '\0';
        if (iVar3 - 0x41U < 6) {
          cVar6 = cVar1 + -0x37;
        }
      }
    }
    cVar6 = cVar6 * '\x10';
    if (iVar7 - 0x30U < 10) {
      cVar6 = cVar2 + cVar6 + -0x30;
    }
    else if (iVar7 - 0x61U < 6) {
      cVar6 = cVar2 + cVar6 + -0x57;
    }
    else if (iVar7 - 0x41U < 6) {
      cVar6 = cVar2 + cVar6 + -0x37;
    }
    cVar1 = param_1[3];
    pcVar5 = param_1 + 1;
    *param_1 = cVar6;
    param_1 = param_1 + 3;
    pcVar4 = pcVar5;
    while (param_1 = param_1 + 1, cVar1 != '\0') {
      *pcVar4 = cVar1;
      pcVar4 = pcVar4 + 1;
      cVar1 = *param_1;
    }
    *pcVar4 = '\0';
    cVar1 = *pcVar5;
    param_1 = pcVar5;
  } while( true );
}

