/* 
 * Function: ovpn_data 
 * Address: 0x425714 
 * Callers:  
 * Callees: 0x40f5f4(httpd_cgi_ret), 0x413330(mem_malloc), 0x41a100(get_nvarms) 
 */

void ovpn_data(undefined4 param_1)

{
  undefined *puVar1;
  undefined1 *puVar2;
  int iVar3;
  undefined *puVar4;
  undefined *puVar5;
  undefined *puVar6;
  undefined **ppuVar7;
  undefined4 *puVar8;
  char local_60 [2];
  char local_5e;
  undefined4 local_58 [18];
  
  ppuVar7 = &PTR_s_ovpn_mode_005d453c;
  puVar8 = local_58;
  do {
    puVar1 = *ppuVar7;
    puVar4 = ppuVar7[1];
    puVar5 = ppuVar7[2];
    puVar6 = ppuVar7[3];
    ppuVar7 = ppuVar7 + 4;
    *puVar8 = puVar1;
    puVar8[1] = puVar4;
    puVar8[2] = puVar5;
    puVar8[3] = puVar6;
    puVar8 = puVar8 + 4;
  } while (ppuVar7 != &PTR_s__005d457c);
  *puVar8 = PTR_s__005d457c;
  puVar2 = (undefined1 *)mem_malloc(5000);
  if (puVar2 != (undefined1 *)0x0) {
    *puVar2 = 0x7b;
    puVar2[1] = 0;
    iVar3 = get_nvarms(local_58,puVar2 + 1,4999);
    puVar2[iVar3] = 0x7d;
    (puVar2 + iVar3)[1] = 0;
    httpd_cgi_ret(param_1,puVar2,iVar3 + 1,8);
    return;
  }
  local_60[0] = '{';
  local_60[1] = '}';
  local_5e = '\0';
  httpd_cgi_ret(param_1,local_60,2,4);
  return;
}

