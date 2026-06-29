/* 
 * Function: dns_member_get_file 
 * Address: 0x47026c 
 * Callers: 0x4704bc(dns_member_txt) 
 * Callees:  
 */

int dns_member_get_file(char *param_1,size_t param_2)

{
  undefined4 uVar1;
  int iVar2;
  char *pcVar3;
  int iVar4;
  undefined4 uVar5;
  char *pcVar6;
  undefined4 *puVar7;
  char *__s;
  char acStack_19048 [102400];
  undefined4 local_48;
  undefined4 local_44;
  undefined4 local_40;
  int local_30;
  
  memset(param_1,0,param_2);
  uVar1 = jhl_nv_get_def("dns_group");
  iVar2 = sprintf(param_1,"#name|gid|act|type<\r\ngids:%s\r\n",uVar1);
  pcVar6 = param_1 + iVar2;
  puVar7 = &DAT_00589428;
  do {
    uVar1 = puVar7[1];
    uVar5 = puVar7[2];
    *(undefined4 *)pcVar6 = *puVar7;
    *(undefined4 *)(pcVar6 + 4) = uVar1;
    uVar1 = puVar7[3];
    *(undefined4 *)(pcVar6 + 8) = uVar5;
    puVar7 = puVar7 + 4;
    *(undefined4 *)(pcVar6 + 0xc) = uVar1;
    pcVar6 = pcVar6 + 0x10;
  } while (puVar7 != (undefined4 *)&DAT_00589458);
  *pcVar6 = '\0';
  jhl_parm_get("dns_member",acStack_19048,0x19000);
  iVar2 = iVar2 + 0x30;
  pcVar6 = param_1 + iVar2;
  if (acStack_19048[0] == '\0') {
    return iVar2;
  }
  local_30 = param_2 - 0x32;
  __s = acStack_19048;
  while( true ) {
    pcVar3 = strchr(__s,0x3c);
    if (pcVar3 != (char *)0x0) {
      *pcVar3 = '\0';
      pcVar3 = pcVar3 + 1;
    }
    iVar4 = split_string(__s,0x7c,&local_48,3);
    if (2 < iVar4) {
      iVar4 = sprintf(pcVar6,"{n:%s,u:%s,g:%s}\r\n",local_44,local_40,local_48);
      iVar2 = iVar2 + iVar4;
      pcVar6 = param_1 + iVar2;
      if (local_30 < iVar2) {
        return iVar2;
      }
    }
    if (pcVar3 == (char *)0x0) break;
    __s = pcVar3;
    if (*pcVar3 == '\0') {
      return iVar2;
    }
  }
  return iVar2;
}

