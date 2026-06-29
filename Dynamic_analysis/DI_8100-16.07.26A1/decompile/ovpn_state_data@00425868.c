/* 
 * Function: ovpn_state_data 
 * Address: 0x425868 
 * Callers:  
 * Callees: 0x40f5f4(httpd_cgi_ret), 0x413330(mem_malloc), 0x424a28(do_file) 
 */

void ovpn_state_data(undefined4 param_1)

{
  char *pcVar1;
  int iVar2;
  char *__s;
  int iVar3;
  undefined4 uVar4;
  undefined4 uVar5;
  undefined4 uVar6;
  undefined4 uVar7;
  undefined4 *puVar8;
  undefined4 *puVar9;
  undefined4 local_d8 [3];
  undefined2 local_cc;
  undefined1 uStack_ca;
  undefined2 auStack_c8 [92];
  
  pcVar1 = (char *)nvram_get("ovpn_mode");
  if (pcVar1 == (char *)0x0) {
    pcVar1 = "";
  }
  iVar2 = strcmp(pcVar1,"server");
  if (iVar2 != 0) {
    iVar2 = strcmp(pcVar1,"client");
    if (iVar2 != 0) {
      local_d8[0] = 0x6f6d227b;
      local_d8[1] = 0x3a226564;
      local_cc = 0x7d22;
      uStack_ca = 0;
      local_d8[2] = 0x746f6e22;
      uVar4 = 0xe;
      goto LAB_00425a04;
    }
  }
  killall(&DAT_00580994,0x11);
  __s = (char *)mem_malloc(0x2800);
  if (__s != (char *)0x0) {
    iVar2 = sprintf(__s,"{\"mode\":\"%s\",\"lr\":{",pcVar1);
    iVar3 = do_file("/etc/openvpn/status.log",__s + iVar2,0x2800 - iVar2);
    if (iVar3 < 1) {
      iVar3 = 0;
    }
    pcVar1 = __s + iVar2 + iVar3;
    *pcVar1 = '}';
    pcVar1[1] = '}';
    pcVar1[2] = '\0';
    httpd_cgi_ret(param_1,__s,iVar2 + iVar3 + 2,8);
    return;
  }
  puVar9 = local_d8;
  puVar8 = &DAT_005809dc;
  do {
    uVar4 = *puVar8;
    uVar5 = puVar8[1];
    uVar6 = puVar8[2];
    uVar7 = puVar8[3];
    puVar8 = puVar8 + 4;
    *puVar9 = uVar4;
    puVar9[1] = uVar5;
    puVar9[2] = uVar6;
    puVar9[3] = uVar7;
    puVar9 = puVar9 + 4;
  } while (puVar8 != (undefined4 *)&DAT_005809fc);
  *(undefined2 *)puVar9 = 0x7d;
  uVar4 = 0x21;
LAB_00425a04:
  httpd_cgi_ret(param_1,local_d8,uVar4,4);
  return;
}

