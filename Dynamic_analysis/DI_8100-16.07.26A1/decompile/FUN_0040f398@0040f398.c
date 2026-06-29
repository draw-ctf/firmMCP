/* 
 * Function: FUN_0040f398 
 * Address: 0x40f398 
 * Callers:  
 * Callees: 0x40cef8(httpd_send_data_alloc), 0x413e2c(httpd_conn_send_finish) 
 */

void FUN_0040f398(int param_1,undefined4 param_2,undefined4 param_3)

{
  char cVar1;
  char cVar2;
  char cVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  undefined **ppuVar7;
  undefined4 uVar8;
  undefined4 uVar9;
  char *pcVar10;
  char *pcVar11;
  char *pcVar12;
  char *pcVar13;
  char acStack_1018 [43];
  char acStack_fed [42];
  char acStack_fc3 [4011];
  
  iVar4 = sprintf(acStack_1018,httpd_oktok);
  iVar5 = sprintf(acStack_1018 + iVar4,httpd_servertok);
  iVar6 = sprintf(acStack_1018 + iVar4 + iVar5,httpd_jhlerr,param_2,param_3);
  iVar6 = iVar4 + iVar5 + iVar6;
  if ((*(uint *)(param_1 + 0x14) & 1) == 0) {
    ppuVar7 = &httpd_ctclose;
  }
  else {
    ppuVar7 = &httpd_ctalive;
  }
  iVar4 = sprintf(acStack_1018 + iVar6,*ppuVar7);
  iVar6 = iVar6 + iVar4;
  pcVar11 = acStack_1018 + iVar6;
  pcVar13 = "Pragma: no-cache\r\nCache-Control: no-cache\r\n";
  do {
    pcVar12 = pcVar13;
    pcVar10 = pcVar11;
    uVar8 = *(undefined4 *)(pcVar12 + 4);
    uVar9 = *(undefined4 *)(pcVar12 + 8);
    *(undefined4 *)pcVar10 = *(undefined4 *)pcVar12;
    *(undefined4 *)(pcVar10 + 4) = uVar8;
    uVar8 = *(undefined4 *)(pcVar12 + 0xc);
    *(undefined4 *)(pcVar10 + 8) = uVar9;
    *(undefined4 *)(pcVar10 + 0xc) = uVar8;
    pcVar11 = pcVar10 + 0x10;
    pcVar13 = pcVar12 + 0x10;
  } while (pcVar12 + 0x10 != " no-cache\r\n");
  uVar8 = *(undefined4 *)(pcVar12 + 0x14);
  uVar9 = *(undefined4 *)(pcVar12 + 0x18);
  pcVar11[0] = ' ';
  pcVar11[1] = 'n';
  pcVar11[2] = 'o';
  pcVar11[3] = '-';
  *(undefined4 *)(pcVar10 + 0x14) = uVar8;
  *(undefined4 *)(pcVar10 + 0x18) = uVar9;
  pcVar11 = "Content-Type: text/html;charset=gb2312\r\n\r\n";
  pcVar13 = acStack_1018 + iVar6 + 0x2b;
  do {
    pcVar12 = pcVar13;
    pcVar10 = pcVar11;
    uVar8 = *(undefined4 *)(pcVar10 + 4);
    uVar9 = *(undefined4 *)(pcVar10 + 8);
    *(undefined4 *)pcVar12 = *(undefined4 *)pcVar10;
    *(undefined4 *)(pcVar12 + 4) = uVar8;
    uVar8 = *(undefined4 *)(pcVar10 + 0xc);
    *(undefined4 *)(pcVar12 + 8) = uVar9;
    *(undefined4 *)(pcVar12 + 0xc) = uVar8;
    pcVar13 = pcVar12 + 0x10;
    pcVar11 = pcVar10 + 0x10;
  } while (pcVar10 + 0x10 != "gb2312\r\n\r\n");
  uVar8 = *(undefined4 *)(pcVar10 + 0x14);
  pcVar13[0] = 'g';
  pcVar13[1] = 'b';
  pcVar13[2] = '2';
  pcVar13[3] = '3';
  cVar1 = pcVar10[0x1a];
  cVar2 = pcVar10[0x18];
  cVar3 = pcVar10[0x19];
  *(undefined4 *)(pcVar12 + 0x14) = uVar8;
  pcVar12[0x1a] = cVar1;
  pcVar12[0x18] = cVar2;
  pcVar12[0x19] = cVar3;
  iVar4 = sprintf(acStack_1018 + iVar6 + 0x55,PTR_s_<head><title>Information<_title>_005d10fc,
                  param_3);
  iVar4 = httpd_send_data_alloc(param_1,acStack_1018,iVar6 + 0x55 + iVar4);
  if ((iVar4 == 0) && (*(int *)(param_1 + 0x1922c) == 0)) {
    httpd_conn_send_finish(param_1);
    return;
  }
  return;
}

