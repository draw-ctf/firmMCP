/* 
 * Function: sq_data 
 * Address: 0x450718 
 * Callers:  
 * Callees: 0x40f5f4(httpd_cgi_ret), 0x45005c(sq_file_get_fun) 
 */

void sq_data(undefined4 param_1)

{
  int iVar1;
  int iVar2;
  undefined4 uVar3;
  char *pcVar4;
  int iVar5;
  char *pcVar6;
  int iVar7;
  undefined4 local_ca8;
  undefined2 local_ca4;
  char local_ca2 [4];
  undefined4 auStack_c9e [2];
  char acStack_c96 [2];
  undefined4 uStack_c94;
  char acStack_c8d [2021];
  undefined1 auStack_4a8 [1024];
  undefined1 auStack_a8 [128];
  
  memset(auStack_4a8,0,0x400);
  iVar7 = 0;
  local_ca8 = 0x7173227b;
  local_ca2[0] = '\0';
  local_ca4 = 0x3a22;
  iVar1 = sq_file_get_fun(local_ca2);
  iVar2 = sprintf((char *)((int)&local_ca8 + iVar1 + 6),",\"errinfo\":\"%s\"",auStack_4a8);
  iVar2 = iVar1 + 6 + iVar2;
  uVar3 = flash_get_sec_status();
  iVar1 = sprintf((char *)((int)&local_ca8 + iVar2),",\"hardid_info\":\"%d\"",uVar3);
  iVar2 = iVar2 + iVar1;
  *(undefined4 *)((int)&local_ca8 + iVar2) = 0x6468222c;
  *(undefined4 *)((int)auStack_c9e + iVar2 + -6) = 0x666e695f;
  *(undefined4 *)((int)auStack_c9e + iVar2 + -2) = 0x223a226f;
  acStack_c96[iVar2 + -6] = '1';
  acStack_c96[iVar2 + -5] = '\"';
  acStack_c96[iVar2 + -4] = '\0';
  iVar1 = sprintf((char *)((int)&local_ca8 + iVar2 + 0xe),",\"version\":\"%s\"","DI-8100-");
  iVar1 = iVar2 + 0xe + iVar1;
  *(undefined4 *)((int)&local_ca8 + iVar1) = 0x6666222c;
  *(undefined4 *)(&stack0xfffff370 + iVar1 + -0x14) = 0x7b3a22;
  uVar3 = nvram_get("mac_deflan");
  iVar2 = sprintf((char *)((int)&local_ca8 + iVar1 + 7),"\"def_mac\":\"%s\"",uVar3);
  iVar2 = iVar1 + 7 + iVar2;
  iVar1 = sq_file_get_max_wan();
  if (0 < iVar1) {
    do {
      uVar3 = jhl_nvget("mac_defwan",iVar7);
      iVar7 = iVar7 + 1;
      pcVar4 = (char *)nvram_get(uVar3);
      pcVar6 = "";
      if (pcVar4 != (char *)0x0) {
        pcVar6 = pcVar4;
      }
      iVar5 = sprintf((char *)((int)&local_ca8 + iVar2),",\"wan%d\":\"%s\"",iVar7,pcVar6);
      iVar2 = iVar2 + iVar5;
    } while (iVar7 < iVar1);
  }
  sq_file_get_id(auStack_a8,0x80);
  iVar1 = sprintf((char *)((int)&local_ca8 + iVar2),",\"pz\":\"%s\"",auStack_a8);
  iVar2 = iVar2 + iVar1;
  *(undefined1 *)((int)&local_ca8 + iVar2) = 0x7d;
  *(undefined1 *)((int)&local_ca8 + iVar2 + 2) = 0;
  *(undefined1 *)((int)&local_ca8 + iVar2 + 1) = 0x7d;
  httpd_cgi_ret(param_1,&local_ca8,iVar2 + 2,4);
  return;
}

