/* 
 * Function: httpd_send_html_file 
 * Address: 0x411afc 
 * Callers: 0x425e9c(org_html) 
 * Callees: 0x40cef8(httpd_send_data_alloc), 0x40d11c(httpd_send_data_const), 0x413624(httpd_conn_close), 0x413e2c(httpd_conn_send_finish) 
 */

undefined4 httpd_send_html_file(int param_1,undefined4 param_2,void *param_3,size_t param_4)

{
  undefined *__format;
  int iVar1;
  int iVar2;
  int iVar3;
  undefined **ppuVar4;
  int iVar5;
  uint uVar6;
  int iVar7;
  int iVar8;
  char acStack_598 [4];
  char acStack_594 [4];
  char acStack_590 [4];
  char acStack_58c [4];
  char acStack_588 [4];
  char acStack_584 [4];
  char acStack_580 [1376];
  
  __format = httpd_oktok;
  *(uint *)(param_1 + 0x14) = *(uint *)(param_1 + 0x14) & 0xfffffffe;
  iVar1 = sprintf(acStack_598,__format);
  iVar2 = sprintf(acStack_598 + iVar1,httpd_servertok);
  iVar1 = iVar1 + iVar2;
  iVar2 = sprintf(acStack_598 + iVar1,httpd_Accept_Ranges);
  iVar3 = sprintf(acStack_598 + iVar1 + iVar2,httpd_lengthtok,param_4);
  iVar7 = iVar1 + iVar2 + iVar3;
  if ((*(uint *)(param_1 + 0x14) & 1) == 0) {
    ppuVar4 = &httpd_ctclose;
  }
  else {
    ppuVar4 = &httpd_ctalive;
  }
  iVar5 = sprintf(acStack_598 + iVar7,*ppuVar4);
  uVar6 = *(uint *)(param_1 + 0x14);
  iVar7 = iVar7 + iVar5;
  iVar8 = iVar7;
  if ((uVar6 >> 0xd & 1) != 0) {
    iVar8 = iVar7 + 0x18;
    builtin_strncpy(acStack_598 + iVar1 + iVar2 + iVar3 + iVar5,"Cont",4);
    builtin_strncpy(acStack_594 + iVar1 + iVar2 + iVar3 + iVar5,"ent-",4);
    builtin_strncpy(acStack_590 + iVar1 + iVar2 + iVar3 + iVar5,"Enco",4);
    builtin_strncpy(acStack_58c + iVar1 + iVar2 + iVar3 + iVar5,"ding",4);
    builtin_strncpy(acStack_588 + iVar1 + iVar2 + iVar3 + iVar5,": gz",4);
    builtin_strncpy(acStack_584 + iVar1 + iVar2 + iVar3 + iVar5,"ip\r\n",4);
    acStack_580[iVar7] = '\0';
  }
  if ((uVar6 >> 0xe & 1) != 0) {
    iVar1 = sprintf(acStack_598 + iVar8,"Content-disposition: attachment; filename=%s\r\n",
                    *(undefined4 *)(param_1 + 0x1c));
    iVar8 = iVar8 + iVar1;
  }
  iVar1 = sprintf(acStack_598 + iVar8,"Content-Type: %s\r\n\r\n",param_2);
  iVar8 = iVar8 + iVar1;
  iVar1 = param_4 + iVar8;
  if (iVar1 < 0x578) {
    memcpy(acStack_598 + iVar8,param_3,param_4);
    iVar8 = iVar1;
  }
  iVar2 = httpd_send_data_alloc(param_1,acStack_598,iVar8);
  if (iVar2 != 0) {
    return 0xffffffff;
  }
  if (iVar1 >= 0x578) {
    if (*(int *)(param_1 + 0x1922c) != 0) {
      httpd_conn_close(param_1);
      return 0xffffffff;
    }
    iVar1 = httpd_send_data_const(param_1,param_3,param_4);
    if (iVar1 != 0) {
      return 0xffffffff;
    }
  }
  if (*(int *)(param_1 + 0x1922c) == 0) {
    httpd_conn_send_finish(param_1);
  }
  return 0;
}

