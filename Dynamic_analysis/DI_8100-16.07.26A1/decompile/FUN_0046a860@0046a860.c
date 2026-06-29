/* 
 * Function: FUN_0046a860 
 * Address: 0x46a860 
 * Callers:  
 * Callees: 0x40f5f4(httpd_cgi_ret) 
 */

void FUN_0046a860(undefined4 param_1)

{
  undefined4 local_208;
  undefined4 local_204;
  undefined4 local_200;
  undefined4 local_1fc;
  undefined4 local_1f8;
  undefined1 local_1f4;
  
  nvram_set("user_opt_log"," ");
  jhl_parm_commit();
  local_208 = 0x6572227b;
  local_204 = 0x303a2274;
  local_1fc = 0x223a2267;
  local_1f4 = 0;
  local_200 = 0x736d222c;
  local_1f8 = 0x7d226b6f;
  httpd_cgi_ret(param_1,&local_208,0x14,4);
  return;
}

