/* 
 * Function: httpd_send_big_file 
 * Address: 0x40e9d0 
 * Callers: 0x40ee58(FUN_0040ee58), 0x410534(httpd_send_auth_pic_file), 0x410780(httpd_send_usb_file) 
 * Callees: 0x40c6dc(httpd_find_type2), 0x40cef8(httpd_send_data_alloc), 0x40d1f0(httpd_send_data_file), 0x40e7fc(GetDateString), 0x413e2c(httpd_conn_send_finish) 
 */

undefined4 httpd_send_big_file(int param_1,undefined4 param_2,uint param_3)

{
  int iVar1;
  int iVar2;
  int iVar3;
  undefined **ppuVar4;
  undefined4 uVar5;
  char *pcVar6;
  uint uVar7;
  char *__s1;
  uint uVar8;
  int iVar9;
  char *__s;
  uint uVar10;
  uint uVar11;
  char acStack_8a8 [4];
  char acStack_8a4 [4];
  char acStack_8a0 [4];
  char acStack_89c [4];
  char acStack_898 [4];
  char acStack_894 [4];
  char acStack_890 [2024];
  undefined1 auStack_a8 [128];
  
  __s1 = *(char **)(param_1 + 0x1928c);
  *(uint *)(param_1 + 0x14) = *(uint *)(param_1 + 0x14) & 0xfffffffe;
  if (((__s1 != (char *)0x0) && ((*(uint *)(param_1 + 0x10) >> 0x11 & 1) != 0)) &&
     (iVar1 = strncmp(__s1,"bytes=",6), iVar1 == 0)) {
    __s = __s1 + 6;
    pcVar6 = strchr(__s,0x2d);
    if ((__s != (char *)0x0) && (pcVar6 != (char *)0x0)) {
      *pcVar6 = '\0';
      if (__s1[6] == '\0') {
        iVar1 = J_atoi(pcVar6 + 1);
        uVar10 = param_3 - iVar1;
        uVar8 = param_3 - 1;
      }
      else {
        uVar10 = J_atoi(__s);
        uVar11 = J_atoi(pcVar6 + 1);
        uVar8 = param_3 - 1;
        if (uVar11 != 0) {
          uVar8 = uVar11;
        }
      }
      if ((uVar10 < param_3) && (uVar10 <= uVar8)) {
        uVar11 = (uVar8 - uVar10) + 1;
        uVar7 = snprintf(acStack_8a8,0x800,
                         "HTTP/1.1 206 Partial Content\r\nContent-Length: %u\r\nContent-Range: bytes %u-%u/%u\r\n"
                         ,uVar11,uVar10,uVar8,param_3);
        uVar8 = 0x7ff;
        if (uVar7 < 0x800) {
          uVar8 = uVar7;
        }
        goto LAB_0040eaac;
      }
    }
  }
  iVar1 = sprintf(acStack_8a8,httpd_oktok);
  iVar2 = sprintf(acStack_8a8 + iVar1,httpd_Accept_Ranges);
  iVar3 = sprintf(acStack_8a8 + iVar1 + iVar2,httpd_lengthtok,param_3);
  uVar8 = iVar1 + iVar2 + iVar3;
  uVar11 = param_3;
  uVar10 = 0;
LAB_0040eaac:
  iVar1 = sprintf(acStack_8a8 + uVar8,httpd_servertok);
  if ((*(uint *)(param_1 + 0x14) & 1) == 0) {
    ppuVar4 = &httpd_ctclose;
  }
  else {
    ppuVar4 = &httpd_ctalive;
  }
  iVar3 = sprintf(acStack_8a8 + uVar8 + iVar1,*ppuVar4);
  uVar7 = *(uint *)(param_1 + 0x14);
  iVar9 = uVar8 + iVar1 + iVar3;
  iVar2 = iVar9;
  if ((uVar7 >> 0xd & 1) != 0) {
    iVar2 = iVar9 + 0x18;
    builtin_strncpy(acStack_8a8 + uVar8 + iVar1 + iVar3,"Cont",4);
    builtin_strncpy(acStack_8a4 + uVar8 + iVar1 + iVar3,"ent-",4);
    builtin_strncpy(acStack_8a0 + uVar8 + iVar1 + iVar3,"Enco",4);
    builtin_strncpy(acStack_89c + uVar8 + iVar1 + iVar3,"ding",4);
    builtin_strncpy(acStack_898 + uVar8 + iVar1 + iVar3,": gz",4);
    builtin_strncpy(acStack_894 + uVar8 + iVar1 + iVar3,"ip\r\n",4);
    acStack_890[iVar9] = '\0';
  }
  if ((uVar7 >> 0xe & 1) != 0) {
    iVar1 = sprintf(acStack_8a8 + iVar2,"Content-disposition: attachment; filename=%s\r\n",
                    *(undefined4 *)(param_1 + 0x1c));
    iVar2 = iVar2 + iVar1;
  }
  uVar5 = GetDateString(auStack_a8,0);
  iVar1 = sprintf(acStack_8a8 + iVar2,"Date: %s\r\n",uVar5);
  uVar5 = httpd_find_type2(param_2);
  iVar3 = sprintf(acStack_8a8 + iVar2 + iVar1,"Content-Type: %s\r\n\r\n",uVar5);
  iVar1 = httpd_send_data_alloc(param_1,acStack_8a8,iVar2 + iVar1 + iVar3);
  uVar5 = 0xffffffff;
  if (iVar1 == 0) {
    iVar1 = httpd_send_data_file(param_1,param_2,uVar11,uVar10);
    uVar5 = 0xffffffff;
    if (iVar1 == 0) {
      if (*(int *)(param_1 + 0x1922c) == 0) {
        httpd_conn_send_finish(param_1);
      }
      uVar5 = 0;
    }
  }
  return uVar5;
}

