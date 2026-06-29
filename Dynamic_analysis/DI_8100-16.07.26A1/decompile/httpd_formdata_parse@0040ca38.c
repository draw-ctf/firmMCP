/* 
 * Function: httpd_formdata_parse 
 * Address: 0x40ca38 
 * Callers: 0x40e1c8(httpd_dowith_post), 0x410e48(httpd_dowith_get), 0x4110e4(httpd_do_recv) 
 * Callees:  
 */

void httpd_formdata_parse(int param_1,char *param_2,int param_3)

{
  undefined4 *puVar1;
  int *piVar2;
  char cVar3;
  int iVar4;
  int iVar5;
  
  iVar4 = 0;
  if ((param_3 == 0) || ((*(uint *)(param_1 + 0x10) >> 0x13 & 1) != 0)) {
    iVar5 = 0;
    if (*(int *)(param_1 + 0x20) != 0) {
      piVar2 = (int *)(param_1 + 0x20);
      do {
        piVar2 = piVar2 + 1;
        iVar4 = iVar4 + 1;
        iVar5 = iVar4 * 4;
        if (*piVar2 == 0) break;
      } while (iVar4 < 0x7f);
    }
    *(char **)(iVar5 + param_1 + 0x20) = param_2;
    if (param_2 != (char *)0x0) {
      cVar3 = *param_2;
      if ((cVar3 != '\0') && (iVar4 < 0x7f)) {
        puVar1 = (undefined4 *)(iVar4 * 4 + param_1 + 0x20);
        do {
          if (cVar3 == '&') {
            *param_2 = '\0';
            puVar1 = puVar1 + 1;
            iVar4 = iVar4 + 1;
            *puVar1 = param_2 + 1;
          }
          param_2 = param_2 + 1;
        } while (((param_2 != (char *)0x0) && (cVar3 = *param_2, cVar3 != '\0')) && (iVar4 < 0x7f));
      }
    }
    *(undefined4 *)((iVar4 + 1) * 4 + param_1 + 0x20) = 0;
  }
  return;
}

