/* 
 * Function: xwgl_bwr_data 
 * Address: 0x4748b0 
 * Callers: 0x474aac(xwgl_bwr_asp) 
 * Callees: 0x40cca0(httpd_get_parm), 0x40f5f4(httpd_cgi_ret) 
 */

void xwgl_bwr_data(undefined4 param_1)

{
  undefined4 uVar1;
  undefined4 uVar2;
  undefined4 uVar3;
  uint uVar4;
  uint uVar5;
  char acStack_190e8 [102400];
  char acStack_e8 [64];
  char acStack_a8 [64];
  char acStack_68 [64];
  
  memset(acStack_e8,0,0x40);
  memset(acStack_a8,0,0x40);
  memset(acStack_68,0,0x40);
  uVar1 = httpd_get_parm(param_1,"type");
  snprintf(acStack_a8,0x40,"hbmd_def_%s",uVar1);
  snprintf(acStack_68,0x40,"hbmd_log_%s",uVar1);
  snprintf(acStack_e8,0x40,"hbmd_all_%s",uVar1);
  uVar1 = jhl_nv_get_def(acStack_a8);
  uVar2 = jhl_nv_get_def(acStack_68);
  uVar3 = jhl_nv_get_def(acStack_e8);
  uVar4 = snprintf(acStack_190e8,0x19000,
                   "{\"act\":\"%s\",\"log\":\"%s\",\"qq\":\"%s\",\"account_log\":\"%d\"}",uVar1,
                   uVar2,uVar3,1);
  uVar5 = 0x18fff;
  if (uVar4 < 0x19000) {
    uVar5 = uVar4;
  }
  httpd_cgi_ret(param_1,acStack_190e8,uVar5,4);
  return;
}

