/* 
 * Function: FUN_0043cbb0 
 * Address: 0x43cbb0 
 * Callers:  
 * Callees: 0x40cca0(httpd_get_parm), 0x40f5f4(httpd_cgi_ret) 
 */

void FUN_0043cbb0(undefined4 param_1)

{
  int iVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  int iVar7;
  int iVar8;
  undefined4 local_f8;
  undefined4 local_f4;
  undefined4 local_f0;
  undefined4 local_ec;
  undefined1 local_e8;
  int local_30;
  
  local_30 = httpd_get_parm(param_1,"wj_en");
  iVar1 = httpd_get_parm(param_1,"wj_srv");
  iVar2 = httpd_get_parm(param_1,"wj_port");
  iVar3 = httpd_get_parm(param_1,"wj_name");
  iVar4 = httpd_get_parm(param_1,"wj_lx_name");
  iVar5 = httpd_get_parm(param_1,"wj_tel");
  iVar6 = httpd_get_parm(param_1,"wj_phone");
  iVar7 = httpd_get_parm(param_1,"wj_addr");
  iVar8 = httpd_get_parm(param_1,"wj_email");
  if (local_30 != 0) {
    nvram_set("wj_en",local_30);
  }
  if (iVar1 != 0) {
    nvram_set("wj_srv",iVar1);
  }
  if (iVar2 != 0) {
    nvram_set("wj_port",iVar2);
  }
  if (iVar3 != 0) {
    nvram_set("wj_name",iVar3);
  }
  if (iVar4 != 0) {
    nvram_set("wj_lx_name",iVar4);
  }
  if (iVar5 != 0) {
    nvram_set("wj_tel",iVar5);
  }
  if (iVar6 != 0) {
    nvram_set("wj_phone",iVar6);
  }
  if (iVar7 != 0) {
    nvram_set("wj_addr",iVar7);
  }
  if (iVar8 != 0) {
    nvram_set("wj_email",iVar8);
  }
  jhl_parm_commit();
  local_f8 = 0x7465727b;
  local_e8 = 0;
  local_f4 = 0x6d2c303a;
  local_f0 = 0x273a6773;
  local_ec = 0x7d276b6f;
  jhl_wj_start();
  httpd_cgi_ret(param_1,&local_f8,0x10,4);
  return;
}

