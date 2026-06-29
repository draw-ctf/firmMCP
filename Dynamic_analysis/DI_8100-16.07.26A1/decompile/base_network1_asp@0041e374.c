/* 
 * Function: base_network1_asp 
 * Address: 0x41e374 
 * Callers:  
 * Callees: 0x40cca0(httpd_get_parm), 0x40f5f4(httpd_cgi_ret), 0x41b9d0(ident_webset), 0x41bb60(lan_webset), 0x41bf98(start_wan_reconn_parm), 0x41c430(wan_webset), 0x42b92c(resmsg_get), 0x42b95c(save_variables) 
 */

void base_network1_asp(undefined4 param_1)

{
  undefined1 uVar1;
  undefined4 *puVar2;
  undefined4 *puVar3;
  int iVar4;
  char *__s2;
  char *__s1;
  undefined4 uVar5;
  undefined4 uVar6;
  undefined4 uVar7;
  undefined4 *puVar8;
  undefined4 *puVar9;
  undefined4 local_218 [5];
  undefined4 local_204;
  undefined1 auStack_200 [488];
  
  iVar4 = save_variables(param_1,0);
  if (iVar4 == 0) {
    uVar5 = resmsg_get();
    iVar4 = sprintf((char *)local_218,"{\"ret\":1,\"msg\":\"%s\"}",uVar5);
  }
  else {
    __s2 = (char *)httpd_get_parm(param_1,"lan_ipaddr");
    if (__s2 != (char *)0x0) {
      iVar4 = httpd_get_parm(param_1,"lan_netmask");
      if (iVar4 == 0) {
        iVar4 = jhl_nv_get_def("lan_netmask");
      }
      iVar4 = check_ip_mask_valid(__s2,iVar4);
      if (iVar4 != 0) {
        puVar2 = &DAT_0057feec;
        puVar3 = local_218;
        do {
          puVar9 = puVar3;
          puVar8 = puVar2;
          uVar5 = puVar8[1];
          uVar6 = puVar8[2];
          uVar7 = puVar8[3];
          *puVar9 = *puVar8;
          puVar9[1] = uVar5;
          puVar9[2] = uVar6;
          puVar9[3] = uVar7;
          puVar2 = puVar8 + 4;
          puVar3 = puVar9 + 4;
        } while (puVar8 + 4 != &DAT_0057ff0c);
        uVar1 = *(undefined1 *)(puVar8 + 6);
        puVar9[5] = puVar8[5];
        *(undefined1 *)(puVar9 + 6) = uVar1;
        puVar9[4] = 0xd6d8b5a8;
        httpd_cgi_ret(param_1,local_218,0x28,4);
        return;
      }
    }
    ident_webset(param_1);
    wan_webset(param_1);
    if (__s2 != (char *)0x0) {
      iVar4 = check_lanip_in_wans(__s2);
      if (iVar4 != 0) {
        puVar2 = &DAT_0057feb4;
        puVar3 = local_218;
        do {
          puVar9 = puVar3;
          puVar8 = puVar2;
          uVar5 = puVar8[1];
          uVar6 = puVar8[2];
          uVar7 = puVar8[3];
          *puVar9 = *puVar8;
          puVar9[1] = uVar5;
          puVar9[2] = uVar6;
          puVar9[3] = uVar7;
          puVar2 = puVar8 + 4;
          puVar3 = puVar9 + 4;
        } while (puVar8 + 4 != (undefined4 *)&UNK_0057fee4);
        uVar1 = *(undefined1 *)((int)puVar8 + 0x16);
        *(undefined2 *)(puVar9 + 5) = *(undefined2 *)(puVar8 + 5);
        *(undefined1 *)((int)puVar9 + 0x16) = uVar1;
        puVar9[4] = 0x21dac4ce;
        httpd_cgi_ret(param_1,local_218,0x36,4);
        return;
      }
      __s1 = (char *)nvram_get("lan_ipaddr");
      if ((__s1 != (char *)0x0) && (iVar4 = strcmp(__s1,__s2), iVar4 == 0)) {
        __s2 = (char *)0x0;
      }
    }
    lan_webset(param_1);
    jhl_parm_commit();
    start_wan_reconn_parm();
    if (__s2 == (char *)0x0) {
      local_218[0] = 0x6572227b;
      local_218[1] = 0x303a2274;
      local_218[3] = 0x223a2267;
      local_218[4] = 0x7d226b6f;
      local_204._0_1_ = 0;
      local_218[2] = 0x736d222c;
      httpd_cgi_ret(param_1,local_218,0x14,4);
      return;
    }
    uVar5 = nvram_get("http_lanport");
    iVar4 = sprintf((char *)local_218,"{\"ret\":0,\"msg\":\"ok\",\"lan_ipaddr\":\"%s:%s\"}",__s2,
                    uVar5);
  }
  httpd_cgi_ret(param_1,local_218,iVar4,4);
  return;
}

