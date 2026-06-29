/* 
 * Function: dhcp_list_data 
 * Address: 0x44f73c 
 * Callers:  
 * Callees: 0x40f5f4(httpd_cgi_ret), 0x413330(mem_malloc) 
 */

void dhcp_list_data(undefined4 param_1)

{
  bool bVar1;
  char *pcVar2;
  char *__src;
  int iVar3;
  undefined4 uVar4;
  int iVar5;
  uint uVar6;
  char *__dest;
  int iVar7;
  char acStack_32028 [4];
  undefined4 uStack_32024;
  char acStack_32020 [4];
  char acStack_3201c [8];
  int iStack_32014;
  char acStack_32010 [204776];
  
  pcVar2 = (char *)mem_malloc(0x100000);
  bVar1 = false;
  if (pcVar2 == (char *)0x0) {
    acStack_32028[0] = '{';
    acStack_32028[1] = '\"';
    acStack_32028[2] = 'e';
    acStack_32028[3] = 'r';
    uStack_32024._0_1_ = 'r';
    uStack_32024._1_1_ = '\"';
    uStack_32024._2_1_ = ':';
    uStack_32024._3_1_ = '\"';
    acStack_3201c[0] = 'm';
    acStack_3201c[1] = 'a';
    acStack_3201c[2] = 'l';
    acStack_3201c[3] = 'l';
    acStack_3201c[4] = 'o';
    acStack_3201c[5] = 'c';
    acStack_3201c[6] = ' ';
    acStack_3201c[7] = 'e';
    acStack_32020[0] = 'm';
    acStack_32020[1] = 'e';
    acStack_32020[2] = 'm';
    acStack_32020[3] = '_';
    iStack_32014._0_1_ = 'r';
    iStack_32014._1_1_ = 'r';
    iStack_32014._2_1_ = '\"';
    iStack_32014._3_1_ = '}';
    httpd_cgi_ret(param_1,acStack_32028,0x18,4);
    return;
  }
  memset(acStack_32028,0,0x32000);
  acStack_3201c[0] = '\x04';
  acStack_3201c[1] = '\0';
  acStack_3201c[2] = '\0';
  acStack_3201c[3] = '\0';
  uStack_32024 = 0x32000;
  acStack_32028[0] = '\x05';
  acStack_32028[1] = '\0';
  acStack_32028[2] = '\0';
  acStack_32028[3] = '\0';
  __src = (char *)jhl_nv_get_def("lan_ifname");
  __dest = acStack_32010;
  strncpy(__dest,__src,0x40);
  iVar3 = jianhl_order_opt_fun(acStack_32028,uStack_32024);
  if (iVar3 == 0) {
    iVar7 = 1;
    pcVar2[1] = '\0';
    *pcVar2 = '[';
    iVar3 = 0;
    if (0 < iStack_32014) {
      do {
        iVar3 = iVar3 + 1;
        if (0x100000 - iVar7 < 100) {
          if (bVar1) {
            iVar7 = iVar7 + -1;
          }
          goto LAB_0044f928;
        }
        bVar1 = true;
        uVar4 = get_json_data(__dest);
        uVar6 = *(uint *)(__dest + 0x40);
        iVar5 = sprintf(pcVar2 + iVar7,
                        "{\"n\":\"%s\",\"i\":%u,\"m\":\"%02x:%02x:%02x:%02x:%02x:%02x\",\"t\":%lu},"
                        ,uVar4,uVar6 >> 0x18 | (uVar6 & 0xff0000) >> 8 | (uVar6 & 0xff00) << 8 |
                               uVar6 << 0x18,(uint)(byte)__dest[0x44],(uint)(byte)__dest[0x45],
                        (uint)(byte)__dest[0x46],(uint)(byte)__dest[0x47],(uint)(byte)__dest[0x48],
                        (uint)(byte)__dest[0x49],*(undefined4 *)(__dest + 0x50));
        iVar7 = iVar7 + iVar5;
        __dest = __dest + 0x54;
      } while (iVar3 < iStack_32014);
      iVar7 = iVar7 + -1;
    }
LAB_0044f928:
    iVar3 = iVar7 + 1;
    (pcVar2 + iVar7)[1] = '\0';
    pcVar2[iVar7] = ']';
  }
  else {
    iVar3 = 0x17;
    builtin_strncpy(pcVar2,"{\"err\":\"get_opt false\"}",0x18);
  }
  httpd_cgi_ret(param_1,pcVar2,iVar3,8);
  return;
}

