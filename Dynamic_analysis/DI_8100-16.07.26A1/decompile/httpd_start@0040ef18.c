/* 
 * Function: httpd_start 
 * Address: 0x40ef18 
 * Callers: 0x410c48(httpd_send_file) 
 * Callees: 0x40cef8(httpd_send_data_alloc), 0x40e2e4(httpd_send_continue), 0x40e7fc(GetDateString) 
 */

undefined4 httpd_start(int param_1,int param_2)

{
  char *pcVar1;
  int iVar2;
  int iVar3;
  uint uVar4;
  undefined **ppuVar5;
  undefined4 uVar6;
  undefined4 uVar7;
  char *pcVar8;
  char *pcVar9;
  char *pcVar10;
  int iVar11;
  int iVar12;
  int iVar13;
  undefined1 auStack_4a0 [128];
  char acStack_420 [8];
  char acStack_418 [4];
  char acStack_414 [4];
  char acStack_410 [4];
  char acStack_40c [4];
  char acStack_408 [1000];
  
  if ((*(uint *)(param_1 + 0x10) >> 1 & 1) != 0) {
    *(uint *)(param_1 + 0x14) = *(uint *)(param_1 + 0x14) | 1;
  }
  iVar2 = sprintf(acStack_420,httpd_oktok);
  iVar3 = sprintf(acStack_420 + iVar2,httpd_servertok);
  iVar11 = *(int *)(param_1 + 0x19230);
  iVar12 = iVar2 + iVar3;
  iVar13 = iVar12;
  if (*(int *)(iVar11 + 0x10) == 2) {
    builtin_strncpy(acStack_420 + iVar2 + iVar3,"Content-",8);
    builtin_strncpy(acStack_418 + iVar2 + iVar3,"Enco",4);
    builtin_strncpy(acStack_414 + iVar2 + iVar3,"ding",4);
    builtin_strncpy(acStack_410 + iVar2 + iVar3,": gz",4);
    builtin_strncpy(acStack_40c + iVar2 + iVar3,"ip\r\n",4);
    iVar13 = iVar12 + 0x18;
    acStack_408[iVar12] = '\0';
  }
  if ((*(int *)(iVar11 + 0x10) == 1) || (*(char *)(param_1 + 0x1b) == '\x03')) {
    *(uint *)(param_1 + 0x14) = *(uint *)(param_1 + 0x14) & 0xfffffffe;
    pcVar9 = acStack_420 + iVar13;
    pcVar1 = "Pragma: no-cache\r\nCache-Control: no-cache\r\n";
    do {
      pcVar10 = pcVar1;
      pcVar8 = pcVar9;
      uVar6 = *(undefined4 *)(pcVar10 + 4);
      uVar7 = *(undefined4 *)(pcVar10 + 8);
      *(undefined4 *)pcVar8 = *(undefined4 *)pcVar10;
      *(undefined4 *)(pcVar8 + 4) = uVar6;
      uVar6 = *(undefined4 *)(pcVar10 + 0xc);
      *(undefined4 *)(pcVar8 + 8) = uVar7;
      *(undefined4 *)(pcVar8 + 0xc) = uVar6;
      pcVar9 = pcVar8 + 0x10;
      pcVar1 = pcVar10 + 0x10;
    } while (pcVar10 + 0x10 != " no-cache\r\n");
    uVar6 = *(undefined4 *)(pcVar10 + 0x14);
    uVar7 = *(undefined4 *)(pcVar10 + 0x18);
    pcVar9[0] = ' ';
    pcVar9[1] = 'n';
    pcVar9[2] = 'o';
    pcVar9[3] = '-';
    *(undefined4 *)(pcVar8 + 0x14) = uVar6;
    *(undefined4 *)(pcVar8 + 0x18) = uVar7;
    *(undefined4 *)(param_1 + 0x14) = 0;
    uVar4 = *(uint *)(param_1 + 0x14);
    iVar13 = iVar13 + 0x2b;
    iVar2 = 0;
  }
  else {
    iVar2 = *(int *)(iVar11 + 0x14);
    iVar3 = sprintf(acStack_420 + iVar13,"Last-modified: %s\r\n",*(undefined4 *)(iVar11 + 0x1c));
    iVar13 = iVar13 + iVar3;
    uVar4 = *(uint *)(param_1 + 0x14);
  }
  if ((uVar4 & 1) == 0) {
    ppuVar5 = &httpd_ctclose;
  }
  else {
    ppuVar5 = &httpd_ctalive;
  }
  iVar3 = sprintf(acStack_420 + iVar13,*ppuVar5);
  iVar13 = iVar13 + iVar3;
  if (param_2 != 0) {
    iVar3 = sprintf(acStack_420 + iVar13,httpd_typetok,param_2);
    iVar13 = iVar13 + iVar3;
  }
  if (iVar2 != 0) {
    iVar2 = sprintf(acStack_420 + iVar13,httpd_lengthtok,iVar2);
    iVar13 = iVar13 + iVar2;
  }
  uVar6 = GetDateString(auStack_4a0,0);
  iVar2 = sprintf(acStack_420 + iVar13,"Date: %s\r\n",uVar6);
  iVar13 = iVar13 + iVar2;
  acStack_420[iVar13] = '\r';
  acStack_420[iVar13 + 2] = '\0';
  acStack_420[iVar13 + 1] = '\n';
  iVar13 = httpd_send_data_alloc(param_1,acStack_420,iVar13 + 2);
  uVar6 = 0xffffffff;
  if ((iVar13 == 0) && (uVar6 = 0, *(int *)(param_1 + 0x1922c) == 0)) {
    uVar6 = httpd_send_continue(param_1);
    return uVar6;
  }
  return uVar6;
}

