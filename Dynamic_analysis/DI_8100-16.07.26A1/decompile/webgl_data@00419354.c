/* 
 * Function: webgl_data 
 * Address: 0x419354 
 * Callers:  
 * Callees: 0x40f5f4(httpd_cgi_ret), 0x413330(mem_malloc), 0x41a100(get_nvarms) 
 */

void webgl_data(undefined4 param_1)

{
  undefined *puVar1;
  char *__s;
  int iVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  undefined *puVar7;
  undefined *puVar8;
  undefined *puVar9;
  undefined **ppuVar10;
  undefined4 *puVar11;
  char local_80 [2];
  char local_7e;
  undefined4 local_78 [24];
  
  ppuVar10 = &PTR_s_http_lanport_005d4430;
  puVar11 = local_78;
  do {
    puVar1 = *ppuVar10;
    puVar7 = ppuVar10[1];
    puVar8 = ppuVar10[2];
    puVar9 = ppuVar10[3];
    ppuVar10 = ppuVar10 + 4;
    *puVar11 = puVar1;
    puVar11[1] = puVar7;
    puVar11[2] = puVar8;
    puVar11[3] = puVar9;
    puVar11 = puVar11 + 4;
  } while (ppuVar10 != &PTR_s_dhcp_type_005d4490);
  __s = (char *)mem_malloc(0x2800);
  if (__s != (char *)0x0) {
    iVar2 = sprintf(__s,"{\"pppoe_br\":\"%d\",",0);
    iVar3 = get_nvarms(local_78,__s + iVar2,0x2800 - iVar2);
    iVar4 = pidof("dropbear");
    iVar5 = pidof("telnetd");
    iVar6 = 0;
    if (-1 < iVar4) {
      iVar6 = iVar4;
    }
    iVar4 = 0;
    if (-1 < iVar5) {
      iVar4 = iVar5;
    }
    iVar6 = sprintf(__s + iVar2 + iVar3,"\"sdup\":%d,\"tdup\":%d}",iVar6,iVar4);
    httpd_cgi_ret(param_1,__s,iVar2 + iVar3 + iVar6,8);
    return;
  }
  local_80[0] = '{';
  local_80[1] = '}';
  local_7e = '\0';
  httpd_cgi_ret(param_1,local_80,2,4);
  return;
}

