/* 
 * Function: httpd_send_info 
 * Address: 0x40dd80 
 * Callers: 0x40dfd4(httpd_check_user), 0x40e1c8(httpd_dowith_post), 0x40f5f4(httpd_cgi_ret), 0x410c48(httpd_send_file), 0x426964(tgfile_htm) 
 * Callees: 0x40cef8(httpd_send_data_alloc), 0x413e2c(httpd_conn_send_finish) 
 */

void httpd_send_info(int param_1,char *param_2,int param_3)

{
  char cVar1;
  char cVar2;
  char cVar3;
  char *pcVar4;
  int iVar5;
  int iVar6;
  undefined **ppuVar7;
  int iVar8;
  undefined4 uVar9;
  undefined4 uVar10;
  char *pcVar11;
  char *pcVar12;
  char *pcVar13;
  char acStack_1018 [43];
  char acStack_fed [42];
  char acStack_fc3 [4011];
  
  iVar5 = sprintf(acStack_1018,httpd_oktok);
  iVar6 = sprintf(acStack_1018 + iVar5,httpd_servertok);
  if ((*(uint *)(param_1 + 0x14) & 1) == 0) {
    ppuVar7 = &httpd_ctclose;
  }
  else {
    ppuVar7 = &httpd_ctalive;
  }
  iVar8 = sprintf(acStack_1018 + iVar5 + iVar6,*ppuVar7);
  iVar8 = iVar5 + iVar6 + iVar8;
  pcVar12 = acStack_1018 + iVar8;
  pcVar4 = "Pragma: no-cache\r\nCache-Control: no-cache\r\n";
  do {
    pcVar13 = pcVar4;
    pcVar11 = pcVar12;
    uVar9 = *(undefined4 *)(pcVar13 + 4);
    uVar10 = *(undefined4 *)(pcVar13 + 8);
    *(undefined4 *)pcVar11 = *(undefined4 *)pcVar13;
    *(undefined4 *)(pcVar11 + 4) = uVar9;
    uVar9 = *(undefined4 *)(pcVar13 + 0xc);
    *(undefined4 *)(pcVar11 + 8) = uVar10;
    *(undefined4 *)(pcVar11 + 0xc) = uVar9;
    pcVar12 = pcVar11 + 0x10;
    pcVar4 = pcVar13 + 0x10;
  } while (pcVar13 + 0x10 != " no-cache\r\n");
  uVar9 = *(undefined4 *)(pcVar13 + 0x14);
  uVar10 = *(undefined4 *)(pcVar13 + 0x18);
  pcVar12[0] = ' ';
  pcVar12[1] = 'n';
  pcVar12[2] = 'o';
  pcVar12[3] = '-';
  *(undefined4 *)(pcVar11 + 0x14) = uVar9;
  *(undefined4 *)(pcVar11 + 0x18) = uVar10;
  pcVar12 = acStack_1018 + iVar8 + 0x2b;
  pcVar4 = "Content-Type: text/html;charset=gb2312\r\n\r\n";
  do {
    pcVar13 = pcVar4;
    pcVar11 = pcVar12;
    uVar9 = *(undefined4 *)(pcVar13 + 4);
    uVar10 = *(undefined4 *)(pcVar13 + 8);
    *(undefined4 *)pcVar11 = *(undefined4 *)pcVar13;
    *(undefined4 *)(pcVar11 + 4) = uVar9;
    uVar9 = *(undefined4 *)(pcVar13 + 0xc);
    *(undefined4 *)(pcVar11 + 8) = uVar10;
    *(undefined4 *)(pcVar11 + 0xc) = uVar9;
    pcVar12 = pcVar11 + 0x10;
    pcVar4 = pcVar13 + 0x10;
  } while (pcVar13 + 0x10 != "gb2312\r\n\r\n");
  uVar9 = *(undefined4 *)(pcVar13 + 0x14);
  cVar1 = pcVar13[0x1a];
  cVar2 = pcVar13[0x18];
  cVar3 = pcVar13[0x19];
  pcVar12[0] = 'g';
  pcVar12[1] = 'b';
  pcVar12[2] = '2';
  pcVar12[3] = '3';
  *(undefined4 *)(pcVar11 + 0x14) = uVar9;
  iVar8 = iVar8 + 0x55;
  pcVar11[0x1a] = cVar1;
  pcVar11[0x18] = cVar2;
  pcVar11[0x19] = cVar3;
  if (param_3 == 0) {
    iVar5 = sprintf(acStack_1018 + iVar8,param_2);
  }
  else {
    iVar5 = sprintf(acStack_1018 + iVar8,param_2,param_3);
  }
  iVar5 = httpd_send_data_alloc(param_1,acStack_1018,iVar8 + iVar5);
  if ((iVar5 == 0) && (*(int *)(param_1 + 0x1922c) == 0)) {
    httpd_conn_send_finish(param_1);
    return;
  }
  return;
}

