/* 
 * Function: httpd_send_mime_file 
 * Address: 0x4117d8 
 * Callers: 0x421804(FUN_00421804), 0x425b40(FUN_00425b40), 0x42609c(read_file_asp), 0x426964(tgfile_htm), 0x43749c(spqos_txt), 0x43eea8(arpsts_txt), 0x4421c4(wayosparm_cfg), 0x447514(users_txt), 0x44d74c(msp_info_htm), 0x452918(thd_member_txt), 0x45aadc(FUN_0045aadc), 0x45fc0c(FUN_0045fc0c), 0x4629dc(mrprot_txt), 0x4704bc(dns_member_txt), 0x481140(url_member_txt) 
 * Callees: 0x40cef8(httpd_send_data_alloc), 0x40d004(httpd_send_data_not_alloc), 0x4135d0(mem_free), 0x413624(httpd_conn_close), 0x413e2c(httpd_conn_send_finish) 
 */

undefined4 httpd_send_mime_file(int param_1,undefined4 param_2,void *param_3,size_t param_4)

{
  bool bVar1;
  undefined *__format;
  int iVar2;
  int iVar3;
  int iVar4;
  undefined **ppuVar5;
  int iVar6;
  uint uVar7;
  int iVar8;
  int iVar9;
  void *pvVar10;
  char acStack_598 [4];
  char acStack_594 [4];
  char acStack_590 [4];
  char acStack_58c [4];
  char acStack_588 [4];
  char acStack_584 [4];
  char acStack_580 [1376];
  
  __format = httpd_oktok;
  *(uint *)(param_1 + 0x14) = *(uint *)(param_1 + 0x14) & 0xfffffffe;
  iVar2 = sprintf(acStack_598,__format);
  bVar1 = false;
  iVar3 = sprintf(acStack_598 + iVar2,httpd_servertok);
  iVar2 = iVar2 + iVar3;
  iVar3 = sprintf(acStack_598 + iVar2,httpd_Accept_Ranges);
  iVar4 = sprintf(acStack_598 + iVar2 + iVar3,httpd_lengthtok,param_4);
  iVar8 = iVar2 + iVar3 + iVar4;
  if ((*(uint *)(param_1 + 0x14) & 1) == 0) {
    ppuVar5 = &httpd_ctclose;
  }
  else {
    ppuVar5 = &httpd_ctalive;
  }
  iVar6 = sprintf(acStack_598 + iVar8,*ppuVar5);
  uVar7 = *(uint *)(param_1 + 0x14);
  iVar8 = iVar8 + iVar6;
  iVar9 = iVar8;
  if ((uVar7 >> 0xd & 1) != 0) {
    iVar9 = iVar8 + 0x18;
    builtin_strncpy(acStack_598 + iVar2 + iVar3 + iVar4 + iVar6,"Cont",4);
    builtin_strncpy(acStack_594 + iVar2 + iVar3 + iVar4 + iVar6,"ent-",4);
    builtin_strncpy(acStack_590 + iVar2 + iVar3 + iVar4 + iVar6,"Enco",4);
    builtin_strncpy(acStack_58c + iVar2 + iVar3 + iVar4 + iVar6,"ding",4);
    builtin_strncpy(acStack_588 + iVar2 + iVar3 + iVar4 + iVar6,": gz",4);
    builtin_strncpy(acStack_584 + iVar2 + iVar3 + iVar4 + iVar6,"ip\r\n",4);
    acStack_580[iVar8] = '\0';
  }
  if ((uVar7 >> 0xe & 1) != 0) {
    iVar2 = sprintf(acStack_598 + iVar9,"Content-disposition: attachment; filename=%s\r\n",
                    *(undefined4 *)(param_1 + 0x1c));
    iVar9 = iVar9 + iVar2;
  }
  iVar2 = sprintf(acStack_598 + iVar9,"Content-Type: %s\r\n\r\n",param_2);
  iVar9 = iVar9 + iVar2;
  iVar2 = param_4 + iVar9;
  pvVar10 = param_3;
  if (iVar2 < 0x578) {
    memcpy(acStack_598 + iVar9,param_3,param_4);
    if (param_3 != (void *)0x0) {
      pvVar10 = (void *)0x0;
      mem_free(param_3);
    }
  }
  else {
    bVar1 = true;
    iVar2 = iVar9;
  }
  iVar2 = httpd_send_data_alloc(param_1,acStack_598,iVar2);
  if (iVar2 != 0) {
    if (pvVar10 != (void *)0x0) {
      mem_free(pvVar10);
    }
    return 0xffffffff;
  }
  if (bVar1) {
    if (*(int *)(param_1 + 0x1922c) != 0) {
      if (pvVar10 != (void *)0x0) {
        mem_free(pvVar10);
      }
      httpd_conn_close(param_1);
      return 0xffffffff;
    }
    iVar2 = httpd_send_data_not_alloc(param_1,pvVar10,param_4);
    if (iVar2 != 0) {
      return 0xffffffff;
    }
    if (*(int *)(param_1 + 0x1922c) != 0) {
      return 0;
    }
  }
  else {
    if (pvVar10 != (void *)0x0) {
      mem_free(pvVar10);
    }
    if (*(int *)(param_1 + 0x1922c) != 0) {
      return 0;
    }
  }
  httpd_conn_send_finish(param_1);
  return 0;
}

