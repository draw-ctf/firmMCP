/* 
 * Function: tgfiles_data 
 * Address: 0x426d20 
 * Callers:  
 * Callees: 0x40f5f4(httpd_cgi_ret), 0x426b98(tgfiles_buf) 
 */

void tgfiles_data(undefined4 param_1)

{
  undefined4 uVar1;
  undefined1 auStack_208 [512];
  
  uVar1 = tgfiles_buf(auStack_208);
  httpd_cgi_ret(param_1,auStack_208,uVar1,4);
  return;
}

