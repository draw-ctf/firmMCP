/* 
 * Function: dbsrv_data 
 * Address: 0x43ce80 
 * Callers: 0x43d0c4(dbsrv_asp) 
 * Callees: 0x40f5f4(httpd_cgi_ret) 
 */

/* WARNING: Type propagation algorithm not settling */

void dbsrv_data(undefined4 param_1)

{
  bool bVar1;
  undefined4 *puVar2;
  undefined4 uVar3;
  undefined4 uVar4;
  undefined4 uVar5;
  int iVar6;
  char *__src;
  int iVar7;
  int iVar8;
  int iVar9;
  undefined4 *puVar10;
  char cStack_1c61;
  undefined4 uStack_1c60;
  undefined4 uStack_1c5c;
  undefined1 auStack_1c58 [4992];
  char acStack_8d8 [1023];
  undefined1 local_4d9;
  undefined1 auStack_4d8 [4];
  undefined4 local_4d4 [299];
  
  uVar3 = jhl_nv_get_def("logudp_en");
  uVar4 = jhl_nv_get_def("logudp_srv");
  uVar5 = jhl_nv_get_def("logudp_port");
  iVar6 = sprintf((char *)&uStack_1c60,"{en:\'%s\',srv:\'%s\',port:\'%s\',",uVar3,uVar4,uVar5);
  __src = (char *)nvram_get("dbsrv_en");
  if (__src == (char *)0x0) {
    __src = "";
  }
  if (*__src == '\0') {
    __src = " ";
  }
  strncpy(acStack_8d8,__src,0x400);
  local_4d9 = 0;
  *(undefined4 *)((int)&uStack_1c60 + iVar6) = 0x6c727463;
  *(undefined4 *)(auStack_1c58 + iVar6 + -4) = 0x20205b3a;
  auStack_1c58[iVar6] = 0;
  iVar7 = split_string(acStack_8d8,0x3c,auStack_4d8,200);
  iVar6 = iVar6 + 8;
  iVar9 = 1;
  puVar10 = local_4d4;
  puVar2 = &dbsrv_en_all;
  do {
    bVar1 = iVar9 < iVar7;
    uVar3 = 0;
    iVar9 = iVar9 + 1;
    if (((bVar1) && ((char *)*puVar10 != (char *)0x0)) && (*(char *)*puVar10 != '\0')) {
      uVar3 = J_atoi();
    }
    iVar8 = sprintf((char *)((int)&uStack_1c60 + iVar6),"{id:\'%s\',str:\'%s\',val:%d},",puVar2[4],
                    puVar2[5],uVar3);
    puVar10 = puVar10 + 1;
    iVar6 = iVar6 + iVar8;
    puVar2 = puVar2 + 3;
  } while (iVar9 < 4);
  *(undefined1 *)((int)&uStack_1c60 + iVar6 + 1U) = 0;
  *(undefined1 *)((int)&uStack_1c60 + iVar6 + -1) = 0x5d;
  *(undefined1 *)((int)&uStack_1c60 + iVar6) = 0x7d;
  httpd_cgi_ret(param_1,&uStack_1c60,iVar6 + 1,4);
  return;
}

