/* 
 * Function: FUN_00450508 
 * Address: 0x450508 
 * Callers:  
 * Callees: 0x40cca0(httpd_get_parm), 0x40f5f4(httpd_cgi_ret) 
 */

void FUN_00450508(undefined4 param_1)

{
  int iVar1;
  undefined4 uVar2;
  undefined4 uVar3;
  undefined4 local_4b0;
  undefined4 local_4ac;
  undefined4 local_4a8;
  undefined4 local_4a4;
  undefined1 local_4a0;
  undefined1 auStack_b0 [5];
  char local_ab;
  undefined1 auStack_a0 [128];
  
  iVar1 = httpd_get_parm(param_1,"def_mac");
  if (iVar1 != 0) {
    iVar1 = str2mac(iVar1,auStack_b0);
    if (iVar1 == 0) {
      uVar2 = MacToStr(auStack_a0,auStack_b0);
      iVar1 = 0;
      nvram_set("mac_deflan",uVar2);
      local_ab = local_ab + '\x01';
      uVar2 = MacToStr(auStack_a0,auStack_b0);
      nvram_set("mac_defwl",uVar2);
      do {
        local_ab = local_ab + '\x01';
        uVar2 = jhl_nvget("mac_defwan",iVar1);
        iVar1 = iVar1 + 1;
        uVar3 = MacToStr(auStack_a0,auStack_b0);
        nvram_set(uVar2,uVar3);
      } while (iVar1 < 4);
      local_4b0 = 0x7465727b;
      local_4ac = 0x6d2c303a;
      local_4a4 = 0x7d276b6f;
      local_4a0 = 0;
      local_4a8 = 0x273a6773;
      httpd_cgi_ret(param_1,&local_4b0,0x10,4);
      return;
    }
  }
  local_4b0 = 0x7465727b;
  local_4ac = 0x6d2c303a;
  local_4a4 = 0x7d276b6f;
  local_4a0 = 0;
  local_4a8 = 0x273a6773;
  httpd_cgi_ret(param_1,&local_4b0,0x10,4);
  return;
}

