/* 
 * Function: mrclen_asp 
 * Address: 0x4287ac 
 * Callers:  
 * Callees: 0x40cca0(httpd_get_parm), 0x40f5f4(httpd_cgi_ret), 0x4279dc(mrcl_ips_get_type) 
 */

void mrclen_asp(undefined4 param_1)

{
  int iVar1;
  undefined4 uVar2;
  int iVar3;
  undefined4 local_1d0;
  undefined4 local_1cc;
  undefined2 local_1c8;
  char acStack_150 [256];
  char acStack_50 [24];
  undefined *local_38;
  char *local_34;
  char *local_30;
  int local_2c;
  undefined4 local_28;
  undefined4 local_24;
  
  iVar1 = httpd_get_parm(param_1,&DAT_0058a5c0);
  uVar2 = httpd_get_parm(param_1,"en");
  if (iVar1 != 0) {
    iVar3 = mrcl_ips_get_type(iVar1);
    if (iVar3 != 0) {
      sprintf(acStack_50,"%d",iVar3);
      sprintf(acStack_150,"mrcl_%d_en",iVar3);
      local_38 = &DAT_00487798;
      local_34 = "mrcl_en";
      local_24 = 0;
      local_30 = acStack_50;
      local_2c = iVar1;
      local_28 = uVar2;
      _eval(&local_38,0,0,0);
      nvram_set(acStack_150,uVar2);
      jhl_parm_commit();
    }
  }
  local_1c8 = 0x7d;
  local_1d0 = 0x6572227b;
  local_1cc = 0x303a2274;
  httpd_cgi_ret(param_1,&local_1d0,9,4);
  return;
}

