/* 
 * Function: FUN_00458b20 
 * Address: 0x458b20 
 * Callers:  
 * Callees: 0x40cca0(httpd_get_parm), 0x40f5f4(httpd_cgi_ret) 
 */

void FUN_00458b20(undefined4 param_1)

{
  bool bVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  undefined4 local_a0;
  undefined4 local_9c;
  undefined4 local_98;
  undefined4 local_94;
  undefined1 local_90;
  
  memset(&local_a0,0,0x80);
  bVar1 = false;
  iVar2 = httpd_get_parm(param_1,"sfp_one_en");
  iVar3 = httpd_get_parm(param_1,"sfp_two_en");
  if (iVar2 != 0) {
    iVar4 = nvram_match_def("sfp_one_en",iVar2);
    bVar1 = iVar4 == 0;
    if (bVar1) {
      nvram_set("sfp_one_en",iVar2);
    }
  }
  if ((iVar3 == 0) || (iVar2 = nvram_match_def("sfp_two_en",iVar3), iVar2 != 0)) {
    if (bVar1) {
      jhl_parm_commit();
    }
  }
  else {
    nvram_set("sfp_two_en",iVar3);
    jhl_parm_commit();
  }
  local_a0 = 0x7465727b;
  local_90 = 0;
  local_9c = 0x6d2c303a;
  local_98 = 0x273a6773;
  local_94 = 0x7d276b6f;
  httpd_cgi_ret(param_1,&local_a0,0x10,4);
  return;
}

